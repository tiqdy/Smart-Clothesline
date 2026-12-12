/*
  TEST 2 - Rain Sensor (Rain Detection Board + LM393 Module)

  Wiring:
    Module VCC -> 3V3
    Module GND -> GND
    Module AO  -> GPIO34
    Module DO  -> Not used

  Instructions:
  1. Upload the code and open the Serial Monitor (115200 baud).
  2. Leave the rain sensor board DRY for 10 seconds.
     Record the average reading as DRY_VALUE.
  3. Apply a few drops of water or touch the board with a wet finger.
     Record the reading as WET_VALUE.
  4. Wipe the board until it is completely dry.
     The reading should gradually increase again.

  Expected Results:
  - Dry condition: HIGH reading (close to 4095).
  - Wet condition: LOW reading.
*/

const int RAIN_PIN = 34;

void setup() {
  Serial.begin(115200);
  analogSetAttenuation(ADC_11db);   // read the full 0..3.3 V range
  delay(500);
  Serial.println("Rain sensor test. Dry = high, wet = low.");
}

void loop() {
  // average 10 readings so the number doesn't jump around
  long total = 0;
  for (int i = 0; i < 10; i++) {
    total += analogRead(RAIN_PIN);
    delay(10);
  }
  int value = total / 10;

  Serial.print("Rain sensor (0-4095): ");
  Serial.println(value);
  delay(500);
}
