# Module 1 — Environment setup, Hello World

## Assignment
1. Install the Zephyr SDK, a Python venv, west, and fetch Zephyr.
2. Build and flash Hello World, verify the boot banner.
3. Fork the course repository.

## Environment
- Zephyr 4.4.99, Zephyr SDK 1.0.1, venv `/opt/python/venv`
- Fork: github.com/zkariae/zephyr-course

## Build and flash
```
west build -p -b stm32f7508_dk -d build app -- -DMODULE=module1
west flash --build-dir build --runner openocd
```

## Console
```
*** Booting Zephyr OS build v4.4.0-7532-g91b517fda5c1 ***
Hello World! stm32f7508_dk/stm32f750xx
```
