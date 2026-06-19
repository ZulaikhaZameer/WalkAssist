# WalkAssist 🦯

**A hands-free, real-time obstacle detection system for visually impaired users.**

WalkAssist combines a chest-worn Arduino sensor unit with an Android companion app to deliver directional voice alerts about nearby obstacles — fully offline, no camera, no internet, no screen interaction required.

---

## 🏗️ System Architecture

```
HC-SR04 × 3  →  Arduino Nano  →  HC-05 Bluetooth  →  Android App
                (Median Filter)                     (Moving Average
                                                   + Fuzzy Engine
                                                   + TTS Alerts)
```


---

## ⚙️ Hardware Components

| Component | Purpose |
|-----------|---------|
| Arduino Nano (ATmega328P) | Microcontroller — sensor control and filtering |
| HC-SR04 × 3 | Ultrasonic distance sensors — left, right, ground |
| HC-05 | Bluetooth Classic module — wireless data transmission |
| USB Powerbank | Portable power source |
| Chest enclosure + lanyard | Wearable form factor |

### Sensor Arrangement

| Sensor | Angle | Detects |
|--------|-------|---------|
| Left | 30° left | Left-side walls and obstacles |
| Right | 30° right | Right-side walls and obstacles |
| Ground | 45° downward | Steps, drops, floor hazards |

---

## 📱 Android Application

| Property | Value |
|----------|-------|
| Language | Java |
| Minimum API | 21 (Android 5.0) |
| Tested On | Android 14 |
| Architecture | Foreground Service + BroadcastReceiver |

### Key Features
- ✅ Real-time directional TTS voice alerts
- ✅ Haptic vibration feedback (HIGH and CRITICAL danger)
- ✅ Two-tier signal filtering pipeline
- ✅ Mamdani Fuzzy Inference System
- ✅ Pause/Resume detection with full-screen overlay
- ✅ Persistent foreground notification with controls
- ✅ Auto Bluetooth reconnection (5 attempts)
- ✅ Accessibility Voice Guidance and Speak Button Labels
- ✅ Fully offline — no internet, no cloud, no camera

---

## 🧠 Fuzzy Inference System

WalkAssist uses a **Mamdani Fuzzy Inference System** implemented from scratch in pure Java with no external libraries.

### Specifications

| Property | Value |
|----------|-------|
| Type | Mamdani FIS |
| Inputs | 3 (Left, Right, Ground distance) |
| Input membership functions | 5 trapezoidal sets per input |
| Rules | 26 |
| Output | Danger score 0–100 |
| Output membership functions | 4 (LOW, MODERATE, HIGH, CRITICAL) |
| Defuzzification | Centroid method (100-point sampling) |
| Execution time | ~0.1–0.3ms per frame |

### Input Membership Functions

```
Very Close  [0,   0,  30,  55]
Close       [30, 55,  80, 110]
Moderate    [80, 110, 160, 200]
Far         [160, 200, 280, 320]
Very Far    [280, 320, 400, 400]
```

### Output Membership Functions

```
LOW       [0,   0,  20,  35]
MODERATE  [25, 40,  55,  65]
HIGH      [55, 68,  78,  85]
CRITICAL  [78, 88, 100, 100]
```

### Ground Sensor Weighting
Ground sensor distance is divided by **1.4** before inference, making floor obstacles trigger higher danger levels — reflecting the biomechanical reality that floor hazards cause tripping falls.

---

## 📡 Signal Filtering Pipeline

### Tier 1 — Arduino Median Filter
- 5 pings per sensor per cycle
- Readings sorted, middle value returned
- Eliminates spike outliers at hardware level
- A single outlier in 5 readings cannot affect the median

### Tier 2 — Android Moving Average Filter
- Sliding window of last 4 readings per sensor
- Invalid readings (-1) excluded from window
- Smooths Bluetooth transmission jitter
- Zone classification performed on filtered values only

**Combined noise reduction: ~85%**

---

## 📊 Performance

