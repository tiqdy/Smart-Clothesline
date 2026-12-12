# Smart Clothesline with Rain Protection

<p align="center">
  <img src="Smart%20Clothesline%20-%20Product.png" alt="Smart Clothesline with Rain Protection product" width="600">
</p>

An **ESP32**-based smart clothesline that automatically pulls the clothes into a shelter when it detects **rain**, **darkness**, or **high humidity** (a sign that rain is coming). It can be monitored and controlled from the **Blynk** app.
Embedded Systems course project supporting **SDG 12 (Responsible Consumption and Production)**.

## Features
- Rain detection (rain sensor), darkness detection (LDR light sensor), and rain prediction from humidity (DHT22).
- A servo moves the clothesline **in (90°)** / **out (0°)**, with an LED + buzzer as a warning.
- **Auto** and **Manual** modes from the Blynk app (phone & web).
- Real-time monitoring: rain %, darkness %, temperature, humidity, and clothesline status.
- Keeps working offline if WiFi drops.

## Video Demonstration

[Watch the demonstration video](Smart%20Clothesline%20-%20Demonstration%20Video.mp4) (`Smart Clothesline - Demonstration Video.mp4`, about 48 MB). On GitHub, click the file and then **View raw** to play or download it.

## Folder structure

```
.
├── README.md                 ← you are here
├── LICENSE                   ← MIT license
├── .gitignore                ← keeps secrets.h off GitHub
├── Smart Clothesline - Demonstration Video.mp4
├── Smart Clothesline - Product.png
├── 01_wokwi_simulation/      ← STAGE 1: simulation on wokwi.com
│   ├── sketch.ino
│   ├── diagram.json
│   ├── libraries.txt
│   ├── secrets.example.h
│   └── README.md
├── 02_component_test/        ← STAGE 2: test each component on real hardware (in order 01–07)
│   ├── 01_esp32_test/
│   ├── 02_rain_sensor_test/
│   ├── 03_light_sensor_test/
│   ├── 04_dht22_test/
│   ├── 05_servo_test/
│   ├── 06_led_buzzer_test/
│   └── 07_wifi_test/         (+ secrets.example.h)
└── 03_firmware_hardware/     ← STAGE 3: final program for the real device
    └── smart_clothesline/
        ├── smart_clothesline.ino
        └── secrets.example.h
```

## Components & pins

| Component | ESP32 pin | Notes |
|---|---|---|
| Rain sensor (AO) | GPIO34 | VCC to 3V3 |
| LDR light sensor (AO) | GPIO35 | VCC to 3V3 |
| DHT22 (data) | GPIO15 | VCC to 3V3 |
| SG90 servo (signal) | GPIO18 | VCC to VIN/5V |
| LED + 220 Ω resistor | GPIO4 | |
| Buzzer | GPIO5 | |

> Power the sensors from **3V3, never 5V**: ESP32 pins are 3.3 V only. All grounds must be shared.

## Blynk virtual pins

| Pin | Data | Pin | Data |
|---|---|---|---|
| V0 | Rain (%) | V4 | Mode (0 Auto, 1 Manual) |
| V1 | Darkness (%) | V5 | Manual control (0 out, 1 in) |
| V2 | Temperature (°C) | V6 | Status (text) |
| V3 | Humidity (%) | V7 | Clothesline position (0 out, 1 in) |

How to set up the Blynk template, datastreams and dashboard: see [`01_wokwi_simulation/README.md`](01_wokwi_simulation/README.md), section 3.

## Getting started

### Libraries (Arduino IDE → Library Manager)
`Blynk` · `DHT sensor library for ESPx` (DHTesp) · `ESP32Servo`, plus the **esp32 by Espressif** board package in Boards Manager.

### Required step: create `secrets.h`
WiFi passwords and the Blynk token are **not written in the code**. In every folder that has a `secrets.example.h`:
1. Copy `secrets.example.h` and rename the copy to **`secrets.h`** (same folder).
2. Fill it in with your real WiFi and Blynk details.

`secrets.h` is listed in `.gitignore`, so it is never pushed. If you forget to create it, Arduino IDE stops with the error *"secrets.h does not exist yet"*.

### 1) Simulation (no hardware needed)
Follow [`01_wokwi_simulation/README.md`](01_wokwi_simulation/README.md).

### 2) Test each component
Upload the sketches in `02_component_test/` in order (01 → 07). Each sketch explains its wiring and expected result in the comment at the top. Write down the dry/wet values from test 02 and the bright/dark values from test 03.

### 3) Final program
1. Create `03_firmware_hardware/smart_clothesline/secrets.h` (see above). Campus WiFi that logs in with an email? Also fill in `WIFI_USER`.
2. Fill in the calibration values `RAIN_DRY`, `RAIN_WET`, `LIGHT_BRIGHT`, `LIGHT_DARK` from tests 02 & 03.
3. Open `smart_clothesline.ino` → select board **ESP32 Dev Module** + port → Upload → Serial Monitor at 115200.

## Control logic
Priority order: **Manual** → **Rain** (≥ 40%) → **High humidity** (≥ 85%, goes back out only below 75%) → **Dark** (≥ 70%) → if everything is clear, the clothesline goes out. Thresholds can be tuned in the `Thresholds` section of the sketch.