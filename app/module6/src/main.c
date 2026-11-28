#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#include "led_sensor.h"

/* Every CYCLES_PER_CHANGE cycles, switch the on time between these values. */
#define CYCLES_PER_CHANGE 5
#define ON_TIME_SHORT_MS  100
#define ON_TIME_LONG_MS   1000

static const struct device *const led_sensor = DEVICE_DT_GET(DT_NODELABEL(led_sensor));

int main(void)
{
	struct sensor_value val;
	uint32_t on_time_ms = ON_TIME_LONG_MS;
	int ret;

	if (!device_is_ready(led_sensor)) {
		printk("LED sensor not ready\n");
		return 0;
	}

	for (int cycle = 0;; cycle++) {
		if (cycle % CYCLES_PER_CHANGE == 0) {
			on_time_ms = (on_time_ms == ON_TIME_SHORT_MS) ? ON_TIME_LONG_MS
								      : ON_TIME_SHORT_MS;
			ret = led_sensor_set_on_time(led_sensor, on_time_ms);
			if (ret < 0) {
				printk("set_on_time failed: %d\n", ret);
				return 0;
			}
			printk("on-time set to %u ms\n", on_time_ms);
		}

		/* The driver keeps the LED on for on_time_ms inside sample_fetch. */
		ret = sensor_sample_fetch(led_sensor);
		if (ret < 0) {
			printk("sample_fetch failed: %d\n", ret);
			return 0;
		}

		ret = sensor_channel_get(led_sensor, SENSOR_CHAN_LED_STATE, &val);
		if (ret < 0) {
			printk("channel_get failed: %d\n", ret);
			return 0;
		}
		printk("[%u ms] LED OFF, fetch #%d\n", k_uptime_get_32(), val.val1);
		k_msleep(500);
	}
	return 0;
}
