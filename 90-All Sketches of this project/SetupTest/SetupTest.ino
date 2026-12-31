/*
  SetupTest: proves that the computer, USB cable, driver and ESP32 all work.
  No wiring is needed. Open the Serial Monitor at 115200 baud to see the messages.
*/

void setup() {
  // Runs once, each time the ESP32 starts: like a start-up sequence
  Serial.begin(115200);  // open the message line at 115200 baud
  delay(1000);           // give the Serial Monitor time to connect

  Serial.println();
  Serial.println("Hello from the ESP32");
  Serial.print("Chip model: ");
  Serial.println(ESP.getChipModel());
}

void loop() {
  // Runs again and again: like a PLC scan cycle
  Serial.print("Running for ");
  Serial.print(millis() / 1000);  // millis() = milliseconds since start-up
  Serial.println(" s");
  delay(2000);  // wait 2 seconds
}
