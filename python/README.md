# inxhbob

Official Python AI & Computer Vision Library for the **INXH Robotics Bob Biped Robot Kit**.

## Features
- **High-Speed Serial Protocol:** Plug-and-play USB connection to Bob Robot with automatic COM port detection.
- **MediaPipe AI Hand Tracking:** Real-time 21-point 3D hand tracking and finger counting (0-5) with robot high-five triggers.
- **Face Detection & Greeting:** Real-time face tracking that commands Bob to look, greet, and interact.
- **Gesture Recognition & Mirroring:** Rock-paper-scissors, thumbs-up, peace signs, and victory dances.
- **Sensor Telemetry Query:** Real-time querying of Bob's touch, tilt, and ultrasonic sonar distance sensors.

## Installation

```bash
pip install inxhrobotics-bob
```

## Quick Start

```python
from inxhbob import BobRobotSerial, FingerCounter
import cv2

# Initialize Bob Robot over USB
bob = BobRobotSerial()

# Show Heart Eyes and play happy tone
bob.show_expression("HEART")
bob.play_sound("HAPPY")

# Perform a dance
bob.execute_motion("DANCE")

# Clean disconnect
bob.close()
```

## Hardware Pinout (v2.0 OttoBlockly Architecture)

Upload `Python_AI_Serial_Bridge.ino` (from `BobRobot` Arduino library v2.0+) before running Python scripts:

| Component | Arduino Nano Pin | Notes |
| :--- | :---: | :--- |
| **Left / Right Leg Servos** | **D2 / D3** | Hip servos (`60°–120°`) |
| **Left / Right Foot Servos** | **D4 / D5** | Ankle servos |
| **Piezo Buzzer** | **D13** | Sound effects |
| **HC-SR04 Ultrasonic** | **D8 (TRIG) / D9 (ECHO)** | Distance sonar |
| **SW-520D Tilt Sensor** | **D10** | Fall detection |
| **TTP223 Touch Sensor** | **A0** | Capacitive touch |
| **MAX7219 8x8 LED Matrix (0°)** | **A1 (CLK) / A2 (CS) / A3 (DIN)** | OttoBlockly native orientation |

## Requirements
- Python >= 3.7
- opencv-python >= 4.5.0
- mediapipe >= 0.8.9
- pyserial >= 3.5

## Official Links
- **Website:** [https://inxhrobotics.com](https://inxhrobotics.com)
- **GitHub:** [https://github.com/inxhrobotics/inxh_BobRobot](https://github.com/inxhrobotics/inxh_BobRobot)
