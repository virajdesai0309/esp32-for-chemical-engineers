# Electronics in process terms

Analogies are for building intuition. Use the equations for the answers.

## Quantities

| Electronics | Process | Where it breaks down |
|---|---|---|
| Voltage | Pressure difference | Works well. Like ΔP, it is always between two points. |
| Current | Flow rate | A broken wire doesn't leak. Flow just stops. |
| Resistance | Resistance to flow | Linear, like laminar flow. Turbulent ΔP goes with Q². |
| Power (V × I) | Hydraulic power (ΔP × Q) | Works well. In a resistor it all becomes heat. |
| Ground | Atmospheric datum and return header | It is a chosen reference, not always the actual earth |

## Parts

| Electronics | Process | Where it breaks down |
|---|---|---|
| Resistor | Restriction in a line | See resistance above |
| Diode | Spring-loaded NRV | The opening voltage is still dropped while conducting, about 0.7 V for silicon |
| LED | NRV that lights up on forward flow | Needs a separate current limit |
| Capacitor | Small surge vessel with a flexible diaphragm | Steady flow can't pass through, only changes |
| Inductor or coil | Inertia of liquid in a long pipe | Interrupt it suddenly and you get a voltage spike, like water hammer |
| Switch | Isolation valve | Closed switch = open valve |
| Transistor | Pilot-operated valve | Small signal, large flow. Not always linear. |
| Relay | Solenoid-actuated valve on a separate system | The control and load circuits are electrically isolated |
| Voltage regulator | Pressure control valve | Has a minimum pressure drop, a maximum flow, and can overheat |
| Voltage divider | Two restrictions with a tapping between | Signal only. Drawing current changes the reading. |
| Pull-up resistor | Small purge holding a dead leg at pressure | It sets a default state; it doesn't supply power |
| Short circuit | Wide-open bypass from discharge to suction | Damage by overheating, within moments |

## Systems

| Electronics | Control system |
|---|---|
| ESP32 | PLC or RTU |
| Digital input / output | DI / DO card |
| Analog input (ADC) | AI card |
| PWM | Time-proportioned output |
| Program loop | PLC scan cycle |
| I2C bus | Digital fieldbus with addressed devices |
| MQTT over Wi-Fi | Telemetry to SCADA |
| Sensor module | Transmitter |
| Breadboard | Terminal strip |
