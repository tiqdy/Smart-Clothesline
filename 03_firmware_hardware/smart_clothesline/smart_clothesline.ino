/*
  Smart Clothesline with Rain Protection (ESP32 + Blynk) - REAL HARDWARE
  (the simulation version is in 01_wokwi_simulation/)

  BEFORE UPLOADING:
    1. Copy "secrets.example.h" to "secrets.h" in this folder and fill in
       Blynk (TEMPLATE_ID, TEMPLATE_NAME, AUTH_TOKEN) + WiFi name & password.
       secrets.h is NOT pushed to GitHub (it is in .gitignore).
    2. Fill in the calibration values RAIN_DRY, RAIN_WET, LIGHT_BRIGHT, LIGHT_DARK
       from component tests 02 & 03.

  Sensors : Rain module AO on GPIO34, Light (LDR module AO on GPIO35),
            DHT22 temp/humidity (GPIO15)
  Actuator: Servo on GPIO18 (0 deg = line OUT in the sun, 90 deg = line IN the shelter)
  Alerts  : LED (GPIO4) + buzzer (GPIO5) while retracting
*/

// ---- Secrets (Blynk + WiFi) live in secrets.h, not here ----
#if __has_include("secrets.h")
  #include "secrets.h"
#else
  #error "secrets.h does not exist yet. Copy secrets.example.h to secrets.h and enter your WiFi & Blynk details."
#endif

#define BLYNK_PRINT Serial
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32_SSL.h>   // SSL (port 443): works on campus networks that block port 80/8080
#include <DHTesp.h>
#include <ESP32Servo.h>

// ---- Calibration: use the values you recorded in tests 02 & 03 ----
const int RAIN_DRY     = 4095;  // rain sensor when DRY
const int RAIN_WET     = 1500;  // rain sensor when WET (water drops)
const int LIGHT_BRIGHT = 300;   // light sensor when BRIGHT
const int LIGHT_DARK   = 3800;  // light sensor when DARK (covered by finger)

// ---- Pins (ADC1 only, because ADC2 cannot be used while WiFi is on) ----
const int RAIN_PIN   = 34;
const int LDR_PIN    = 35;
const int DHT_PIN    = 15;
const int SERVO_PIN  = 18;
const int LED_PIN    = 4;
const int BUZZER_PIN = 5;

// ---- Thresholds (tune these with the Serial Monitor) ----
const int   RAIN_THRESHOLD  = 40;   // % : at/above this = raining
const int   DARK_THRESHOLD  = 70;   // % : darkness at/above this = night/cloudy
const float HUMID_HIGH      = 85.0; // % RH : rain is likely -> retract
const float HUMID_LOW       = 75.0; // % RH : must drop below this before extending again (hysteresis)

// ---- Servo positions ----
const int POS_OUT = 0;    // clothes out in the sun
const int POS_IN  = 90;   // clothes in the shelter

// ---- Blynk virtual pins ----
// V0 rain %, V1 darkness %, V2 temp C, V3 humidity %,
// V4 mode (0 = Auto, 1 = Manual), V5 manual command (0 = Extend, 1 = Retract),
// V6 status text, V7 line position (0 = Out, 1 = In)

DHTesp dht;
Servo lineServo;
BlynkTimer timer;

bool manualMode    = false;
bool manualRetract = false;
bool retracted     = false;
bool humidLatch    = false;   // remembers "humidity is high" until it falls below HUMID_LOW
int  currentPos    = POS_OUT;

// Move servo slowly so it looks like a real motor pulling the line
void moveLineTo(int target) {
  int step = (target > currentPos) ? 1 : -1;
  while (currentPos != target) {
    currentPos += step;
    lineServo.write(currentPos);
    delay(10);
  }
}

// Square-wave beep (~1 kHz). Done by hand instead of tone() so it never
// fights the servo for the ESP32's PWM channels.
void beep(int ms) {
  unsigned long end = millis() + ms;
  while (millis() < end) {
    digitalWrite(BUZZER_PIN, HIGH); delayMicroseconds(500);
    digitalWrite(BUZZER_PIN, LOW);  delayMicroseconds(500);
  }
}

void setRetracted(bool in, const char* reason) {
  if (in == retracted) return;          // nothing to do
  retracted = in;

  if (in) {
    digitalWrite(LED_PIN, HIGH);
    beep(300);                          // short warning beep
    moveLineTo(POS_IN);
  } else {
    digitalWrite(LED_PIN, LOW);
    moveLineTo(POS_OUT);
  }

  Serial.printf(">> Clothesline %s (%s)\n", in ? "RETRACTED" : "EXTENDED", reason);
  Blynk.virtualWrite(V7, in ? 1 : 0);
}

