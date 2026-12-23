# System Requirements

**Project:** ESP32 Home Automation  
**Document status:** Initial baseline — review required  
**Target controller:** DOIT ESP32 DevKit V1  
**Firmware platform:** Zephyr RTOS

## 1. Purpose

Develop a single-controller residential home-automation prototype that reads local sensors, executes configurable local rules, and exposes telemetry and low-voltage DC relay control through MQTT.

## 2. Intended setting and users

- **Setting:** A residential indoor environment with a local Wi-Fi access point and an MQTT broker reachable over the network.
- **Primary user:** The homeowner/operator who monitors sensor readings and controls the configured DC loads using an MQTT-compatible mobile client.
- **Developer/operator:** One embedded-systems contributor responsible for hardware, firmware, integration and verification.

## 3. System scope

### 3.1 In scope for the baseline

- DOIT ESP32 DevKit V1 as the only controller.
- Zephyr-based firmware written in C and C++; C++17 is used for component
  abstractions and application services, while Zephyr C APIs remain at the
  driver boundary.
- HC-SR04 distance sensing.
- Digital IR obstacle/proximity detection.
- LM35 analog temperature measurement.
- GY-521 / MPU-6050 accelerometer and gyroscope acquisition.
- Two relay-controlled low-voltage DC output branches.
- Wi-Fi connectivity and MQTT publish/subscribe.
- Local automation rules, UART diagnostics and persistent configuration.

### 3.2 Optional or deferred

- BLE-based local provisioning/control.
- A7670C cellular modem operation. The modem is retained for interface study; cellular service is not a baseline dependency. Antenna, RF and power requirements must be resolved before enabling it.
- OTA firmware updates, cloud dashboards, multi-room/multi-node support and AC mains switching.

## 4. Functional requirements

| ID | Requirement |
|---|---|
| FR-001 | The firmware shall initialize the Zephyr runtime and report startup through UART diagnostics. |
| FR-002 | The system shall acquire distance measurements from the HC-SR04 with timeout and invalid-echo handling. |
| FR-003 | The system shall sample the IR sensor and report its configured active/inactive state. |
| FR-004 | The system shall sample the LM35 output through an ESP32 ADC input and convert it to temperature using a documented calibration/conversion method. |
| FR-005 | The system shall communicate with the GY-521 / MPU-6050 over I2C and acquire accelerometer and gyroscope data. |
| FR-006 | The system shall validate sensor readings and make sensor faults visible to the application. |
| FR-007 | The system shall connect to a configured Wi-Fi access point. |
| FR-008 | The system shall connect to a configured MQTT broker and recover from network/broker interruption. |
| FR-009 | The system shall publish configured sensor telemetry through MQTT. |
| FR-010 | The system shall accept only validated commands addressed to the configured device and supported relay outputs. |
| FR-011 | The system shall control two relay driver outputs independently. |
| FR-012 | The system shall publish relay state/result after processing a valid command. |
| FR-013 | The system shall evaluate configured local automation rules using valid sensor data. |
| FR-014 | The system shall define deterministic precedence between local automation and remote relay commands. |
| FR-015 | The system shall retain approved configuration across restart using non-volatile storage. |
| FR-016 | The system shall expose startup, connectivity, sensor and actuator diagnostics over UART. |

## 5. Non-functional requirements

| ID | Requirement |
|---|---|
| NFR-001 | The firmware shall be modular, with separate sensor, actuator, automation, connectivity and application responsibilities. |
| NFR-002 | Network interruptions shall not block sensor sampling or local safety logic indefinitely. |
| NFR-003 | Invalid or stale sensor data shall not trigger an automation action. |
| NFR-004 | Incoming MQTT commands shall be length-checked, parsed and validated before actuation. |
| NFR-005 | Production remote MQTT communication shall use broker authentication and TLS where supported by the selected broker/network configuration. |
| NFR-006 | Credentials and private keys shall not be committed to source control. |
| NFR-007 | Relay outputs shall default to a defined safe state during reset, initialization and detected faults. |
| NFR-008 | RAM, flash, stack and scheduling usage shall be measured during integration. |
| NFR-009 | Every requirement shall have a verification method and recorded result before project acceptance. |

## 6. Hardware and electrical constraints

1. ESP32 GPIO is 3.3V logic. The HC-SR04 ECHO signal is commonly 5V; use a correctly designed divider or level shifter before connecting it to an ESP32 input.
2. Verify the exact LM35 supply, output range, ADC input selection, attenuation and calibration against the sensor and ESP32 documentation.
3. Verify the GY-521 module supply and I2C pull-up voltage. SDA/SCL must not be pulled up to 5V.
4. Confirm the IR module's output polarity and voltage level before assigning a GPIO.
5. Do not drive relay coils directly from ESP32 GPIO. Use a suitable transistor/MOSFET driver and coil transient suppression unless the purchased relay board already provides appropriate driver circuitry.
6. The switched 3.3V rail must be a separate load branch. Do not switch the ESP32's own 3.3V supply with a relay controlled by that same ESP32.
7. Verify relay contact ratings, load current, inrush and supply capacity before connecting loads.
8. This design is limited to low-voltage DC. Do not connect household AC mains as part of this prototype.

## 7. Verification approach

- Unit tests for conversion, validation, command parsing and automation decisions.
- Bench tests for each sensor and relay driver.
- Integration tests for Wi-Fi and MQTT publish/subscribe.
- Fault tests for sensor timeout, invalid data, broker loss, Wi-Fi loss, reset and power recovery.
- Evidence should include test procedure, expected result, observed result and pass/fail status.

## 8. Open decisions to close before hardware integration

- Confirm the exact DOIT ESP32 DevKit V1 board revision and ESP32 module marking.
- Confirm whether the two JQC3F-05VDC-C relays are bare relays or mounted relay modules.
- Confirm the intended loads and current ratings for the switched 5V and 3.3V branches.
- Select the MQTT broker and mobile MQTT client.
- Confirm the Wi-Fi credential provisioning approach.
- Confirm sensor module variants and wiring.
- Confirm whether BLE local provisioning is required in the first release.
