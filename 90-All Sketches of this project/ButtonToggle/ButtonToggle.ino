/*
  ButtonToggle: press once for on, press again for off.
  Wiring: same as ButtonLED.
*/

const int BUTTON_PIN = 27;
const int LED_PIN = 26;

bool ledOn = false;       // remembers whether the LED is on
bool wasPressed = false;  // remembers the button from the last pass

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  bool pressed = (digitalRead(BUTTON_PIN) == LOW);

  if (pressed != wasPressed) {  // the button has changed
    delay(50);                  // wait for the contacts to settle
    pressed = (digitalRead(BUTTON_PIN) == LOW);  // read it again

    if (pressed && !wasPressed) {  // a new press, not a release
      ledOn = !ledOn;              // swap on and off
      digitalWrite(LED_PIN, ledOn ? HIGH : LOW);
      Serial.println(ledOn ? "LED on" : "LED off");
    }
    wasPressed = pressed;
  }
}
