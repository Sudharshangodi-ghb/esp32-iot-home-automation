# Firmware Component Samples

Component samples verify hardware and Zephyr features independently before
they are integrated into the application firmware.

| Sample | Component / feature | Status |
|---|---|---|
| [`gpio_smoke_test`](./gpio_smoke_test/) | C++ GPIO components, LED blinking, BOOT button polling, cooperative timing and heartbeat logging | Ready |
| `ir_sensor` | Digital IR input and debouncing | Planned |
| `hcsr04` | Ultrasonic GPIO timing and timeout handling | Planned |
| `lm35_adc` | ADC conversion and temperature calibration | Planned |
| `mpu6050_i2c` | I2C sensor acquisition | Planned |
| `relay_outputs` | Safe relay GPIO state and fault behavior | Planned |
| `wifi_manager` | Wi-Fi connection and reconnect state machine | Planned |
| `mqtt_client` | MQTT publish/subscribe and command validation | Planned |

## Build a sample

From the Zephyr west workspace (`~/zephyrproject`), use the repository-relative
path:

```sh
cd ~/zephyrproject
export PATH="$HOME/.local/share/pipx/venvs/west/bin:$PATH"
west build -b doit_esp32_devkit_v1/esp32/procpu \
  esp32-iot-home-automation/firmware/samples/gpio_smoke_test \
  --pristine
west flash
```

Alternatively, from the repository root
(`~/zephyrproject/esp32-iot-home-automation`), use the local path:

```sh
cd ~/zephyrproject/esp32-iot-home-automation
west build -b doit_esp32_devkit_v1/esp32/procpu firmware/samples/gpio_smoke_test --pristine
west flash
```

Open the serial console at 115200 baud. The GPIO smoke test should blink the
onboard LED and report BOOT button changes over UART.
