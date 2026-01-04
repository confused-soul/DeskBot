void setup() {
  // initialize digital pin led as an output
  pinMode(8, OUTPUT);
}

void loop() {
  digitalWrite(8, HIGH);    // turn the LED on
  delay(2000);
  digitalWrite(8, LOW);    // turn the LED off
  delay(1000);
}