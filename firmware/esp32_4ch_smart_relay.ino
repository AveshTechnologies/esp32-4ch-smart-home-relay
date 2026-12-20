/*
 * ESP32 4-Channel Smart Home Relay Controller (Wi-Fi Web UI + Manual Override)
 * Open-Source Starter Firmware by Avesh Technologies (https://aveshtech.in)
 * Hardware Kit: https://aveshtech.in/projects/esp32-voice-app-4ch-smart-home-relay/
 */

#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>

const char* WIFI_SSID = "YOUR_WIFI_SSID";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";

// Boot-safe ESP32 relay pins (Active-LOW relay board)
const uint8_t RELAY_PINS[4]  = {26, 27, 25, 33};
const uint8_t SWITCH_PINS[4] = {13, 14, 32, 35}; // GPIO35 needs external 10k pull-up to 3.3V

bool relayState[4] = {false, false, false, false};
bool lastSwitchRead[4] = {HIGH, HIGH, HIGH, HIGH};
unsigned long lastDebounceTime[4] = {0, 0, 0, 0};
const unsigned long DEBOUNCE_MS = 60;

WebServer server(80);
Preferences prefs;

void applyRelay(int idx, bool on, bool saveState = true) {
  relayState[idx] = on;
  digitalWrite(RELAY_PINS[idx], on ? LOW : HIGH); // Active-LOW relay module
  if (saveState) {
    String key = "ch" + String(idx);
    prefs.putBool(key.c_str(), on);
  }
}

String buildHtml() {
  String html = "<!DOCTYPE html><html><head><meta name='viewport' content='width=device-width,initial-scale=1'>";
  html += "<title>Avesh Tech Smart Relay</title><style>body{font-family:sans-serif;background:#0b0f1a;color:#f9f7f3;text-align:center;padding:24px;}";
  html += ".btn{display:block;width:240px;margin:12px auto;padding:16px;border-radius:10px;text-decoration:none;font-weight:bold;color:#fff;}";
  html += ".on{background:#f97316;}.off{background:#1e293b;border:1px solid #334155;}</style></head><body>";
  html += "<h2>Avesh Tech — 4-Ch ESP32 Relay</h2>";
  for (int i = 0; i < 4; i++) {
    html += "<a class='btn " + String(relayState[i] ? "on" : "off") + "' href='/toggle?ch=" + String(i + 1) + "'>";
    html += "Channel " + String(i + 1) + ": " + String(relayState[i] ? "ON" : "OFF") + "</a>";
  }
  html += "<p style='opacity:.7;font-size:12px;'>aveshtech.in</p></body></html>";
  return html;
}

void handleRoot() {
  server.send(200, "text/html", buildHtml());
}

void handleToggle() {
  if (server.hasArg("ch")) {
    int ch = server.arg("ch").toInt() - 1;
    if (ch >= 0 && ch < 4) {
      applyRelay(ch, !relayState[ch]);
    }
  }
  server.sendHeader("Location", "/");
  server.send(303);
}

void setup() {
  Serial.begin(115200);
  prefs.begin("relay_cfg", false);

  for (int i = 0; i < 4; i++) {
    pinMode(RELAY_PINS[i], OUTPUT);
    bool saved = prefs.getBool(("ch" + String(i)).c_str(), false);
    applyRelay(i, saved, false);

    if (SWITCH_PINS[i] == 35) {
      pinMode(SWITCH_PINS[i], INPUT);
    } else {
      pinMode(SWITCH_PINS[i], INPUT_PULLUP);
    }
    lastSwitchRead[i] = digitalRead(SWITCH_PINS[i]);
  }

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Connecting to Wi-Fi");
  unsigned long startAttempt = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - startAttempt < 15000) {
    delay(400);
    Serial.print(".");
  }
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nConnected! Web UI: http://" + WiFi.localIP().toString());
  } else {
    Serial.println("\nWi-Fi offline — running in manual switch fallback mode.");
  }

  server.on("/", handleRoot);
  server.on("/toggle", handleToggle);
  server.begin();
}

void loop() {
  server.handleClient();

  for (int i = 0; i < 4; i++) {
    bool reading = digitalRead(SWITCH_PINS[i]);
    if (reading != lastSwitchRead[i] && (millis() - lastDebounceTime[i] > DEBOUNCE_MS)) {
      lastDebounceTime[i] = millis();
      if (reading == LOW) {
        applyRelay(i, !relayState[i]);
        Serial.printf("Manual override CH%d -> %s\n", i + 1, relayState[i] ? "ON" : "OFF");
      }
      lastSwitchRead[i] = reading;
    }
  }
}
