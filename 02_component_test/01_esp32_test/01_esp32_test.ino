/*
  TEST 1 - Verify that the ESP32 is functioning.

  Requirements: ESP32 board and USB cable only.
  No additional components or connections are required.

  Expected Results:
  - The small blue LED on the board (GPIO2) blinks every second.
    (Some ESP32 boards do not have a built-in LED. This is normal.)
  - The Serial Monitor (115200 baud) displays the message
    "Hello! ESP32 is running..." followed by an increasing counter.
*/

const int LED_ONBOARD = 2; 
int counter = 0;

void setup() {
  Serial.begin(115200);
  pinMode(LED_ONBOARD, OUTPUT);
  delay(500);
  Serial.println();
  Serial.println("Hello! ESP32 is running :)");
}

void loop() {
  digitalWrite(LED_ONBOARD, HIGH);
  delay(500);
  digitalWrite(LED_ONBOARD, LOW);
  delay(500);
  counter++;
  Serial.print("Second #");
  Serial.println(counter);
}
