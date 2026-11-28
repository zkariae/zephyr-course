#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/shell/shell.h>
#include <zephyr/shell/shell_string_conv.h>

#include "led_sensor.h"

/* Accepted range for "sensor set", same as led_sensor_set_on_time(). */
#define ON_TIME_MIN_MS 1
#define ON_TIME_MAX_MS 5000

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

/* sensor set <ms>: LED on time used by fetch (extension API). */
static int cmd_set(const struct shell *sh, size_t argc, char **argv)
{
	unsigned long on_time_ms;
	int err = 0;
	int ret;

	/* SHELL_CMD_ARG already rejects a missing value; kept as a safety net. */
	if (argc < 2) {
		shell_error(sh, "missing value: sensor set <%d-%d>", ON_TIME_MIN_MS,
			    ON_TIME_MAX_MS);
		return -EINVAL;
	}

	on_time_ms = shell_strtoul(argv[1], 10, &err);
	if (err != 0) {
		shell_error(sh, "invalid number: %s", argv[1]);
		return -EINVAL;
	}

	if (on_time_ms < ON_TIME_MIN_MS || on_time_ms > ON_TIME_MAX_MS) {
		shell_error(sh, "out of range (%d-%d): %lu", ON_TIME_MIN_MS, ON_TIME_MAX_MS,
			    on_time_ms);
		return -EINVAL;
	}

	ret = led_sensor_set_on_time(led_sensor, on_time_ms);
	if (ret < 0) {
		shell_error(sh, "set failed: %d", ret);
		return ret;
	}
	shell_print(sh, "on-time set to %lu ms", on_time_ms);
	return 0;
}

SHELL_STATIC_SUBCMD_SET_CREATE(sensor_cmds,
	SHELL_CMD(fetch, NULL, "Fetch a sample (LED on)", cmd_fetch),
	SHELL_CMD(read, NULL, "Read the channel (LED off), print the fetch count", cmd_read),
	SHELL_CMD(info, NULL, "Print the device name and ready state", cmd_info),
	/* mandatory = 2: the command name + exactly one value, optional = 0 */
	SHELL_CMD_ARG(set, NULL, "Set the LED on time: set <1-5000> (ms)", cmd_set, 2, 0),
	SHELL_SUBCMD_SET_END);

SHELL_CMD_REGISTER(sensor, &sensor_cmds, "LED sensor commands", NULL);
