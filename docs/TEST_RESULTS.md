# Test Results

Test results for the Smart Clothesline with Rain Protection (ESP32). Component tests and system tests are complete.

## 1. Component Tests

Each component was tested on its own with the sketches in `02_component_test/` (board: ESP32, port COM3).

| No | Component | Test sketch | Pin | Expected result | Actual result | Status |
|----|-----------|-------------|-----|-----------------|---------------|--------|
| 01 | ESP32 board | 01 | - | Uploads and prints to Serial Monitor | Upload OK, Serial output OK | Pass |
| 02 | Rain sensor | 02 | GPIO34 | Value drops when wet | Dry: 4095, drops when wet | Pass |
| 03 | Light sensor (LDR) | 03 | GPIO35 | Value rises when covered | Room: ~2000, covered: ~3800 | Pass |
| 04 | DHT22 | 04 | GPIO15 | Reads temperature and humidity | Readings valid | Pass |
| 05 | Servo SG90 | 05 | GPIO18 | Moves to 0° (out) and 90° (in) | Moves to both positions | Pass |
| 06 | LED and buzzer | 06 | GPIO4, GPIO5 | LED blinks, buzzer sounds | Both work | Pass |
| 07 | WiFi | 07 | - | Connects to WiFi and gets an IP | Connected | Pass |

## 2. System Tests

Thresholds used by the firmware: rain >= 40%, dark >= 70%, humidity >= 85% (extend again below 75%).

| ID | Scenario | Steps | Expected result | Actual result | Status |
|----|----------|-------|-----------------|---------------|--------|
| TC1 | Normal condition | Dry sensor, bright light | Line stays out (0°), LED off | Line stayed out, LED off | Pass |
| TC2 | Rain detected | Drip water on rain sensor | Line retracts (90°), LED on, buzzer beeps | Line retracted, LED on, buzzer beeped | Pass |
| TC3 | Rain stops | Dry the rain sensor | Line extends again | Line extended again after sensor dried | Pass |
| TC4 | Dark condition | Cover the LDR | Line retracts | Line retracted when LDR covered | Pass |
| TC5 | High humidity | Humidity >= 85% | Line retracts as rain prediction | Line retracted at high humidity | Pass |
| TC6 | Manual mode | Turn on mode switch (V4) in Blynk | Automatic control stops | Automatic control paused | Pass |
| TC7 | Manual retract | Press retract button (V5) in Blynk | Line retracts | Line retracted on button press | Pass |
| TC8 | Blynk monitoring | Open Blynk dashboard | V0-V3, V6, V7 show live data | Live data shown on dashboard | Pass |

## 3. Notes

- Rain sensor reading is inverted (4095 = dry), so the firmware converts it to a percentage before comparing with the threshold.
- Calibration constants (`RAIN_DRY`, `RAIN_WET`, `LIGHT_BRIGHT`, `LIGHT_DARK`) are in the main firmware sketch.
- Demonstration video: see the Video Demonstration section in the main README.
