# Module 7 — Sensor shell commands

Uses the LED sensor driver of module6 (`app/module6/led_sensor`); `app/CMakeLists.txt`
loads every `app/*/*/zephyr/module.yml`, and `app.overlay` declares the `led_sensor` node.
`prj.conf` enables the shell (`SENSOR_SHELL=n`: Zephyr's generic sensor shell is not used).

## Task 1 — `sensor` root command (tag `l7-task1`)

### Assignment
Add a `sensor` root shell command with subcommands:
`fetch` (sensor_sample_fetch), `read` (sensor_channel_get, print the result),
`info` (device name and ready state).

### Build and flash
```
west build -p -b stm32f7508_dk -d build app -- -DMODULE=module7
west flash --build-dir build --runner openocd
python3 -m serial.tools.miniterm /dev/ttyACM0 115200
```

### Console
```
uart:~$ sensor
sensor - LED sensor commands
Subcommands:
  fetch  : Fetch a sample (LED on)
  read   : Read the channel (LED off), print the fetch count
  info   : Print the device name and ready state
uart:~$ sensor info
device: led_sensor
ready: yes
uart:~$ sensor fetch
fetch OK
uart:~$ sensor read
fetch count: 1
```
