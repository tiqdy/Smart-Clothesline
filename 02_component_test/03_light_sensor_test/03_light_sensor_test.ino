/*
  TEST 3 - Light Sensor (3-Pin or 4-Pin LDR Module)

  Wiring:
    Module VCC -> 3V3 (DO NOT use 5V!)
    Module GND -> GND
    Module AO  -> GPIO35
    Module DO  -> Not used
    (If your module has only 3 pins: VCC, GND, and DO,
     it does not provide an analog output.)

  Instructions:
  1. Upload the code and open the Serial Monitor (115200 baud).
  2. Point the sensor toward a bright light source or window.
     Record the reading as BRIGHT_VALUE.
  3. Cover the LDR (the small round component with visible lines)
     using your finger or a bottle cap.
     Record the reading as DARK_VALUE.

  Expected Results:
  - For most modules: dark conditions produce HIGH readings,
    while bright conditions produce LOW readings.
  - If your module produces the opposite readings, that is also fine.
    Simply record both values.

  The main sketch will use these two values for automatic calibration.
*/

const int LDR_PIN = 35;

void setup() {
  Serial.begin(115200);
  analogSetAttenuation(ADC_11db);
  delay(500);
  Serial.println("Light sensor test. Cover and uncover the LDR.");
}

void loop() {
  long total = 0;
  for (int i = 0; i < 10; i++) {
    total += analogRead(LDR_PIN);
    delay(10);
  }
  int value = total / 10;

  Serial.print("Light sensor (0-4095): ");
  Serial.println(value);
  delay(500);
}
