# Module 5 — Custom boards

Boards live in `<repo>/boards/`; `app/CMakeLists.txt` adds the repository to `BOARD_ROOT`.
Both tasks build the Hello World of module1.

## Task 1 — Copy/Rename (`boards/f7508_copy`, tag `l5-task1`)

### Assignment
Create a custom board using the "Copy/Rename" method and build Hello World for it.

### Steps
1. Copy `zephyr/boards/st/stm32f7508_dk/` to `boards/f7508_copy/` (without `doc/`).
2. Rename the files: `Kconfig.f7508_copy`, `f7508_copy.dts`, `f7508_copy_defconfig`, `f7508_copy.yaml`.
3. Replace `stm32f7508_dk` / `BOARD_STM32F7508_DK` with `f7508_copy` / `BOARD_F7508_COPY`.
4. Update `board.yml`, `model` and `compatible`; drop `vendor: st`.

### Build and flash
```
west build -p -b f7508_copy -d build app -- -DMODULE=module1
west flash --build-dir build --runner openocd
```

### Console
```
*** Booting Zephyr OS build v4.4.0-7532-g91b517fda5c1 ***
Hello World! f7508_copy/stm32f750xx
```

## Task 2 — From scratch (`boards/f7508_scratch`, tag `l5-task2`)

### Assignment
Create a custom board using the "From Scratch" method, build Hello World for it,
and print "Board Initialized" before the application's main().

### Files
- `board.yml`, `Kconfig.f7508_scratch`: board name, selects `SOC_STM32F750XX`
- `f7508_scratch.dts`: HSE 25 MHz -> PLL 216 MHz, `usart1` console (ST-Link VCP), `led0` on PI1
- `f7508_scratch_defconfig`: MPU, serial console, GPIO, `CONFIG_BOARD_LATE_INIT_HOOK=y`
- `board.cmake`, `support/openocd.cfg`: openocd runner
- `board.c`: `board_late_init_hook()` prints "Board Initialized"; the kernel calls it
  after the POST_KERNEL init level, so it also comes before the boot banner

### Build and flash
```
west build -p -b f7508_scratch -d build app -- -DMODULE=module1
west flash --build-dir build --runner openocd
```

### Console
```
Board Initialized
*** Booting Zephyr OS build v4.4.0-7532-g91b517fda5c1 ***
Hello World! f7508_scratch/stm32f750xx
```
