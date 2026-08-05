# 🤖 INXH Robotics Otto / Bob Biped Robot Educational Kit

![Arduino Compatible](https://img.shields.io/badge/Arduino-UNO%2FNano-00979D?logo=arduino&logoColor=white)
![Robotics](https://img.shields.io/badge/Robotics-4DOF%20Biped-ff69b4)
![License](https://img.shields.io/badge/License-MIT-green.svg)
![Version](https://img.shields.io/badge/Version-1.0.0-blue)

The **INXH Robotics Bob Educational Kit** is an all-in-one bipedal robotics platform designed for STEM education, school robotics labs, and client demonstrations. It features a 4-DOF bipedal leg mechanism, MAX7219 8x8 LED matrix display, piezo buzzer, TTP223 touch switch, SW-520D tilt sensor, and HC-SR04 ultrasonic sonar eyes.

---

## 🌟 Key Features

- **No External Library Dependencies**: Soft-SPI MAX7219 driver, HC-SR04 sonar logic, tone player, and biped inverse kinematics built directly into a single lightweight C++ library (`BobRobot`).
- **Hip Servo Hardware Protection**: Hip servos (`YL`, `YR`) are strictly limited to **`60° to 120°`** (`90° ± 30°`), preventing ankle wires from stretching or getting struck.
- **Power Brownout Prevention**: Low-power display mode (`0x00`) and immediate microsecond 1 blanking eliminate the 64-LED power-on flash and prevent USB power resets.
- **Orientation Locked Matrix**: Mode 2 (180° Rotation) is pre-locked so expressions, shapes, and numbers render **100% upright** out of the box.
- **Grand Client Demo Master**: Step-by-step touch switch navigation (`TTP223`) that displays large digits (`1` to `8`) for 2 seconds before running each experiment demonstration.

---

## 🔌 Circuit Pinout Table

| Module / Component | Pin Name | Arduino Pin | Notes |
| :--- | :--- | :--- | :--- |
| **Left Hip Servo (YL)** | Signal PWM | **D2** | Angle strictly constrained: `60° to 120°` |
| **Right Hip Servo (YR)**| Signal PWM | **D3** | Angle strictly constrained: `60° to 120°` |
| **Left Ankle Servo (RL)**| Signal PWM | **D4** | Active balance tilt (`65°` to `115°`) |
| **Right Ankle Servo (RR)**| Signal PWM| **D5** | Active balance tilt (`65°` to `115°`) |
| **Piezo Buzzer** | Positive (+) | **D6** | PWM Tone & Melody generator |
| **TTP223 Touch Switch**| I/O Signal | **D7** | High-Priority Interrupt / Debounced Input |
| **SW-520D Tilt Sensor**| Signal | **D8** | Digital Input with `INPUT_PULLUP` |
| **HC-SR04 Ultrasonic**| Echo | **D9** | PulseIn Timing |
| **HC-SR04 Ultrasonic**| Trig | **D10** | 10us Trigger Pulse |
| **MAX7219 LED Matrix**| DIN (Data) | **D11** | Soft-SPI Data |
| **MAX7219 LED Matrix**| CS (Select)| **D12** | Soft-SPI Chip Select |
| **MAX7219 LED Matrix**| CLK (Clock)| **D13** | Soft-SPI Clock |

---

## 🚀 Quickstart Guide

### 1. Installation via Arduino IDE
1. Download this repository as a `.ZIP` file (`Code` -> `Download ZIP`).
2. Open Arduino IDE.
3. Go to **Sketch** -> **Include Library** -> **Add .ZIP Library...**
4. Select the downloaded `BobRobot.zip` file.

### 2. Basic Code Example
```cpp
#include <BobRobot.h>

BobRobot bob;

void setup() {
  bob.init(); // Auto-initializes servos, MAX7219 matrix & sensors
  bob.showExpression(EXP_HAPPY);
  bob.playSound(S_HAPPY);
}

void loop() {
  bob.walkForward(3);
  delay(1000);
  bob.dance();
  delay(3000);
}
```

---

## 📚 Included Examples & Projects

### 01. Diagnostic & Setup Sketches
- `Pin2_Servo_Test`: Center homing & 0°–180° sweep test.
- `Left_Ankle_Servo_Test`: Pin 4 ankle diagnostic.
- `All_Servos_Walk_Test`: Safe forward walking gait test.
- `LED_Matrix_Full_Test`: Expressions, icons & text animation.
- `Sensors_Diagnostic_Test`: Real-time Serial telemetry for Touch, Tilt, and Ultrasonic distance.

### 02. Master Client Demo
- `Grand_Client_Demo_Master`: Single touch-triggered master sketch stepping through Experiments 1–8 with 2-second digit displays.

### 03. Advanced AI & Projects
- `Advanced_PUPPY_BOB_AI`: 6-State FSM Companion (Sleep, Petting, Hand Following, Evade, Fallen Alarm).
- `Advanced_Theremin_Instrument`: Ultrasonic Musical Instrument with dynamic LED equalizer bars.

---

## 📄 Documentation

Full curriculum documentation, lesson plans, and client manuals can be found in the [docs/](file:///C:/Users/AnjuAneesh/.gemini/antigravity/brain/7b715c27-e814-4bcc-9fb5-5cd585b81bac/client_demo_and_advanced_programs_guide.md) folder.

---

## 📜 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

Developed with ❤️ by **INXH Robotics**.
