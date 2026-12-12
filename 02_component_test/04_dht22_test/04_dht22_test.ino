/*
  TEST 4 - DHT22 (Temperature & Humidity)
  Library: "DHT sensor library for ESPx" (by beegee_tokyo)

  Wiring:
    3-pin module (on a small board):  + -> 3V3,  - -> GND,  out -> GPIO15
    Bare 4-pin sensor (white box, viewed from the grilled side, pin 1 on the left):
      Pin 1 VCC  -> 3V3
      Pin 2 DATA -> GPIO15  + 10k resistor from pin 2 to 3V3 (pull-up)
      Pin 3      -> Not used
      Pin 4 GND  -> GND

  Expected Results:
  - Room temperature (about 25-33 C) and humidity (40-90 %).
  - Breathe gently on the sensor: humidity should rise. That means it works.
*/

#include <DHTesp.h>

const int DHT_PIN = 15;
DHTesp dht;

void setup() {
  Serial.begin(115200);
  dht.setup(DHT_PIN, DHTesp::DHT22);
  delay(1000);
  Serial.println("DHT22 test. Try breathing gently on the sensor.");
}

void loop() {
  delay(2000);   // DHT22 can only be read every >= 2 seconds
  TempAndHumidity th = dht.getTempAndHumidity();

  if (dht.getStatus() != DHTesp::ERROR_NONE) {
    Serial.print("FAILED to read DHT22: ");
    Serial.println(dht.getStatusString());
    Serial.println("  -> check DATA wire to GPIO15, VCC to 3V3, GND, and the 10k pull-up (bare sensor only)");
    return;
  }

  Serial.print("Temperature: ");
  Serial.print(th.temperature, 1);
  Serial.print(" C   Humidity: ");
  Serial.print(th.humidity, 1);
  Serial.println(" %");
}
