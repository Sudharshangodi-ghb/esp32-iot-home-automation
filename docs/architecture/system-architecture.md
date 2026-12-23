# System Architecture

**Status:** Initial architecture baseline — implementation details subject to hardware validation.

## 1. System context

```text
                 Residential Wi-Fi network
                           |
                  +-------------------+
                  |    MQTT Broker    |
                  +-------------------+
                     ^           |
              telemetry           | commands / state
                     |           v
+--------------------+-----------+--------------------+
|               DOIT ESP32 DevKit V1                  |
|                                                     |
|  +--------------+     +--------------------------+  |
|  | Sensor layer | --> | Application / Rule Engine|  |
|  +--------------+     +--------------------------+  |
|                               |                     |
|                               v                     |
|                       +---------------+             |
|                       | Actuator layer|             |
|                       +---------------+             |
|                               |                     |
|                         Relay drivers                |
+-------------------------------|---------------------+
                                v
                    Low-voltage DC load branches

     Mobile MQTT client <----> MQTT Broker
```

## 2. Hardware blocks

| Block | Device / interface | Responsibility |
|---|---|---|
| Controller | DOIT ESP32 DevKit V1 / ESP32-WROOM-32 | Application, Wi-Fi, BLE-capable SoC |
| Distance sensor | HC-SR04 / GPIO timing | Distance measurement |
| IR sensor | Digital GPIO input | Obstacle/proximity event |
| Temperature sensor | LM35 / ADC | Temperature measurement |
| Motion/orientation sensor | GY-521 (MPU-6050) / I2C | Acceleration and angular velocity |
| Output 1 | Relay 1 + protected driver | Switch an external low-voltage 5V DC branch |
| Output 2 | Relay 2 + protected driver | Switch an external low-voltage 3.3V DC branch |
| Diagnostics | UART | Boot and runtime logs |

Pin assignments are deliberately not fixed in this document. They will be added after the exact board revision, sensor modules, relay wiring and power domains have been inspected.

## 3. Firmware layers

The application implementation uses C++17 for component classes and application
state, with Zephyr's C API used at the board and device boundary. Independent
C++ component samples live in `firmware/samples/` and become reusable modules
only after their hardware behavior and API behavior are verified.

1. **Board and Zephyr services:** kernel, device tree, GPIO, ADC, I2C, UART, Wi-Fi and storage drivers.
2. **Device interfaces:** HC-SR04, IR, LM35 and MPU-6050 acquisition modules; relay output driver.
3. **Application services:** sensor manager, actuator manager, automation/rule engine and configuration manager.
4. **Connectivity services:** Wi-Fi manager and MQTT client.
5. **Application coordinator:** startup sequencing, health monitoring and overall state management.

Application logic should depend on module interfaces rather than directly manipulating peripheral registers or GPIO pins.

## 4. Runtime data flow

### 4.1 Telemetry path

1. Sensor modules acquire measurements.
2. The sensor manager validates readings and timestamps them.
3. The automation engine evaluates applicable rules using valid, sufficiently recent data.
4. The MQTT publisher serializes configured telemetry and publishes it.
5. The mobile MQTT client displays the received measurements.

### 4.2 Remote command path

1. Mobile client publishes a command to the device command topic.
2. MQTT client receives the payload.
3. Command parser checks topic, device identity, payload length, schema and allowed values.
4. Actuator manager checks the requested state and policy.
5. Relay driver updates the relevant output.
6. Device publishes command result and current logical output state.

The commanded state and actual electrical state must not be represented as identical unless feedback hardware is available. Without contact feedback, report the state as the commanded/driver output state.

### 4.3 Local automation path

Sensor manager -> validated sample/event -> rule engine -> actuator command queue -> actuator manager -> relay driver.

Local automation must remain functional during MQTT outages. Remote communication must not be allowed to block local control processing.

## 5. Proposed MQTT topic namespace

Use a stable device identifier, for example `home/<device_id>/...`.

| Topic | Direction | Purpose |
|---|---|---|
| `home/<device_id>/availability` | Device -> broker | Online/offline availability |
| `home/<device_id>/telemetry/temperature` | Device -> broker | LM35 measurement |
| `home/<device_id>/telemetry/distance` | Device -> broker | HC-SR04 measurement |
| `home/<device_id>/telemetry/ir` | Device -> broker | IR state/event |
| `home/<device_id>/telemetry/imu` | Device -> broker | MPU-6050 data |
| `home/<device_id>/command/relay/1/set` | Client -> device | Relay 1 requested state |
| `home/<device_id>/command/relay/2/set` | Client -> device | Relay 2 requested state |
| `home/<device_id>/state/relay/1` | Device -> broker | Relay 1 logical/driver state |
| `home/<device_id>/state/relay/2` | Device -> broker | Relay 2 logical/driver state |

QoS, retained-message policy, payload schema and authentication/ACL rules must be fixed in the MQTT interface specification before integration.

## 6. Concurrency model

Initial proposed execution contexts:

- Sensor sampling: periodic work or dedicated thread, depending on driver timing requirements.
- Automation evaluation: event/message-driven processing.
- Actuator manager: serialized command processing.
- MQTT/network: event-driven Zephyr network processing.
- System monitor: low-frequency health and diagnostics.

Use Zephyr message queues for data and command transfer. Use mutexes only for genuinely shared state. Do not run blocking network operations in timing-sensitive sensor or actuator contexts. Thread priorities, stack sizes and sampling periods will be measured and refined after the baseline builds.

## 7. Connectivity and security

- Wi-Fi is the primary network transport.
- MQTT is the primary remote messaging protocol.
- Use broker authentication and TLS for remote/untrusted networks.
- Store secrets outside source control.
- Validate topic and payload before any relay operation.
- Define reconnect/backoff and resubscription behavior.
- BLE remains optional and outside the first MQTT bring-up milestone.
- A7670C cellular operation remains deferred pending RF/antenna and power decisions.

## 8. Safety and fault behavior

- Relay GPIOs must have safe hardware defaults during reset and boot.
- Firmware initializes relay outputs to the agreed safe state before accepting commands.
- Invalid or stale sensor data must not trigger automatic actions.
- HC-SR04 echo timing must have a timeout.
- Network loss must not stop local automation.
- Switching the 3.3V load branch must never remove power from the ESP32 controller itself.
- Low-voltage DC only; AC mains is excluded.

## 9. Implementation sequence

1. Zephyr startup and UART logging.
2. Pin map and power interface validation.
3. Sensor acquisition modules, one at a time.
4. Relay driver and safe-state verification.
5. Wi-Fi connection manager.
6. MQTT telemetry and command handling.
7. Local automation rules.
8. Persistent configuration, diagnostics and integration verification.
