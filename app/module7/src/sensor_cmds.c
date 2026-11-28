#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/shell/shell.h>

#include "led_sensor.h"

static const struct device *const led_sensor = DEVICE_DT_GET(DT_NODELABEL(led_sensor));

/* sensor fetch: turns the LED on (sample_fetch). */
static int cmd_fetch(const struct shell *sh, size_t argc, char **argv)
{
	int ret = sensor_sample_fetch(led_sensor);

	if (ret < 0) {
		shell_error(sh, "fetch failed: %d", ret);
		return ret;
	}
	shell_print(sh, "fetch OK");
	return 0;
}

/* sensor read: turns the LED off (channel_get) and prints the fetch count. */
static int cmd_read(const struct shell *sh, size_t argc, char **argv)
{
	struct sensor_value val;
	int ret = sensor_channel_get(led_sensor, SENSOR_CHAN_LED_STATE, &val);

	if (ret < 0) {
		shell_error(sh, "read failed: %d", ret);
		return ret;
	}
	shell_print(sh, "fetch count: %d", val.val1);
	return 0;
}

/* sensor info: device name and ready state. */
static int cmd_info(const struct shell *sh, size_t argc, char **argv)
{
	shell_print(sh, "device: %s", led_sensor->name);
	shell_print(sh, "ready: %s", device_is_ready(led_sensor) ? "yes" : "no");
	return 0;
}

SHELL_STATIC_SUBCMD_SET_CREATE(sensor_cmds,
	SHELL_CMD(fetch, NULL, "Fetch a sample (LED on)", cmd_fetch),
	SHELL_CMD(read, NULL, "Read the channel (LED off), print the fetch count", cmd_read),
	SHELL_CMD(info, NULL, "Print the device name and ready state", cmd_info),
	SHELL_SUBCMD_SET_END);

SHELL_CMD_REGISTER(sensor, &sensor_cmds, "LED sensor commands", NULL);
