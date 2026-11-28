# Module 6 — Sensor driver

The driver is a Zephyr module in `app/module6/led_sensor/`, added to
`ZEPHYR_EXTRA_MODULES` by `app/CMakeLists.txt`.

## Task 1 — LED sensor driver (tag `l6-task1`)

### Assignment
Create a sensor driver backed by an on-board LED:
`sensor_sample_fetch` turns the LED on, `sensor_channel_get` turns it off.

### Files
- `led_sensor/zephyr/module.yml`: module declaration (cmake, Kconfig, dts_root)
- `led_sensor/Kconfig`: `LED_SENSOR`, enabled when a `zkariae,led-sensor` node exists
- `led_sensor/dts/bindings/`: binding (`led-gpios`) and vendor prefix
- `led_sensor/include/led_sensor.h`: private channel `SENSOR_CHAN_LED_STATE`
- `led_sensor/led_sensor.c`: config (LED GPIO), data (`led_on`, `fetch_count`), sensor API
- `app.overlay`: `led_sensor` node on PI1 (LD1)
- `src/main.c`: fetch, wait 500 ms, get, wait 500 ms

### Build and flash
```
west build -p -b stm32f7508_dk -d build app -- -DMODULE=module6
west flash --build-dir build --runner openocd
```

### Console
```
*** Booting Zephyr OS build v4.4.0-7532-g91b517fda5c1 ***
fetch: LED ON
get: LED OFF, fetch #1
fetch: LED ON
get: LED OFF, fetch #2
```

## Task 2 — Extension API (tag `l6-task2`)

### Assignment
Add a custom extension API function to the driver, call it from `main.c`;
it changes a parameter of the dynamic data struct.

### Implementation
- `led_sensor.h`: `int led_sensor_set_on_time(const struct device *dev, uint32_t on_time_ms);`
- `led_sensor.c`: new data field `on_time_ms` (default 500 ms, range 1–5000);
  `sample_fetch` keeps the LED on for `on_time_ms`.
- The standard sensor API (`DEVICE_API(sensor, ...)`) is unchanged, so the device
  stays visible to generic sensor code (e.g. the sensor shell).
- `src/main.c`: every 5 cycles, switch the on time between 100 ms and 1000 ms.

### Console
```
*** Booting Zephyr OS build v4.4.0-7532-g91b517fda5c1 ***
on-time set to 100 ms
[100 ms] LED OFF, fetch #1
[700 ms] LED OFF, fetch #2
...
[2500 ms] LED OFF, fetch #5
on-time set to 1000 ms
[4001 ms] LED OFF, fetch #6
[5501 ms] LED OFF, fetch #7
```
