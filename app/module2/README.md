# Module 2 — West, LED blinky

## Assignment
1. Build and flash an LED blink application, verify the LED toggles every second.
2. (Optional) Run it on native_sim and check the boot banner.

## Build and flash
```
west build -p -b stm32f7508_dk -d build app -- -DMODULE=module2
west flash --build-dir build --runner openocd
```

## Console
```
*** Booting Zephyr OS build v4.4.0-7532-g91b517fda5c1 ***
[00:00:00.000,000] <inf> main: LED state: OFF
[00:00:01.000,000] <inf> main: LED state: ON
[00:00:02.000,000] <inf> main: LED state: OFF
[00:00:03.000,000] <inf> main: LED state: ON
```
