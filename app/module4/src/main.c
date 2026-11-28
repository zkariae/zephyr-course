#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

/* The "app-led" alias comes from app/module4/app.overlay. */
#define APP_LED_NODE DT_ALIAS(app_led)

BUILD_ASSERT(DT_NODE_EXISTS(APP_LED_NODE), "app-led alias missing: check app.overlay");

static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(APP_LED_NODE, gpios);

int main(void)
{
	int state = 0;

	if (!gpio_is_ready_dt(&led)) {
		return 0;
	}

	if (gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE) < 0) {
		return 0;
	}

	printk("Heartbeat period: %d ms\n", CONFIG_APP_HEARTBEAT_PERIOD_MS);

	while (1) {
		state = !state;
		if (gpio_pin_set_dt(&led, state) < 0) {
			return 0;
		}
		printk("[%u ms] LED state: %s\n", k_uptime_get_32(), state ? "ON" : "OFF");
		k_msleep(CONFIG_APP_HEARTBEAT_PERIOD_MS);
	}
	return 0;
}
