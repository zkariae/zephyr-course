# Module 4 — Devicetree heartbeat LED

## Assignment
Add a configurable heartbeat LED to the blinky app, then push tag `l4-task1`.
- `app.overlay`: alias `app-led` pointing to the board's led0
- `Kconfig`: `APP_HEARTBEAT_PERIOD_MS` (default 500, range 100–2000)
- C: `DT_ALIAS(app_led)` for the GPIO, `CONFIG_APP_HEARTBEAT_PERIOD_MS` for the sleep

## Files
- `app.overlay`: `app-led = &green_led_1` (the node behind `led0` on stm32f7508_dk; change it for another board)
- `Kconfig`: heartbeat period option
- `src/main.c`: toggles `app-led` every period

## Build, configure and flash
```
west build -p -b stm32f7508_dk -d build app -- -DMODULE=module4
west build -d build -t menuconfig    # set the period, save
west build -d build                  # rebuild without -p to keep the config
west flash --build-dir build --runner openocd
```

## Console (period changed to 2000 ms in menuconfig)
```
*** Booting Zephyr OS build v4.4.0-7532-g91b517fda5c1 ***
Heartbeat period: 2000 ms
[0 ms] LED state: ON
[2000 ms] LED state: OFF
[4000 ms] LED state: ON
[6000 ms] LED state: OFF
```
