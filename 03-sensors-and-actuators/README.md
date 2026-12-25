# 03 Sensors and actuators

**Status: planned.** One field device per lesson: how it works, how to wire it, how far to trust it.

| Folder | Device | Process idea |
|---|---|---|
| `01-temperature-humidity-dht11` | DHT11 | Ambient monitoring, sensor lag |
| `02-ultrasonic-level` | Ultrasonic sensor | Non-contact level, distance to % level. Needs a divider on ECHO. |
| `03-gas-mq2` | MQ-2 | Warm-up, baseline, alarm setpoint. Needs a divider on AO. |
| `04-soil-moisture` | Soil moisture sensor | Two-point calibration, wet and dry |
| `05-presence-and-counting` | IR, PIR and laser | Conveyor counting, occupancy, beam break |
| `06-relay` | 1-channel relay | Interposing relay. Low-voltage loads only. |
| `07-servo` | Servo motor | Valve positioner, 0–100% to angle |
| `08-rfid` | RFID reader | Material and operator identification |
| `09-sound` | Microphone and amplifier | Machine noise trending, voice alarms |

Every lesson will answer the questions you'd ask of any instrument: what range, what accuracy, how fast, how does it fail, and what does the controller see when it fails?

---

Previous: [02 ESP32 fundamentals](../02-esp32-fundamentals/README.md) · Next: [04 Process projects](../04-process-projects/README.md)
