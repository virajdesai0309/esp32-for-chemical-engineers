/*
  BlinkLED: turns an LED on and off, one second each.
  Wiring: D26 (S pin) -> 220 ohm resistor -> LED long leg, LED short leg -> GND
*/

const int LED_PIN = 26;  // the LED is connected to D26

void setup() {
  // Runs once at start-up
  pinMode(LED_PIN, OUTPUT);  // make D26 an output
}

void loop() {
  // Runs again and again
  digitalWrite(LED_PIN, HIGH);  // LED on
  delay(1000);                  // wait 1000 milliseconds (1 second)
  digitalWrite(LED_PIN, LOW);   // LED off
  delay(1000);                  // wait 1 second
}
