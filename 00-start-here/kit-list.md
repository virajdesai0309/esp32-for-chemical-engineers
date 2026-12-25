# Kit list

The parts used in this repo, and what each one resembles in a plant. Modules vary between sellers, so check the pin labels on yours before wiring.

The photos show the parts I am using. In the first one, the ESP32 is already plugged into its expansion board.

Parts marked **Pins need soldering** are set aside for now. You can skip them until a later lesson covers soldering.

## Core parts

| Photo | Part | What it does | Plant equivalent |
|:---:|---|---|---|
| <img src="images/20-esp32-expansion-board.jpg" width="140" alt="ESP32 board"> | ESP32 board | Reads inputs, runs logic, drives outputs, talks over Wi-Fi | PLC or RTU |
| As above | Expansion board | Brings the ESP32 pins out to easier connections | Marshalling panel |
| <img src="images/21-breadboard.jpg" width="140" alt="Breadboard"> | Breadboard | Joins parts without soldering | Terminal strip |
| <img src="images/22-jumper-m-m.jpg" width="140" alt="Male-to-male jumpers"><br><img src="images/23-jumper-m-f.jpg" width="140" alt="Male-to-female jumpers"><br><img src="images/24-jumper-f-f.jpg" width="140" alt="Female-to-female jumpers"> | Jumper wires: M-M, M-F, F-F (top to bottom) | Make connections. M plugs into a breadboard, F fits over a pin. | Field cabling |
| <img src="images/25-resistors.jpg" width="140" alt="Resistors, assorted"> | Resistors, assorted | Limit current and set voltages | Restriction orifice |

## Operator inputs and indicators

| Photo | Part | What it does | Plant equivalent |
|:---:|---|---|---|
| <img src="images/26-leds.jpg" width="140" alt="LEDs: red, yellow, green, blue, clear"> | LEDs: red, yellow, green, blue, clear | Light up with forward current | Status lamps |
| <img src="images/27-rgb-led.jpg" width="140" alt="RGB LED (KY-016)"> | RGB LED (KY-016) | One LED that mixes red, green and blue | Stack light |
| <img src="images/28-ws2812-led.jpg" width="140" alt="WS2812 LED"> | WS2812 LED | Colour LED controlled by data on one wire. **Pins need soldering.** | Annunciator or bar graph |
| <img src="images/29-oled-display.jpg" width="140" alt="OLED display, 0.96 inch"> | OLED display, 0.96 inch | Shows text and small graphics | Local indicator (TI, LI, PI) |
| <img src="images/30-buzzer.jpg" width="140" alt="Buzzer module"> | Buzzer module | Makes a sound | Alarm horn |
| <img src="images/31-push-buttons.jpg" width="140" alt="Push button"> | Push button | Connects only while pressed | Acknowledge or start button |
| <img src="images/32-button-module.jpg" width="140" alt="Push button module (HW-483)"> | Push button module (HW-483) | The same kind of button, on a board with its own resistor and pins | Acknowledge or start button |
| <img src="images/33-touch-sensor.jpg" width="140" alt="Touch sensor"> | Touch sensor | Detects a finger. **Pins need soldering.** | HMI button |

## Sensors

| Photo | Part | What it measures | Process use to explore | Watch for |
|:---:|---|---|---|---|
| <img src="images/34-ldr.jpg" width="140" alt="LDR"> | LDR | Light | Turbidity idea, lamp-on proof | Not calibrated |
| <img src="images/35-dht11.jpg" width="140" alt="DHT11"> | DHT11 | Air temperature and humidity | Warehouse or dryer-room monitoring | Slow and coarse. Not waterproof. |
| <img src="images/36-ultrasonic.jpg" width="140" alt="Ultrasonic (sonar)"> | Ultrasonic ("sonar") | Distance | Non-contact tank level | **ECHO may be 5 V: use a divider** |
| <img src="images/37-mq2.jpg" width="140" alt="MQ-2"> | MQ-2 | Smoke and flammable gas | Gas alarm logic | **AO may be 5 V: use a divider.** Gets warm. Trend only, not a calibrated reading. |
| <img src="images/38-soil-moisture.jpg" width="140" alt="Soil moisture"> | Soil moisture | Moisture between probes | Bulk solid moisture, wet/dry point | Exposed-metal probes corrode |
| <img src="images/39-ir-sensor.jpg" width="140" alt="IR sensor"> | IR sensor | Reflected infrared at short range | Counting items on a conveyor | Affected by colour and sunlight |
| <img src="images/40-pir-sensor.jpg" width="140" alt="PIR sensor"> | PIR sensor | Moving warm bodies | Occupancy in a restricted area | Needs time to settle after power-up |
| <img src="images/41-laser.jpg" width="140" alt="Laser module"> | Laser module | Emits a beam | Beam-break counting | **Eye hazard.** The one pictured only emits, so it needs a light sensor, such as the LDR, to detect the beam. |
| <img src="images/42-rfid.jpg" width="140" alt="RFID reader"> | RFID reader | Tag identity | Operator ID, raw material verification | Many RC522 boards are **3.3 V only**. **Pins need soldering.** |
| – | Microphone | Sound | Machine noise trending | Check whether output is analog or digital |

## Actuators

| Photo | Part | What it does | Plant equivalent | Watch for |
|:---:|---|---|---|---|
| <img src="images/43-servo.jpg" width="140" alt="Servo motor"> | Servo motor | Moves to a commanded angle | Control valve with positioner | Power from 5 V, not from a signal pin |
| <img src="images/44-relay.jpg" width="140" alt="Relay, 1 channel"> | Relay, 1 channel | Small signal switches a separate circuit | Interposing relay or motor starter | **Low-voltage loads only in this repo** |
| – | Sound amplifier | Drives a speaker | PA system | Needs a speaker |

## Not in the kit, but useful

| Part | Why |
|---|---|
| Digital multimeter | Measuring and fault finding |
| 10 kΩ potentiometer | A hand-turned stand-in for any 0–100% transmitter signal |
| DS18B20 waterproof probe | Measuring liquid temperature. The DHT11 can't go in water. |
| Ordinary diode (1N4007) and a few capacitors | To see NRV and surge-vessel behaviour directly |

The MQ-2 maker specifies [at least 48 hours of preheating](https://www.winsen-sensor.com/d/files/manual/mq-2.pdf) for its standard test conditions, so don't trust readings from the first few minutes.
