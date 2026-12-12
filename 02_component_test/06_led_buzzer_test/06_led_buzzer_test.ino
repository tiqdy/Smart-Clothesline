/*
  TEST 6 - LED and Buzzer

  Wiring:
    LED:    LONG leg (+)  -> GPIO4
            SHORT leg (-) -> 220 ohm resistor -> GND
    Buzzer: + leg (longer / marked +) -> GPIO5
            - leg                     -> GND

  Expected Results:
  - Every 2 seconds the LED turns on and the buzzer gives a short "beep".
  - Both active buzzers (sticker on top) and passive buzzers work this way.
*/

const int LED_PIN = 4;
const int BUZZER_PIN = 5;

// Square-wave beep (~1 kHz), works for active and passive buzzers
void beep(int ms) {
  unsigned long end = millis() + ms;
  while (millis() < end) {
    digitalWrite(BUZZER_PIN, HIGH); delayMicroseconds(500);
    digitalWrite(BUZZER_PIN, LOW);  delayMicroseconds(500);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  Serial.println("LED + buzzer test.");
}

void loop() {
  Serial.println("ON + beep");
  digitalWrite(LED_PIN, HIGH);
  beep(300);
  delay(700);
  Serial.println("off");
  digitalWrite(LED_PIN, LOW);
  delay(1000);
}
