#include <Wire.h>

void setup() {
  Serial.begin(115200);
  Wire.begin(6, 7);   // SDA=6, SCL=7
  Serial.println("\nI2C scanner");
}

void loop() {
  byte error, address;

  Serial.println("Scanning...");

  for (address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    error = Wire.endTransmission();

    if (error == 0) {
      Serial.print("Device found at 0x");
      if (address < 16) Serial.print("0");
      Serial.println(address, HEX);
    }
  }

  Serial.println("Done.\n");
  delay(2000);
}
