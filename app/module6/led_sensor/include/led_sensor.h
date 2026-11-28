#ifndef LED_SENSOR_H
#define LED_SENSOR_H

#include <zephyr/drivers/sensor.h>

/** Private channel: number of sample_fetch calls so far. */
#define SENSOR_CHAN_LED_STATE ((enum sensor_channel)SENSOR_CHAN_PRIV_START)

#endif /* LED_SENSOR_H */
