/*
  StatusLamp: each button press moves to the next plant state.
  Wiring: RGB module R -> D16, G -> D17, B -> D18 (S pins), - -> GND
          button between D27 (S pin) and GND
*/

const int RED_PIN = 16;
const int GREEN_PIN = 17;
const int BLUE_PIN = 18;
const int BUTTON_PIN = 27;

int state = 0;            // 0 = stopped, 1 = running, 2 = warning, 3 = trip
bool wasPressed = false;

// Sets one colour to a brightness from 0 to 100%
void setPercent(int pin, int percent) {
  analogWrite(pin, map(percent, 0, 100, 0, 255));
}

// Mixes the three colours
void setColour(int red, int green, int blue) {
  setPercent(RED_PIN, red);
  setPercent(GREEN_PIN, green);
  setPercent(BLUE_PIN, blue);
}

// Shows the present state on the lamp and in the Serial Monitor
void showState() {
  if (state == 0) {
    setColour(0, 0, 10);    // dim blue
    Serial.println("STOPPED");
  } else if (state == 1) {
    setColour(0, 60, 0);    // green
    Serial.println("RUNNING");
  } else if (state == 2) {
    setColour(100, 25, 0);  // amber
    Serial.println("WARNING");
  } else {
    setColour(100, 0, 0);   // red
    Serial.println("TRIP");
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  showState();
}

void loop() {
  bool pressed = (digitalRead(BUTTON_PIN) == LOW);

  if (pressed != wasPressed) {  // the button has changed
    delay(50);                  // wait for the contacts to settle
    pressed = (digitalRead(BUTTON_PIN) == LOW);

    if (pressed && !wasPressed) {  // a new press
      state = state + 1;           // next state
      if (state > 3) {
        state = 0;                 // after TRIP, back to STOPPED
      }
      showState();
    }
    wasPressed = pressed;
  }
}
