#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "time.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

const char* ssid = " Krypton";
const char* password = "15100927";

// NTP
const char* ntpServer = "0.pool.ntp.org";
const long gmtOffset_sec = 19800;   // India +5:30
const int daylightOffset_sec = 0;

WebServer server(80);

// name from webpage
String nameText = "";

// ---------------- HTML PAGE ----------------
String webpage() {
  String html =
    "<!DOCTYPE html>"
    "<html><head><meta name='viewport' content='width=device-width, initial-scale=1'/>"
    "<style> body{font-family:Arial;padding:20px;} input{padding:8px;font-size:16px;} "
    "button{padding:8px 14px;font-size:16px;} </style></head><body>"
    "<h2>Enter a Name</h2>"
    "<form action='/set' method='GET'>"
    "<input type='text' name='name' placeholder='Enter a name'/>"
    "<button type='submit'>Enter</button>"
    "</form>"
    "</body></html>";
  return html;
}

// root page
void handleRoot() {
  server.send(200, "text/html", webpage());
}

// handle set name
void handleSet() {
  if (server.hasArg("name")) {
    nameText = server.arg("name");
    Serial.print("Received name: ");
    Serial.println(nameText);
  }
  server.send(200, "text/html",
              "<p>Saved! Go back.</p><a href='/'>Back</a>");
}

// -------------------------------------------------

void setup() {
  Serial.begin(115200);

  // OLED
  Wire.begin(6, 7); // SDA,SCL (adjust if needed)
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 failed");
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
    delay(400);
    Serial.print(".");
  }

  Serial.println();
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("WiFi connected!");
  display.setCursor(0, 12);
  display.println(WiFi.localIP());
  display.display();
  delay(900);

  // NTP
  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);

  // Web routes
  server.on("/", handleRoot);
  server.on("/set", handleSet);
  server.begin();
}

void loop() {
  server.handleClient();

  // Get time
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) return;

  char timeStr[16];
  strftime(timeStr, sizeof(timeStr), "%H:%M:%S", &timeinfo);

  display.clearDisplay();

  // greeting
  display.setTextSize(1);
  display.setCursor(0, 0);

  if (nameText.length() > 0) {
    display.print("Hi ");
    display.println(nameText);
  } else {
    display.println("Hi — enter name");
  }

  // time
  display.setTextSize(2);
  display.setCursor(10, 28);
  display.println(timeStr);

  display.display();

  delay(300);
}
