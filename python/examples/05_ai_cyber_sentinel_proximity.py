"""
================================================================================
INXH Robotics Bob Kit - AI Vision & Sensor Experiment 05: Cyber Sentinel
================================================================================
Educational Focus:
- Fuses Computer Vision (Face Tracking) with Hardware Sensors (HC-SR04 Sonar & Tilt).
- Real-time Proximity & Security Guard Logic:
    * Sonar > 30cm  & Face Seen  -> Neutral Watch Mode
    * Sonar 15-30cm & Face Seen  -> Alert Mode (Surprise Face + Chirp + Distance Overlay)
    * Sonar < 15cm  & Face Seen  -> Intruder Warning (Angry Face + Alarm + Step Back)
    * Tilt Sensor = 1 (Fallen)  -> Emergency Tumble Siren
================================================================================
"""

import cv2
import time
import sys
import os

# Prioritize local inxhbob module path over site-packages
sys.path.insert(0, os.path.abspath(os.path.join(os.path.dirname(__file__), '..')))

from inxhbob import BobRobotSerial, FaceTracker

def main():
    print("=================================================");
    print("  INXH ROBOTICS BOB - AI CYBER SENTINEL & SONAR");
    print("  Combines Camera Face Tracking with Physical Sonar Distance!");
    print("=================================================");

    # 1. Connect to Bob Robot over USB Serial
    bob = BobRobotSerial()

    # 2. Initialize Face Tracker AI
    tracker = FaceTracker()

    # 3. Open Laptop Camera
    cap = cv2.VideoCapture(0)
    if not cap.isOpened():
        print("[Error] Could not open laptop webcam.")
        return

    last_action_time = 0

    print("\n[Sentinel Active] Approach the camera and physical sonar sensor!")
    print("Press 'q' in the camera window to quit.")

    while True:
        success, frame = cap.read()
        if not success:
            break

        frame = cv2.flip(frame, 1)

        # 1. Computer Vision Face Detection
        found, cx, cy, frame = tracker.detect_face(frame, draw=True)

        # 2. Query Hardware Sensors from Bob (Sonar, Touch, Tilt)
        sensors = bob.read_sensors()
        sonar_dist = -1.0
        is_tilted = False

        if sensors:
            sonar_dist = sensors.get('sonar', -1.0)
            is_tilted  = (sensors.get('tilt', 0) == 1)

        # Draw Sensor Telemetry Overlay on Camera Window
        cv2.rectangle(frame, (10, 10), (320, 110), (0, 0, 0), -1)
        cv2.putText(frame, "--- BOB SENSOR HUD ---", (20, 30),
                    cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 255, 255), 1)

        sonar_str = f"{sonar_dist:.1f} cm" if sonar_dist > 0 else "Clear / Out of Range"
        cv2.putText(frame, f"Sonar Distance: {sonar_str}", (20, 55),
                    cv2.FONT_HERSHEY_SIMPLEX, 0.5, (255, 255, 255), 1)
        cv2.putText(frame, f"Tilt Safety Status: {'FALLEN!' if is_tilted else 'Upright OK'}", (20, 80),
                    cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 0, 255) if is_tilted else (0, 255, 0), 1)

        # 3. Multi-Modal Decision Fusion
        current_time = time.time()
        if current_time - last_action_time > 1.0:
            if is_tilted:
                print(">>> EMERGENCY: ROBOT TUMBLED/FALLEN!")
                bob.show_expression("ANGRY")
                bob.play_sound("ALARM")
                last_action_time = current_time

            elif found and sonar_dist > 0 and sonar_dist < 15.0:
                print(">>> INTRUDER CLOSE (<15cm)! Triggering Warning Siren & Backing Up!")
                bob.show_expression("ANGRY")
                bob.play_sound("ALARM")
                bob.execute_motion("WALK_BWD")
                last_action_time = current_time

            elif found and sonar_dist >= 15.0 and sonar_dist <= 30.0:
                print(">>> OBJECT APPROACHING (15-30cm). Alert Face!")
                bob.show_expression("SURPRISE")
                bob.play_sound("SURPRISE")
                last_action_time = current_time

            elif found:
                bob.show_expression("HAPPY")
            else:
                bob.show_expression("NEUTRAL")

        cv2.imshow("INXH Bob Robot - AI Cyber Sentinel", frame)

        if cv2.waitKey(1) & 0xFF == ord('q'):
            break

    cap.release()
    cv2.destroyAllWindows()
    bob.close()

if __name__ == "__main__":
    main()
