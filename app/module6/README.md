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
