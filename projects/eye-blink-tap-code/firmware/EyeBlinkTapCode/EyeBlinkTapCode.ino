// Reference reconstruction; not the original hardware-tested firmware.
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <WiFi.h>
#include <WebServer.h>

constexpr int IR_PIN = 18;
constexpr int ACTIVE_LEVEL = LOW;
constexpr unsigned long DEBOUNCE_MS = 50;
constexpr unsigned long GROUP_GAP_MS = 1000;
constexpr unsigned long ROW_TIMEOUT_MS = 8000;
constexpr size_t MAX_TEXT = 256;

const char* AP_NAME = "EyeBlink-TapCode";
const char* AP_PASSWORD = "ChangeThis123";
LiquidCrystal_I2C lcd(0x27, 16, 2);
WebServer server(80);

const char alphabet[5][5] = {
  {'A','B','C','D','E'},
  {'F','G','H','I','J'},
  {'L','M','N','O','P'},
  {'Q','R','S','T','U'},
  {'V','W','X','Y','Z'}
};

String message;
int rawState, stableState;
unsigned long changedAt = 0, lastBlink = 0, rowAt = 0;
int count = 0, row = 0;

const char PAGE[] = R"HTML(
<!doctype html><html><meta name="viewport" content="width=device-width, initial-scale=1">
<title>Eye Blink Communicator</title>
<body><h1>Eye Blink Communicator</h1><pre id="message" style="white-space:pre-wrap;font-size:1.5rem"></pre>
<script>
async function refresh() {
  try {
    const response = await fetch('/text', {cache:'no-store'});
    if (response.ok) document.getElementById('message').textContent = await response.text();
  } catch (e) { /* retry on next poll */ }
  setTimeout(refresh, 300);
}
refresh();
</script></body></html>
)HTML";

void appendCharacter(char c) {
  if (message.length() >= MAX_TEXT) message.remove(0, 1);
  message += c;
  Serial.println(message);
  size_t start = message.length() > 32 ? message.length() - 32 : 0;
  String visible = message.substring(start);
  while (visible.length() < 32) visible += ' ';
  lcd.setCursor(0, 0);
  lcd.print(visible.substring(0, 16));
  lcd.setCursor(0, 1);
  lcd.print(visible.substring(16, 32));
}

void finishGroup(unsigned long now) {
  int n = count;
  count = 0;
  if (n < 1 || n > 5) {
    row = 0;
    Serial.println("Invalid blink group");
    return;
  }
  if (row == 0) {
    row = n;
    rowAt = now;
  } else {
    appendCharacter(alphabet[row - 1][n - 1]);
    row = 0;
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(IR_PIN, INPUT);
  rawState = stableState = digitalRead(IR_PIN);
  changedAt = millis();
  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();
  lcd.print("Blink code ready");

  WiFi.mode(WIFI_AP);
  if (WiFi.softAP(AP_NAME, AP_PASSWORD)) {
    Serial.print("Receiver URL: http://");
    Serial.println(WiFi.softAPIP());
    server.on("/", HTTP_GET, []() {
      server.send(200, "text/html", PAGE);
    });
    server.on("/text", HTTP_GET, []() {
      server.sendHeader("Cache-Control", "no-store");
      server.send(200, "text/plain", message);
    });
    server.begin();
  } else {
    Serial.println("Wi-Fi AP failed; local LCD still available");
  }
}

void loop() {
  unsigned long now = millis();
  int input = digitalRead(IR_PIN);
  if (input != rawState) {
    rawState = input;
    changedAt = now;
  }

  // Complete the previous group before accepting a new blink.
  if (count > 0 && now - lastBlink >= GROUP_GAP_MS) finishGroup(now);
  if (row != 0 && count == 0 && now - rowAt >= ROW_TIMEOUT_MS) row = 0;

  if (rawState != stableState && now - changedAt >= DEBOUNCE_MS) {
    stableState = rawState;
    if (stableState == ACTIVE_LEVEL) {
      if (count < 6) ++count;  // 6 is an invalid group; avoid overflow.
      lastBlink = now;
    }
  }
  server.handleClient();
}
