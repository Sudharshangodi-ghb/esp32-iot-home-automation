# Zephyr Firmware Bring-up

## Application purpose

The first firmware increment uses C++17 to verify that the repository application builds for the DOIT ESP32 DevKit V1, emits UART logs, blinks the onboard LED and reads the onboard BOOT button.

This is a bring-up baseline, not the final home-automation application. It does not yet initialize external sensors, Wi-Fi, MQTT or relay outputs.

## Board target

- Board: DOIT ESP32 DevKit V1 using ESP32-WROOM-32
- Zephyr target: `doit_esp32_devkit_v1/esp32/procpu`
- Onboard LED alias: `led0` (GPIO2 on the current board devicetree)
- BOOT button alias: `sw0` (GPIO0, active low on the current board devicetree)
- UART console: UART0 at 115200 baud in the current board devicetree

The board also has an APPCPU target. This application uses PROCPU because the selected board devicetree provides the UART console and the onboard LED/button aliases.

Check the [Zephyr board documentation](https://docs.zephyrproject.org/latest/boards/others/doit_esp32_devkit_v1/doc/index.html) for the exact Zephyr revision in your workspace. The current documentation marks this board as not actively maintained.

## Build

Run inside an initialized Zephyr west workspace with the Zephyr SDK and dependencies installed:

```sh
west blobs fetch hal_espressif
west packages pip --install
export PATH="$HOME/.local/share/pipx/venvs/west/bin:$PATH"
west build -b doit_esp32_devkit_v1/esp32/procpu <repository-path>/firmware --pristine
```

## Flash and console

Inspect the available flash runner before flashing:

```sh
west flash -H
```

Use the runner and serial-console procedure supported by the installed Zephyr revision and host OS. The expected board UART console is 115200 baud. Do not guess the serial device path.

## Bring-up acceptance checks

- [ ] Build completes without errors.
- [ ] Firmware flashes successfully.
- [ ] Zephyr boot banner and application startup messages are visible on UART.
- [ ] Onboard LED toggles at approximately one-second full-cycle intervals.
- [ ] Pressing and releasing the BOOT button is reported over UART.
- [ ] Board revision, Zephyr revision, build command, flash runner and serial settings are recorded.

The C++ GPIO component sample at
[`samples/gpio_smoke_test`](./samples/gpio_smoke_test/) has completed a
successful compile/link verification for the configured PROCPU board target.
Hardware flashing and runtime checks are still to be recorded.

## Next increment

After successful bring-up, record the verified board revision and start the external hardware pin map. Sensor and relay pins must be checked for pin conflicts, voltage compatibility, safe boot behavior and power-domain implications before they are configured in devicetree.

## Component samples

Independent firmware samples live under [`samples/`](./samples/). Each sample is
a small Zephyr application that exercises one component or integration concern.
Build and run a sample before adding it to the main application.
