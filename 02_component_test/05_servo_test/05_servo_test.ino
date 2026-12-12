/*
  TEST 5 - Servo (Clothesline Mover)
  Library: "ESP32Servo" (by Kevin Harrington)

  Wiring (SG90/MG90S, 3 colored wires):
    Brown/Black   = GND    -> GND of the 5V supply AND GND of the ESP32 (must be shared!)
    Red           = +5V    -> + of the 5V supply / VIN (NOT the ESP32 3V3 pin)
    Orange/Yellow = Signal -> GPIO18

  Expected Results:
  - The servo moves slowly to 0 degrees (clothesline OUT), waits 2 seconds,
    then moves to 90 degrees (clothesline IN), back and forth.
  - Detach the servo from the clothesline mechanism for the first test,
    so nothing breaks if the direction is reversed.
*/

#include <ESP32Servo.h>

const int SERVO_PIN = 18;
const int POS_OUT = 0;
const int POS_IN  = 90;

Servo servo;
int position = POS_OUT;

// Move one degree at a time so the motion is smooth
void moveSlowly(int target) {
  int step = (target > position) ? 1 : -1;
  while (position != target) {
    position += step;
    servo.write(position);
    delay(10);
  }
}

void setup() {
  Serial.begin(115200);
  servo.setPeriodHertz(50);
  servo.attach(SERVO_PIN, 500, 2400);
  servo.write(POS_OUT);
  delay(1000);
  Serial.println("Servo test started.");
}

void loop() {
  Serial.println("-> 90 degrees (clothesline IN)");
  moveSlowly(POS_IN);
  delay(2000);
  Serial.println("-> 0 degrees (clothesline OUT)");
  moveSlowly(POS_OUT);
  delay(2000);
}
