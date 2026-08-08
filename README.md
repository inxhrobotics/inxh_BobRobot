# 🤖 INXH Robotics Otto / Bob Biped Robot Educational Kit

![Arduino Compatible](https://img.shields.io/badge/Arduino-UNO%2FNano-00979D?logo=arduino&logoColor=white)
![Python AI](https://img.shields.io/badge/Python-OpenCV%20%2B%20MediaPipe-3776AB?logo=python&logoColor=white)
![Robotics](https://img.shields.io/badge/Robotics-4DOF%20Biped-ff69b4)
![License](https://img.shields.io/badge/License-MIT-green.svg)

The **INXH Robotics Bob Educational Kit** is an all-in-one bipedal robotics & AI platform designed for STEM education, school robotics labs, client demonstrations, and **Python Computer Vision AI experiments**.

---

## 🌟 Key Features

- **Arduino C++ Library (`BobRobot`)**: Soft-SPI MAX7219 driver, HC-SR04 sonar logic, tone player, and biped inverse kinematics built directly into a single lightweight library.
- **Python Hardware AI Package (`inxhbob`)**: High-level Python driver and Computer Vision AI modules (OpenCV + MediaPipe Hands & Face detection) for laptop-connected interactive AI experiments.
- **Hip Servo Hardware Protection**: Hip servos (`YL`, `YR`) are strictly limited to **`60° to 120°`** (`90° ± 30°`), preventing ankle wires from stretching or getting struck.
- **Power Brownout Prevention**: Low-power display mode (`0x00`) and immediate microsecond 1 blanking eliminate the 64-LED power-on flash and prevent USB power resets.
- **Orientation Locked Matrix**: Mode 2 (180° Rotation) is pre-locked so expressions, shapes, and numbers render **100% upright** out of the box.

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

## 🐍 Python AI Computer Vision Setup

### 1. Install Python Dependencies
```bash
pip install opencv-python mediapipe pyserial
```

### 2. Upload Arduino Serial Bridge Firmware
Open Arduino IDE -> **File -> Examples -> BobRobot -> 04.Advanced_Projects -> Python_AI_Serial_Bridge** and upload to Bob!

### 3. Run Python Vision Experiments
```bash
cd python/examples

# Experiment 1: Real-time Finger Counting (Displayed live on Bob's LED Matrix)
python 01_ai_finger_counter.py

# Experiment 2: AI Face Detector & Greeting
python 02_ai_face_detector_greeting.py

# Experiment 3: Hand Gesture Controller (Thumbs Up, Peace Sign, Open Palm)
python 03_ai_hand_gesture_controller.py
```

---

## 📚 Included Examples & Projects

### 01. Basics
- `01_Servo_Homing_And_Test`: Leg homing & safe 60°–120° range test.
- `02_Bipedal_Walking_And_Dance`: Forward walk, backward walk, moonwalk, tiptoe & dance.
- `03_Piezo_Buzzer_Music_Box`: Frequency sound synthesis & emotional robot sounds.
- `04_LED_Matrix_Expressions`: Low-power MAX7219 facial expressions & icons.

### 02. Sensors & Interactivity
- `01_Capacitive_Touch_Pet_Robot`: Interactive TTP223 touch switch pet reaction.
- `02_Tilt_Sensor_Safety_Alarm`: SW-520D tilt sensor tumble alert siren.
- `03_Ultrasonic_Sonar_Radar`: HC-SR04 speed-of-sound distance telemetry.
- `04_Multi_Sensor_Fusion_Dashboard`: Real-time telemetry dashboard.

### 03. Master Demos
- `Grand_Client_Demo_Master`: Touch-navigated master demonstration sketch displaying 2-second large digits (`1` to `8`) before running each experiment.

### 04. Advanced & Python AI Projects
- `Python_AI_Serial_Bridge`: Arduino High-Speed Serial Bridge Firmware (115200 Baud).
- `Advanced_PUPPY_BOB_AI`: 6-State FSM AI Pet Companion (Sleep, Petting, Hand Following, Evade, Fallen Alarm).
- `Advanced_Theremin_Instrument`: Ultrasonic Musical Instrument with dynamic LED equalizer bars.

---

## 📜 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

Developed with ❤️ by **INXH Robotics**.
