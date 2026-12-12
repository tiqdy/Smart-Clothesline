# 01 · Wokwi Simulation (Smart Clothesline)

Simulation version available on [wokwi.com](https://wokwi.com). The rain sensor is replaced with a potentiometer, allowing the system to be tested without physical hardware.

| File | Description |
|---|---|
| `sketch.ino` | Main simulation program (WiFi: `Wokwi-GUEST`) |
| `diagram.json` | Component wiring and circuit configuration in Wokwi |
| `libraries.txt` | List of required libraries for Wokwi |
| `secrets.example.h` | Blynk token template. Create a `secrets.h` file in Wokwi using this content. |

---

## 1. Create the Wokwi Project

1. Open [wokwi.com](https://wokwi.com) and select **New Project → ESP32** (Arduino template).
2. Replace `sketch.ino` and `diagram.json` with the provided files.
3. Click **+ → New File**, name it `secrets.h`, and paste the contents of `secrets.example.h`. Fill in your Blynk credentials (see Step 3).
4. Keep the Wokwi project **private** if it contains your actual authentication token.
5. Click **+ → New File**, name it `libraries.txt`, and paste the provided library list.

Alternatively, use the Library Manager tab to install: Blynk, DHT sensor library for ESPx, and ESP32Servo.

**Note:** Wokwi Arduino projects use `sketch.ino`, not `main.c`. The `main.c` file is used for ESP-IDF projects, while Blynk and ESP32Servo are Arduino libraries.

## 2. Wiring (Preconfigured in `diagram.json`)

| Component | Pin | ESP32 |
|---|---|---|
| Potentiometer (rain sensor substitute) | SIG | GPIO34 |
| Photoresistor module | AO | GPIO35 |
| DHT22 | SDA | GPIO15 |
| Servo (clothesline mechanism) | PWM | GPIO18 (powered by 5V) |
| Red LED + 220 Ω resistor | A | GPIO4 |
| Buzzer | + | GPIO5 |

## 3. Blynk Configuration (blynk.cloud)

Create a template with the following settings:

- Template Name: **Smart Clothesline**
- Hardware: ESP32
- Connection Type: WiFi

| Virtual Pin | Name | Data Type | Min–Max | Widget |
|---|---|---|---|---|
| V0 | Rain Level | Integer | 0–100 (%) | Gauge |
| V1 | Darkness | Integer | 0–100 (%) | Gauge |
| V2 | Temperature | Double | 0–60 (°C) | Value/Label |
| V3 | Humidity | Double | 0–100 (%) | Gauge |
| V4 | Mode | Integer | 0–1 | Switch (0 = Auto, 1 = Manual) |
| V5 | Manual Control | Integer | 0–1 | Switch/Button (0 = Extend, 1 = Retract) |
| V6 | Status | String | – | Label |
| V7 | Line Position | Integer | 0–1 | LED (On = Retracted) |

Next, create a Device using the template. Copy the `TEMPLATE_ID`, `TEMPLATE_NAME`, and `AUTH_TOKEN` into `secrets.h`.

**Security:** Never store authentication tokens directly in `sketch.ino` or commit them to GitHub.

## 4. Testing in the Simulator

- **Rain Detection:** Turn the potentiometer beyond approximately 40%. The clothesline should retract.
- **Light Detection:** Click the photoresistor and decrease the light intensity (lux). When darkness exceeds 70%, the clothesline should retract.
- **Humidity Detection:** Click the DHT22 and set humidity to 85% or higher. The clothesline should retract. It will extend again only when humidity drops below 75%.
- **Manual Control:** In the Blynk app, switch Mode to Manual and operate the Manual Control switch.
- **Monitoring:** Observe sensor readings in the Serial Monitor. Adjust the threshold values at the beginning of the sketch if necessary.