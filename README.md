# Zephyr Fundamentals Course — Assignments

Solutions to the Zephyr Fundamentals course assignments, one folder per module.
Each module README gives the assignment, the build commands, a console excerpt, the answers and the git tag.

- Board: `stm32f7508_dk` (Cortex-M7), Zephyr 4.4.99, Zephyr SDK 1.0.1
- Starter code: commit `42c8ea6` of the course repository

## Modules

| Module | Topic | Target | Tag |
|---|---|---|---|
| [module1](app/module1/README.md) | Environment setup, Hello World | board | `l1-task1` |
| [module2](app/module2/README.md) | West, LED blinky | board | `l2-task1` |
| [module3](app/module3/README.md) | Kconfig menu structure | board | `l3-task1` |
| [module4](app/module4/README.md) | Devicetree heartbeat LED | board | `l4-task1` |
| [module5](app/module5/README.md) | Custom boards: copy/rename, from scratch | board | `l5-task1`, `l5-task2` |
| [module6](app/module6/README.md) | Sensor driver, extension API | board | `l6-task1`, `l6-task2` |
| [module7](app/module7/README.md) | Sensor shell commands, argument validation | board | `l7-task1`, `l7-task2` |
| [module8](app/module8/README.md) | Unit tests (ztest), coverage | `native_sim` | `l8-task1`, `l8-task2` |

## Build and flash (board modules)

```
. /opt/python/venv/bin/activate
west build -p -b stm32f7508_dk -d build app -- -DMODULE=module1
west flash --build-dir build --runner openocd
```

Common files: `app/CMakeLists.txt` and `app/prj.conf`. The build compiles every `app/<MODULE>/src/*.c` and uses, when present:
`app/<MODULE>/prj.conf` (merged), `app/<MODULE>/Kconfig` (module 3) and `app/<MODULE>/app.overlay` (modules 4, 6, 7).
Drivers shipped as Zephyr modules (`app/*/*/zephyr/module.yml`, e.g. `app/module6/led_sensor`) and custom boards in `boards/` (module 5) are always available.
Use `-p` when switching modules (`MODULE` is cached).

## Run the tests (module 8)

```
west twister -T app/module8/tests -p native_sim -O app/module8/twister-out
```

Coverage of `ring_buf` (report committed in `app/module8/twister-out/coverage/`):

```
west twister -T app/module8/tests/ring_buf -p native_sim -O app/module8/twister-out \
    --coverage --coverage-tool gcovr --gcov-tool gcov --coverage-basedir app/module8/ring_buf
```