// Average 10 readings so the numbers don't jump around
int readAvg(int pin) {
  long total = 0;
  for (int i = 0; i < 10; i++) { total += analogRead(pin); delay(2); }
  return total / 10;
}

void readAndControl() {
  // Rain: DRY -> 0 %, WET -> 100 % (works whichever way your module goes)
  int rainPct = constrain(map(readAvg(RAIN_PIN), RAIN_DRY, RAIN_WET, 0, 100), 0, 100);

  // Light: BRIGHT -> 0 % dark, DARK -> 100 % dark
  int darkPct = constrain(map(readAvg(LDR_PIN), LIGHT_BRIGHT, LIGHT_DARK, 0, 100), 0, 100);

  TempAndHumidity th = dht.getTempAndHumidity();
  bool dhtOk = (dht.getStatus() == DHTesp::ERROR_NONE);

  if (dhtOk) {
    if (th.humidity >= HUMID_HIGH) humidLatch = true;
    else if (th.humidity < HUMID_LOW) humidLatch = false;
  }

  bool raining = rainPct >= RAIN_THRESHOLD;
  bool dark    = darkPct >= DARK_THRESHOLD;

  // Decide
  const char* reason;
  bool wantIn;
  if (manualMode) {
    wantIn = manualRetract;
    reason = "manual";
  } else if (raining) {
    wantIn = true;  reason = "raining";
  } else if (humidLatch) {
    wantIn = true;  reason = "high humidity, rain likely";
  } else if (dark) {
    wantIn = true;  reason = "dark";
  } else {
    wantIn = false; reason = "clear and sunny";
  }
  setRetracted(wantIn, reason);

  // Report
  Serial.printf("Rain:%3d%%  Dark:%3d%%  Temp:%5.1fC  Hum:%5.1f%%  Mode:%s  Line:%s\n",
                rainPct, darkPct, th.temperature, th.humidity,
                manualMode ? "MANUAL" : "AUTO", retracted ? "IN" : "OUT");

  if (Blynk.connected()) {
    Blynk.virtualWrite(V0, rainPct);
    Blynk.virtualWrite(V1, darkPct);
    if (dhtOk) {
      Blynk.virtualWrite(V2, th.temperature);
      Blynk.virtualWrite(V3, th.humidity);
    }
    String status = String(retracted ? "IN - " : "OUT - ") + reason;
    Blynk.virtualWrite(V6, status);
  }
}

// ---- Blynk app -> ESP32 ----
BLYNK_WRITE(V4) {                 // Auto / Manual switch
  manualMode = param.asInt() == 1;
  manualRetract = retracted;      // start manual mode from the current position
  Blynk.virtualWrite(V5, manualRetract ? 1 : 0);
  readAndControl();
}

BLYNK_WRITE(V5) {                 // Extend / Retract button (works in Manual mode)
  manualRetract = param.asInt() == 1;
  if (manualMode) readAndControl();
}

BLYNK_CONNECTED() {
  Blynk.syncVirtual(V4, V5);      // restore app switch states after reconnect
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  analogSetAttenuation(ADC_11db);   // full 0..3.3 V range

  dht.setup(DHT_PIN, DHTesp::DHT22);

  lineServo.setPeriodHertz(50);
  lineServo.attach(SERVO_PIN, 500, 2400);
  lineServo.write(POS_OUT);

  // Connect without blocking forever, so the sensors still work offline
  // WiFi 2.4 GHz only. If WIFI_USER is set in secrets.h -> WPA2-Enterprise mode (campus WiFi)
#ifdef WIFI_USER
  WiFi.begin(WIFI_SSID, WPA2_AUTH_PEAP, WIFI_USER, WIFI_USER, WIFI_PASS);
#else
  WiFi.begin(WIFI_SSID, WIFI_PASS);
#endif
  Serial.print("Connecting to WiFi");
  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < 10000) {
    delay(250);
    Serial.print(".");
  }
  Serial.println(WiFi.status() == WL_CONNECTED ? " connected" : " failed (running offline)");

  Blynk.config(BLYNK_AUTH_TOKEN);
  if (WiFi.status() == WL_CONNECTED) Blynk.connect(5000);

  timer.setInterval(2000L, readAndControl);   // DHT22 needs >= 2 s between reads
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) Blynk.run();
  timer.run();
}
