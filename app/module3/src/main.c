#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

/* The devicetree node identifier for the "led0" alias. */
#define LED_NODE DT_ALIAS(led0)

/* Custom pattern: two short flashes, then the configured pause. */
#define PATTERN_FLASH_MS 100

static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED_NODE, gpios);

#ifdef CONFIG_LED_SUBSYSTEM

static int led_set(int state)
{
	if (IS_ENABLED(CONFIG_LED_DEBUG)) {
		printk("[%u ms] LED %s\n", k_uptime_get_32(), state ? "ON" : "OFF");
	}
	return gpio_pin_set_dt(&led, state);
}

static void print_config(void)
{
	printk("LED subsystem: sleep %d ms\n", CONFIG_LED_BLINK_SLEEP_MS);
#ifdef CONFIG_LED_ADVANCED
	/* No PWM on this LED: brightness and fade are only reported. */
	printk("Advanced: brightness %d%%, fade %d ms\n", CONFIG_LED_BRIGHTNESS,
	       CONFIG_LED_FADE_DURATION_MS);
	printk("Expert: debug %s, custom pattern %s\n",
	       IS_ENABLED(CONFIG_LED_DEBUG) ? "on" : "off",
	       IS_ENABLED(CONFIG_LED_CUSTOM_PATTERN) ? "on" : "off");
#endif
}

int main(void)
{
	int state = 0;

	if (!gpio_is_ready_dt(&led)) {
		return 0;
	}

	if (gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE) < 0) {
		return 0;
	}

	print_config();

	while (1) {
		if (IS_ENABLED(CONFIG_LED_CUSTOM_PATTERN)) {
			for (int i = 0; i < 2; i++) {
				led_set(1);
				k_msleep(PATTERN_FLASH_MS);
				led_set(0);
				k_msleep(PATTERN_FLASH_MS);
			}
		} else {
			state = !state;
			led_set(state);
			if (!IS_ENABLED(CONFIG_LED_DEBUG)) {
				printk("LED state: %s\n", state ? "ON" : "OFF");
			}
		}
		k_msleep(CONFIG_LED_BLINK_SLEEP_MS);
	}
	return 0;
}

#else /* !CONFIG_LED_SUBSYSTEM */

int main(void)
{
	printk("LED subsystem disabled\n");
	return 0;
}

#endif /* CONFIG_LED_SUBSYSTEM */
