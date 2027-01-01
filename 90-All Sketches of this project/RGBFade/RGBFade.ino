/*
  RGBFade: ramps red, then green, then blue, from 0 to 100% and back.
  Wiring: RGB module R -> D16, G -> D17, B -> D18 (S pins), - -> GND
*/

const int RED_PIN = 16;
const int GREEN_PIN = 17;
const int BLUE_PIN = 18;

// Sets one colour to a brightness from 0 to 100%
void setPercent(int pin, int percent) {
  int value = map(percent, 0, 100, 0, 255);  // scale 0-100% to 0-255
  analogWrite(pin, value);
}

// Ramps one colour up, then down
void ramp(int pin) {
  for (int percent = 0; percent <= 100; percent++) {
    setPercent(pin, percent);
    delay(15);
  }
  for (int percent = 100; percent >= 0; percent--) {
    setPercent(pin, percent);
    delay(15);
  }
}

void setup() {
  // analogWrite sets up the pins, so there is nothing to do here
}

void loop() {
  ramp(RED_PIN);
  ramp(GREEN_PIN);
  ramp(BLUE_PIN);
}
