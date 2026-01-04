void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("Hello — ESP32C3 is alive!");
}

void loop() {
  Serial.println("Loop running...");
  delay(1000);
}
