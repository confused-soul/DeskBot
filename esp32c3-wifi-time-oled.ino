#include <WiFi.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "time.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// 👉 your WiFi
const char* ssid = " Krypton";
const char* password = "15100927";

// NTP (time server)
const char* ntpServer = "0.pool.ntp.org";
const long gmtOffset_sec = 19800;     // India: +5:30 = 5*3600 + 30*60
const int daylightOffset_sec = 0;

void setup() {
  Serial.begin(9600);

  // OLED
  Wire.begin(6, 7);   // SDA=GP6, SCL=GP7 (your pins)
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 allocation failed");
    while (true);
  }
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Connecting WiFi...");
  display.display();

  // Wi-Fi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("WiFi connected!");
  display.display();
  delay(800);

  // Get time from NTP
  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
}

void loop() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    Serial.println("Failed to obtain time");
    return;
  }

  char buffer[20];
  strftime(buffer, sizeof(buffer), "%H:%M:%S", &timeinfo);

  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(15, 20);
  display.println(buffer);
  display.display();

  delay(1000);
}
