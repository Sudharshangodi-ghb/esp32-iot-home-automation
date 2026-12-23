# Zephyr setup and Hello World

Before cloning this project, set up Zephyr and verify the **DOIT ESP32 DevKit
V1** by building the Zephyr Hello World sample. The sample is part of the
Zephyr source tree and does not require this repository.

## 1. Set up Zephyr

Follow the official
[Zephyr Getting Started Guide](https://docs.zephyrproject.org/latest/develop/getting_started/index.html)
to install the host dependencies and create a west workspace. Install the
toolchain by following the official
[Zephyr SDK installation guide](https://docs.zephyrproject.org/latest/develop/toolchains/zephyr_sdk.html).
Activate the Python environment used for your workspace before running the
commands below.

## 2. Build Hello World for the DevKit

From the Zephyr repository directory in your workspace (for example,
`~/zephyrproject/zephyr`), build the sample for the board's PROCPU target:

```sh
cd ~/zephyrproject/zephyr
west build -p always \
  -b doit_esp32_devkit_v1/esp32/procpu \
  samples/hello_world
```

A successful build creates `build/zephyr/zephyr.bin`.

Before building ESP32 applications, install the Espressif host packages:

```sh
west packages pip --install
export PATH="$HOME/.local/share/pipx/venvs/west/bin:$PATH"
esptool.py version
```

## 3. Optional: flash and check serial output

Connect the board to USB and flash the sample:

```sh
west flash
```

The flash runner may require additional host tools. If flashing reports a
missing runner or tool, check the
[DOIT ESP32 DevKit V1 board documentation](https://docs.zephyrproject.org/latest/boards/others/doit_esp32_devkit_v1/doc/index.html)
and inspect the available runners with `west flash -H`. After flashing, open
the board's serial port at 115200 baud; the sample prints a `Hello World!`
message. Consult the board documentation for USB/serial setup on your host.

## 4. Clone this project

After Hello World builds successfully, clone this repository into your
workspace:

```sh
cd ~/zephyrproject
git clone https://github.com/Sudharshangodi-ghb/esp32-iot-home-automation.git
cd esp32-iot-home-automation
```

Continue with [Build the initial firmware](README.md#build-the-initial-firmware).
