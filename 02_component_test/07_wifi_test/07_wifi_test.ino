/*
  TEST 7 - WiFi

  Setup:
  - Copy "secrets.example.h" to "secrets.h" in this folder and fill in your
    WiFi name and password (secrets.h is gitignored, so it never goes to GitHub).
  - The ESP32 only supports 2.4 GHz WiFi, not 5 GHz. A phone hotspot works too
    (set it to 2.4 GHz if there is an option).
  - The name and password are case-sensitive and must match exactly.

  Expected Results:
  - "SUCCESS!" with the ESP32's IP address and signal strength.
  - On failure, a list of visible WiFi networks is printed.
*/

#include <WiFi.h>

#if __has_include("secrets.h")
  #include "secrets.h"
#else
  #error "secrets.h does not exist yet. Copy secrets.example.h to secrets.h and enter your WiFi details."
#endif

const char* ssid = WIFI_SSID;

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.mode(WIFI_STA);
#ifdef WIFI_USER   // Campus WiFi (WPA2-Enterprise, login with email)
  WiFi.begin(WIFI_SSID, WPA2_AUTH_PEAP, WIFI_USER, WIFI_USER, WIFI_PASS);
#else
  WiFi.begin(WIFI_SSID, WIFI_PASS);
#endif

  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 20000) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("SUCCESS! ESP32 IP: ");
    Serial.println(WiFi.localIP());
    Serial.print("Signal strength (RSSI): ");
    Serial.print(WiFi.RSSI());
    Serial.println(" dBm  (above -70 = good)");
  } else {
    Serial.println("FAILED. Check name/password, make sure WiFi is 2.4 GHz, move closer to the router.");
    Serial.println("Visible WiFi networks:");
    int n = WiFi.scanNetworks();
    for (int i = 0; i < n; i++) {
      Serial.print("  ");
      Serial.print(WiFi.SSID(i));
      Serial.print("  (");
      Serial.print(WiFi.RSSI(i));
      Serial.println(" dBm)");
    }
  }
}

void loop() {}
