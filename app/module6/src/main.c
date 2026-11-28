#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#include "led_sensor.h"

static const struct device *const led_sensor = DEVICE_DT_GET(DT_NODELABEL(led_sensor));

int main(void)
{
	struct sensor_value val;
	int ret;

	if (!device_is_ready(led_sensor)) {
		printk("LED sensor not ready\n");
		return 0;
	}

	while (1) {
		ret = sensor_sample_fetch(led_sensor);
		if (ret < 0) {
			printk("sample_fetch failed: %d\n", ret);
			return 0;
		}
		printk("fetch: LED ON\n");
		k_msleep(500);

		ret = sensor_channel_get(led_sensor, SENSOR_CHAN_LED_STATE, &val);
		if (ret < 0) {
			printk("channel_get failed: %d\n", ret);
			return 0;
		}
		printk("get: LED OFF, fetch #%d\n", val.val1);
		k_msleep(500);
	}
	return 0;
}
