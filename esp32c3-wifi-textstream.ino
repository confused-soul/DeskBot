#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "time.h"

// ------- OLED ------
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// ------- WIFI ------
const char* ssid = " Krypton";
const char* password = "15100927";

// ------- WEB SERVER ------
WebServer server(80);

// ------- TEXT CONFIG ------
String textInput = "";
uint16_t typeDelay = 80;
uint8_t textSize = 1;

// fonts
#include <Fonts/FreeSans9pt7b.h>
#include <Fonts/FreeMonoBold12pt7b.h>
#include <Fonts/FreeSerifItalic18pt7b.h>

const GFXfont* selectedFont = NULL;

// -----------------------------------------------------
String webpage() {
  String html =
    "<!DOCTYPE html><html><head>"
    "<meta name='viewport' content='width=device-width, initial-scale=1'/>"
    "<style>body{font-family:Arial;padding:18px;}input,select{padding:6px;margin:6px 0;font-size:15px;}button{padding:8px 16px;font-size:16px;}</style>"
    "</head><body>"
    "<h2>OLED Streaming Text</h2>"
    "<form action='/set' method='GET'>"

    "<label>Text:</label><br>"
    "<input name='t' placeholder='Enter text' required><br>"

    "<label>Font:</label><br>"
    "<select name='f'>"
    "<option value='default'>Default</option>"
    "<option value='sans'>FreeSans 9pt</option>"
    "<option value='mono'>FreeMono Bold 12pt</option>"
    "<option value='serif'>FreeSerif Italic 18pt</option>"
    "</select><br>"

    "<label>Size (1–3 for default font):</label><br>"
    "<input name='s' type='number' value='1' min='1' max='3'><br>"

    "<label>Speed (ms per letter):</label><br>"
    "<input name='d' type='number' value='80' min='5'><br><br>"

    "<button type='submit'>Show</button>"
    "</form>"
    "</body></html>";

  return html;
}

// -----------------------------------------------------
void handleRoot() {
  server.send(200, "text/html", webpage());
}

void handleSet() {
  if (server.hasArg("t"))
    textInput = server.arg("t");

  if (server.hasArg("d"))
    typeDelay = server.arg("d").toInt();

  if (server.hasArg("s"))
    textSize = server.arg("s").toInt();

  String f = server.arg("f");

  if (f == "sans") selectedFont = &FreeSans9pt7b;
  else if (f == "mono") selectedFont = &FreeMonoBold12pt7b;
  else if (f == "serif") selectedFont = &FreeSerifItalic18pt7b;
  else selectedFont = NULL; // default

  server.send(200, "text/html",
    "<p>Updated! Showing on OLED…</p><a href='/'>Back</a>");
}

// -----------------------------------------------------
void typingEffect(const String& s) {

  display.clearDisplay();

  // font
  display.setFont(selectedFont);

  // default font -> size works
  if (selectedFont == NULL)
    display.setTextSize(textSize);
  else
    display.setTextSize(1);

  display.setTextColor(SSD1306_WHITE);

  int x = 0;
  int y = (selectedFont ? 30 : 10);

  String shown = "";

  for (int i = 0; i < s.length(); i++) {
    shown += s[i];

    display.clearDisplay();
    display.setCursor(x, y);
    display.print(shown);
    display.display();

    delay(typeDelay);
  }
}

// -----------------------------------------------------
void setup() {
  Serial.begin(115200);

  Wire.begin(6, 7); // change if needed
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 failed");
    while (true);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 10);
  display.println("Connecting WiFi...");
  display.display();

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(400);
    Serial.print(".");
  }

  Serial.println("\nIP: ");
  Serial.println(WiFi.localIP());

  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("Connected!");
  display.setCursor(0, 15);
  display.println(WiFi.localIP());
  display.display();

  server.on("/", handleRoot);
  server.on("/set", handleSet);
  server.begin();
}

// -----------------------------------------------------
void loop() {
  server.handleClient();

  if (textInput.length() > 0) {
    typingEffect(textInput);
    textInput = "";   // remove this line if you want it to repeat forever
  }
}
