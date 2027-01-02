/*
  I2CScan: calls every I2C address and lists the devices that answer.
  Wiring: OLED SDA -> D21 (S pin), SCL -> D22 (S pin),
          VCC -> V pin (3.3 V), GND -> G pin
*/

#include <Wire.h>

const int SDA_PIN = 21;
const int SCL_PIN = 22;

void setup() {
  Serial.begin(115200);
  Wire.begin(SDA_PIN, SCL_PIN);
}

void loop() {
  int found = 0;
  Serial.println("Calling all addresses...");

  for (int address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    if (Wire.endTransmission() == 0) {  // 0 means the device answered
      Serial.print("Device answered at 0x");
      if (address < 16) {
        Serial.print("0");
      }
      Serial.println(address, HEX);
      found = found + 1;
    }
  }

  if (found == 0) {
    Serial.println("Nothing answered. Check the wiring.");
  }
  delay(3000);
}
