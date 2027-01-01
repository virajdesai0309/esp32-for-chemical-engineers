/*
  ButtonLED: the LED is on while you hold the button.
  Wiring: button between D27 (S pin) and GND
          D26 (S pin) -> 220 ohm resistor -> LED long leg, LED short leg -> GND
*/

const int BUTTON_PIN = 27;  // input
const int LED_PIN = 26;     // output

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);  // input, held HIGH inside the ESP32
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  if (digitalRead(BUTTON_PIN) == LOW) {  // LOW means pressed
    digitalWrite(LED_PIN, HIGH);         // LED on
  } else {
    digitalWrite(LED_PIN, LOW);          // LED off
  }
}
