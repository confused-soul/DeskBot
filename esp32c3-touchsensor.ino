#define TOUCH_PIN 4      // change if you wired to another pin
#define LED_PIN 8        // onboard LED on many ESP32-C3 boards (change if needed)

void setup() {
  Serial.begin(115200);

  pinMode(TOUCH_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);

  Serial.println("Touch sensor test started...");
}

void loop() {
  int value = digitalRead(TOUCH_PIN);

  if (value == HIGH) {
    Serial.println("TOUCHED");
    digitalWrite(LED_PIN, HIGH);
  } else {
    Serial.println("not touched");
    digitalWrite(LED_PIN, LOW);
  }

  delay(200);
}
