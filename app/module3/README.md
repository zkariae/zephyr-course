# Module 3 — Kconfig menu structure

## Assignment
Reproduce this menu structure in a Kconfig, then push tag `l3-task1`.

## Menu (`app/module3/Kconfig`)
```
[*] LED Subsystem  --->
     LED blink sleep time (1s (medium))  --->
     [ ] Advanced LED settings  --->
          (100) LED brightness (0-100)
          (500) LED fade duration (ms)
          Expert settings  --->
               [ ] Enable LED debugging
               [ ] Custom blink pattern
```

- `LED_BLINK_SLEEP_MS` (hidden) gives the period in ms from the choice.
- Brightness and fade are only printed (no PWM on this LED).
- Custom pattern: two 100 ms flashes, then the blink sleep time.

## Build, configure and flash
```
west build -p -b stm32f7508_dk -d build app -- -DMODULE=module3
west build -d build -t menuconfig
west flash --build-dir build --runner openocd
```

## Console (advanced, debug and custom pattern enabled)
```
*** Booting Zephyr OS build v4.4.0-7532-g91b517fda5c1 ***
LED subsystem: sleep 1000 ms
Advanced: brightness 100%, fade 500 ms
Expert: debug on, custom pattern on
[0 ms] LED ON
[100 ms] LED OFF
[200 ms] LED ON
[300 ms] LED OFF
[1400 ms] LED ON
```
