#include <MD_MAX72xx.h>
#include <WiFi.h>
#include <esp_sntp.h>
#include <time.h>

#include "WlanDaten.h"

// MAX7219 FC-16, vier 8×8-Module. GPIO-Nummern für den klassischen ESP32.
constexpr uint8_t DataPin = 23;
constexpr uint8_t ClockPin = 18;
constexpr uint8_t ChipSelectPin = 5;
constexpr uint8_t ModuleCount = 4;
constexpr uint8_t Brightness = 2;  // 0 bis 15
constexpr char TimeZone[] = "CET-1CEST,M3.5.0,M10.5.0/3";
constexpr uint32_t SyncIntervalMs = 60UL * 60 * 1000;
constexpr uint32_t WifiRetryMs = 30UL * 1000;

MD_MAX72XX matrix(MD_MAX72XX::FC16_HW, DataPin, ClockPin, ChipSelectPin, ModuleCount);

void showTime(const char (&text)[6]) {
  constexpr uint8_t CellWidths[] = {5, 5, 2, 5, 5};
  constexpr uint8_t TextWidth = 5 * 4 + 2 + 4;
  constexpr uint8_t MatrixWidth = ModuleCount * COL_SIZE;
  int16_t column = MatrixWidth - 1 - (MatrixWidth - TextWidth) / 2;

  matrix.control(MD_MAX72XX::UPDATE, MD_MAX72XX::OFF);
  matrix.clear();
  for (uint8_t i = 0; i < sizeof(CellWidths); ++i) {
    uint8_t glyph[8];
    const uint8_t width = matrix.getChar(text[i], sizeof(glyph), glyph);
    const int16_t start = column - (CellWidths[i] - width) / 2;
    for (uint8_t pixel = 0; pixel < width; ++pixel) {
      matrix.setColumn(start - pixel, glyph[pixel]);
    }
    column -= CellWidths[i] + 1;
  }
  matrix.control(MD_MAX72XX::UPDATE, MD_MAX72XX::ON);
}

void setup() {
  Serial.begin(115200);
  matrix.begin();
  matrix.control(MD_MAX72XX::INTENSITY, Brightness);
  showTime("--:--");

  setenv("TZ", TimeZone, 1);
  tzset();

  if (WifiSsid[0] == '\0') {
    Serial.println("Bitte WLAN-Daten in WlanDaten.h eintragen.");
    return;
  }

  WiFi.persistent(false);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WifiSsid, WifiPassword);
  Serial.println("Verbinde mit dem WLAN.");
}

void loop() {
  static bool wasConnected = false;
  static uint32_t lastWifiRetry = millis();

  const bool connected = WiFi.status() == WL_CONNECTED;
  if (connected && !wasConnected) {
    esp_sntp_set_sync_interval(SyncIntervalMs);
    configTzTime(TimeZone, "pool.ntp.org", "time.cloudflare.com");
    Serial.println("WLAN verbunden. NTP-Zeitabgleich gestartet.");
  }
  if (wasConnected || connected) {
    lastWifiRetry = millis();
  } else if (WifiSsid[0] != '\0' && millis() - lastWifiRetry >= WifiRetryMs) {
    lastWifiRetry = millis();
    WiFi.reconnect();
  }
  wasConnected = connected;

  static char lastShown[6] = "--:--";
  const time_t now = time(nullptr);
  struct tm local;
  char text[6];
  if (localtime_r(&now, &local) && local.tm_year >= 124 &&
      strftime(text, sizeof(text), "%H:%M", &local) && strcmp(text, lastShown) != 0) {
    showTime(text);
    Serial.println(text);
    strcpy(lastShown, text);
  }

  delay(100);
}
