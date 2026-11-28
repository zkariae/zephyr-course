#ifndef LED_SENSOR_H
#define LED_SENSOR_H

#include <zephyr/drivers/sensor.h>

/** Private channel: number of sample_fetch calls so far. */
#define SENSOR_CHAN_LED_STATE ((enum sensor_channel)SENSOR_CHAN_PRIV_START)

/**
 * @brief Extension API: set how long sample_fetch keeps the LED on.
 *
 * @param dev        LED sensor device.
 * @param on_time_ms On time in ms (1 to 5000).
 * @return 0 on success, -EINVAL if out of range.
 */
int led_sensor_set_on_time(const struct device *dev, uint32_t on_time_ms);

#endif /* LED_SENSOR_H */
