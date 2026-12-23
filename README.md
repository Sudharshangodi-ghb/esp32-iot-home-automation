# ESP32 Home Automation

An embedded home-automation prototype built around the **DOIT ESP32 DevKit V1**, **Zephyr RTOS**, Wi-Fi and MQTT. The system collects sensor data, evaluates local automation rules, and controls two low-voltage DC relay outputs. An MQTT-compatible mobile client is used for remote monitoring and control through a broker.

## Environment setup (before cloning)

Set up Zephyr and verify the DevKit by building the Zephyr Hello World sample
before cloning this project. The sample is part of the Zephyr source tree, so
this repository is not needed for the setup or board check. Follow
[setup.md](setup.md) first; after the sample builds successfully, clone this
repository and continue with [Build the initial firmware](#build-the-initial-firmware).

## Project baseline

| Area | Baseline |
|---|---|
| Controller | DOIT ESP32 DevKit V1 (ESP32-WROOM-32) |
| Zephyr board target | `doit_esp32_devkit_v1/esp32/procpu` |
| RTOS | Zephyr |
| Language | C++17 application and component samples |
| Primary network | Wi-Fi |
| Remote messaging | MQTT |
| Sensors | HC-SR04, IR obstacle/proximity sensor, LM35, GY-521 (MPU-6050) |
| Actuation | Two JQC3F-05VDC-C relay outputs with suitable driver circuitry |
| Diagnostics | UART logging |
| Persistent settings | Zephyr Settings/NVS (planned) |

The DOIT board has PROCPU and APPCPU targets. This project selects **PROCPU** for the initial application because its board devicetree exposes the UART console, onboard LED (`led0`) and BOOT button (`sw0`). See the [Zephyr board documentation](https://docs.zephyrproject.org/latest/boards/others/doit_esp32_devkit_v1/doc/index.html) and [PROCPU devicetree](https://github.com/zephyrproject-rtos/zephyr/blob/main/boards/others/doit_esp32_devkit_v1/doit_esp32_devkit_v1_procpu.dts). The current board documentation lists the board as not actively maintained; this is tracked as a project risk.

## Scope boundaries

- **MVP:** sensor acquisition, local control logic, Wi-Fi connectivity, MQTT telemetry and remote relay commands.
- **BLE:** optional local provisioning/control extension; not required for the first MQTT milestone.
- **A7670C cellular modem:** retained for interface study only. Cellular operation is out of scope until the RF/antenna and power requirements are resolved.
- **Electrical safety:** this prototype is limited to low-voltage DC switching. Household AC mains switching is not part of this project.

## Repository layout

```text
.
├── docs/
│   ├── architecture/
│   ├── requirements/
│   └── planning/
└── firmware/
    ├── README.md
    ├── CMakeLists.txt
    ├── prj.conf
    ├── samples/
    │   ├── README.md
    │   └── gpio_smoke_test/
    └── src/
        └── main.cpp
```

## Build component samples

Independent samples are built before integration into the main firmware. The
first sample exercises onboard GPIO from C++:

```sh
cd ~/zephyrproject
west packages pip --install
export PATH="$HOME/.local/share/pipx/venvs/west/bin:$PATH"
west build -b doit_esp32_devkit_v1/esp32/procpu \
  esp32-iot-home-automation/firmware/samples/gpio_smoke_test \
  --pristine
```

See [firmware/samples/README.md](firmware/samples/README.md) for the sample
plan and build procedure.

## Build the initial firmware

Assuming you followed [setup.md](setup.md) and cloned this repository to
`~/zephyrproject/esp32-iot-home-automation`, activate your Zephyr Python
environment, then fetch the Espressif HAL blobs from the Zephyr repository:

```sh
cd ~/zephyrproject/zephyr
west blobs fetch hal_espressif
```

Move up to the west workspace directory (`~/zephyrproject`) and build the
firmware using the repository's path relative to that directory:

```sh
cd ..
west build -b doit_esp32_devkit_v1/esp32/procpu esp32-iot-home-automation/firmware --pristine
```

The first application is a board smoke test: it blinks the onboard LED, polls the BOOT button, and emits UART logs. External sensor GPIOs, ADC channels, I2C settings and relay pins are intentionally not assigned until the physical board and wiring are checked.

After a successful build, connect the board over USB and use the board-supported flash runner and serial-console instructions in the Zephyr board documentation. Do not assume a flash runner is installed without checking `west flash -H`.

## Development workflow

- Use the GitHub Project board for planning and status.
- Use repository issues for requirements, implementation and verification work.
- Keep hardware pin assignments, electrical assumptions and test evidence in version-controlled documentation.
- Do not mark an issue Done until its acceptance criteria have been verified.

## Project documents

- [System requirements](docs/requirements/system-requirements.md)
- [System architecture](docs/architecture/system-architecture.md)
- [Development plan](docs/planning/development-plan.md)

## Initial engineering issues

- [#1 Requirements and acceptance criteria](https://github.com/Sudharshangodi-ghb/esp32-iot-home-automation/issues/1)
- [#2 System and detailed architecture](https://github.com/Sudharshangodi-ghb/esp32-iot-home-automation/issues/2)
- [#5 Zephyr bring-up](https://github.com/Sudharshangodi-ghb/esp32-iot-home-automation/issues/5)

## Current status

The requirements and architecture are established. The main firmware and
standalone GPIO component sample use C++17 and build for
`doit_esp32_devkit_v1/esp32/procpu`; flashing and physical LED/button
verification remain pending hardware validation.

Sensor drivers, relay control, Wi-Fi, MQTT, persistent configuration,
automation rules and integration tests have not yet been implemented.