| Metric | Value |
|--------|-------|
| Arduino sensor cycle | ~150ms (all 3 sensors) |
| Bluetooth latency | ~20–50ms |
| Fuzzy engine execution | ~0.1–0.3ms |
| End-to-end latency | ~300–450ms |
| Minimum accuracy | 94% (50–200cm range) |
| Reliable range | 30cm – 250cm |

---

## 🚨 Alert System

| Danger Level | Score | Voice Alert | Vibration |
|---|---|---|---|
| LOW | 0–35 | None | None |
| MODERATE | 35–65 | Yes | None |
| HIGH | 65–85 | Yes | 150ms |
| CRITICAL | 85–100 | Yes | 300ms |

---

## 🔧 Arduino Firmware

### Zone Thresholds

| Zone | Distance |
|------|----------|
| CRITICAL | < 50cm |
| NEAR | 50–120cm |
| FAR | 120–250cm |
| CLEAR | > 250cm |

### Data Format Transmitted
```
L:134,NEAR|R:127,NEAR|D:88,NEAR
```

---

## 📂 Project Structure

```
WalkAssist/
├── android-app/          # Android Studio project
│   └── app/src/main/
│       ├── java/com/example/walkassisttt/
│       │   ├── DetectionActivity.java
│       │   ├── DetectionService.java
│       │   ├── FuzzyEngine.java
│       │   ├── SensorReading.java
│       │   ├── AppState.java
│       │   └── ...
│       └── res/
│           ├── layout/
│           ├── drawable/
│           └── values/
├── arduino/
│   └── walkassist.ino    # Arduino firmware
├── .gitignore
├── LICENSE
└── README.md
```

---

## 🚀 Getting Started

### Hardware Setup
1. Wire HC-SR04 sensors to Arduino Nano:
   - Left sensor: Trig D2, Echo D3
   - Right sensor: Trig D4, Echo D5
   - Ground sensor: Trig D6, Echo D7
2. Wire HC-05 to Arduino: TX→D10, RX→D11 (SoftwareSerial)
3. Upload `arduino/walkassist.ino` using **ATmega328P Old Bootloader** setting

### Android App Setup
1. Open `android-app/` in Android Studio
2. Build → Build APK or Run on device
3. Enable Bluetooth on phone
4. Pair with HC-05 (default PIN: 1234)
5. Open WalkAssist → Start Detection → select HC-05

---

## 📋 Manifest Permissions

| Permission | Purpose |
|------------|---------|
| BLUETOOTH / BLUETOOTH_ADMIN | Legacy Bluetooth (pre-API 31) |
| BLUETOOTH_CONNECT / SCAN | Bluetooth on API 31+ |
| FOREGROUND_SERVICE | Run detection in background |
| POST_NOTIFICATIONS | Persistent detection notification |
| VIBRATE | Haptic feedback |

---

## 🛠️ Built With

- **Arduino** — embedded firmware, sensor control
- **Java** — Android application
- **Android SDK** — mobile platform
- **Mamdani FIS** — danger reasoning (custom implementation)
- **HC-SR04** — ultrasonic distance sensing
- **HC-05** — Bluetooth Classic communication

---

## 🔮 Future Work

- [ ] Replace HC-05 with ESP32 for BLE and lower power consumption
- [ ] Genetic Fuzzy System — GA-based auto-tuning of membership parameters
- [ ] Session analytics dashboard — obstacle frequency and pattern logging
- [ ] Accelerometer fusion — suppress alerts when user is stationary
- [ ] Formal user study with visually impaired participants
- [ ] Integrated LiPo battery with charging circuit

---

## 👩‍💻 Author

**Zulaikha Zameer**
BS Computer Science — Dawood University of Engineering and Technology
[LinkedIn](https://www.linkedin.com/in/zulaikha-zameer03) · [Email](mailto:zulaikhazameer@gmail.com)

---

## 📄 License

This project is licensed under the MIT License — see the [LICENSE](LICENSE) file for details.

---

*Developed as Final Year Project — 2025–2026*
