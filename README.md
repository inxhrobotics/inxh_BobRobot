# 🤖 INXH Robotics Otto / Bob Biped Robot Kit (v2.0)

![Version](https://img.shields.io/badge/Version-2.0.0-blue.svg)
![Pinout](https://img.shields.io/badge/Architecture-OttoBlockly%20Native-00979D)

![Arduino Compatible](https://img.shields.io/badge/Arduino-UNO%2FNano-00979D?logo=arduino&logoColor=white)
![INXH Blockly](https://img.shields.io/badge/Blockly-INXH%20Blockly%20App-00979D?logo=visualstudiocode&logoColor=white)
![Python AI](https://img.shields.io/badge/Python-OpenCV%20%2B%20MediaPipe-3776AB?logo=python&logoColor=white)
![Robotics](https://img.shields.io/badge/Robotics-4DOF%20Biped-ff69b4)
![License](https://img.shields.io/badge/License-MIT-green.svg)

The **INXH Robotics Bob Educational Kit** is an all-in-one bipedal robotics & AI platform designed for STEM education, school robotics labs, client demonstrations, and **3-Tier K-12 to University Learning (Blockly -> Arduino C++ -> Python AI)**.

---

## 🌟 Key Features

- **INXH Blockly Desktop App (`inxh_blockly_app/`)**: Dedicated visual block-based software for Kindergarten & Primary school students with INXH Robotics branding and C++ code generator.
- **Arduino C++ Library (`BobRobot`)**: Soft-SPI MAX7219 driver, HC-SR04 sonar logic, tone player, and biped inverse kinematics built directly into a single lightweight library.
- **Python Hardware AI Package (`inxhbob`)**: High-level Python driver and Computer Vision AI modules (OpenCV + MediaPipe Hands/Face/Emotion detection) for laptop-connected interactive AI experiments (`pip install inxhbob`).
- **Sensor Fusion & Telemetry**: Integrates real-time hardware telemetry (HC-SR04 Sonar distance, TTP223 Touch switch, SW-520D Tilt switch) directly into Python Computer Vision HUD dashboards!
- **Hip Servo Hardware Protection**: Hip servos (`YL`, `YR`) are strictly limited to **`60° to 120°`** (`90° ± 30°`), preventing ankle wires from stretching or getting struck.

---

## 🚀 The 3-Tier K-12 to University STEM Learning Pipeline

```text
+-----------------------------------------------------------------------------------+
|                        INXH BOB 3-TIER STEM CURRICULUM                            |
+--------------------------+--------------------------+-----------------------------+
| TIER 1: BLOCKLY (KG-6)   | TIER 2: ARDUINO C++ (7-12)| TIER 3: PYTHON AI (COLLEGE) |
| Visual Drag-and-Drop     | Text-Based Programming   | Computer Vision & Sensor    |
| INXH Blockly Desktop App | Arduino IDE 1.8/2.0      | Thonny / VS Code / PyCharm  |
+--------------------------+--------------------------+-----------------------------+
```

---

## 🧱 1. Tier 1: INXH Blockly App (Primary School Visual Coding)

Run **`Launch_INXH_Blockly.bat`** or launch `inxh_blockly_app` to open the dedicated **INXH Blockly** desktop app!

### Visual Block Palette:
- **🤖 INXH Bob Legs**: `Home Legs`, `Walk Forward/Backward`, `Turn Left/Right`, `Perform Dance`
- **👄 Matrix Expressions**: `Show Expression [Happy/Heart/Wink/Surprise/Sad/Angry/Sleep/Neutral]`, `Show Number`
- **🎼 Buzzer Tunes**: `Play Sound [Connection/Happy/Sad/Surprise/Alarm]`, `Play Tone`
- **👓 Sensors**: `Is Head Touch Switch Pressed?`, `Is Robot Tilted or Fallen?`, `Read Sonar Distance (cm)`

---

## 🔌 Circuit Pinout Table (Version 2.0 - OttoBlockly Architecture)

| Module / Component | Pin Name | Arduino Nano Pin | Notes |
| :--- | :--- | :---: | :--- |
| **Left Leg / Hip Servo (YL)** | Signal PWM | **D2** | Angle strictly constrained: `60° to 120°` |
| **Right Leg / Hip Servo (YR)**| Signal PWM | **D3** | Angle strictly constrained: `60° to 120°` |
| **Left Foot / Ankle Servo (RL)**| Signal PWM | **D4** | Active balance tilt (`65°` to `115°`) |
| **Right Foot / Ankle Servo (RR)**| Signal PWM| **D5** | Active balance tilt (`65°` to `115°`) |
| **Piezo Buzzer** | Positive (+) | **D13** | PWM Tone & Melody generator (OttoBlockly default) |
| **HC-SR04 Ultrasonic**| Trig | **D8** | Clean 10µs digital trigger burst |
| **HC-SR04 Ultrasonic**| Echo | **D9** | High-speed non-blocking `pulseIn()` timing |
| **SW-520D Tilt Sensor**| Signal | **D10** | Digital Input with `INPUT_PULLUP` fall detection |
| **TTP223 Touch Switch**| I/O Signal | **A0** | Digital Pin 14 (`D14`) capacitive touch input |
| **MAX7219 LED Matrix** | CLK (Clock) | **A1** | Soft-SPI Clock (OttoBlockly default) |
| **MAX7219 LED Matrix** | CS (Load) | **A2** | Soft-SPI Chip Select Latch |
| **MAX7219 LED Matrix** | DIN (Data In) | **A3** | Soft-SPI Data (isolated from bootloader) |

### 🌟 Expansion Pins Left Free for Upgrades:
- **A4 (SDA) & A5 (SCL)**: 100% Free for I2C devices (MPU6050 Gyro/Accelerometer, SSD1306 OLED, Color Sensor, RTC)!
- **D6 & D7**: 100% Free for NeoPixel RGB LEDs, IR Receiver, or Bluetooth serial!
- **D11 & D12**: 100% Free for SPI sensors or SD card logging!
- **A6 & A7**: Free dedicated analog inputs for battery voltage divider or light sensors!
| **HC-SR04 Ultrasonic**| Trig | **D10** | 10us Trigger Pulse |
| **MAX7219 LED Matrix**| DIN (Data) | **D11** | Soft-SPI Data |
| **MAX7219 LED Matrix**| CS (Select)| **D12** | Soft-SPI Chip Select |
| **MAX7219 LED Matrix**| CLK (Clock)| **D13** | Soft-SPI Clock |

---

## 📜 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

Developed with ❤️ by **INXH Robotics**.
