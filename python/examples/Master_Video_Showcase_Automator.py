"""
================================================================================
INXH Robotics Bob Kit - MASTER CLIENT SHOWCASE VIDEO AUTOMATOR
================================================================================
Educational & Client Showcase Focus:
- All-in-one seamless presentation script designed for shooting video demos!
- Displays broadcast-quality INXH Robotics HUD banners on laptop webcam window.
- Quick Keyboard Mode Switching for Video Recording:
    * Press '1' : Demo Mode 1 - Real-Time AI Finger Counter (0-5 Matrix Display)
    * Press '2' : Demo Mode 2 - MediaPipe Facial Emotion & Smile Mirroring
    * Press '3' : Demo Mode 3 - Hand Gesture Controller (Thumbs Up, Peace Sign)
    * Press '4' : Demo Mode 4 - Hardware Sensor Telemetry HUD (Sonar, Touch, Tilt)
    * Press 'q' : Quit Demo
================================================================================
"""

import cv2
import time
import math
import sys
import os

# Prioritize local inxhbob module path over site-packages
sys.path.insert(0, os.path.abspath(os.path.join(os.path.dirname(__file__), '..')))

from inxhbob import BobRobotSerial, FingerCounter, FaceTracker, GestureRecognizer, EmotionDetector

def main():
    print("=================================================");
    print("  INXH ROBOTICS BOB - MASTER VIDEO SHOWCASE AUTOMATOR");
    print("  Designed for Client Filming & Demonstrations!");
    print("=================================================");
    print("  KEYBOARD CONTROLS FOR VIDEO FILMING:");
    print("    [1] Real-Time AI Finger Counter");
    print("    [2] Facial Emotion & Smile Mirroring");
    print("    [3] Hand Gesture Controller");
    print("    [4] Multi-Modal Hardware Sensor Telemetry HUD");
    print("    [Q] Quit Demo");
    print("=================================================");

    # 1. Connect to Bob Robot over USB Serial
    bob = BobRobotSerial()

    # 2. Initialize AI Vision Modules
    finger_counter = FingerCounter()
    face_tracker   = FaceTracker()
    gesture_rec    = GestureRecognizer()
    emotion_det    = EmotionDetector()

    # 3. Open Laptop Camera
    cap = cv2.VideoCapture(0)
    if not cap.isOpened():
        print("[Error] Could not open laptop webcam.")
        return

    demo_mode = 1
    last_action_time = 0
    last_dance_time = 0
    last_count = -1
    last_emotion = ""
    last_gesture = ""

    print("\n[Video Studio Active] Ready for recording!")
    bob.show_expression("HAPPY")
    bob.play_sound("HAPPY")
    time.sleep(1)
    bob.show_expression("NEUTRAL")

    while True:
        success, frame = cap.read()
        if not success:
            break

        frame = cv2.flip(frame, 1)
        h, w, _ = frame.shape
        current_time = time.time()

        # =========================================================================
        # DEMO MODE 1: REAL-TIME AI FINGER COUNTER
        # =========================================================================
        if demo_mode == 1:
            count, frame = finger_counter.count_fingers(frame, draw=True)

            # Broadcast HUD Banner
            cv2.rectangle(frame, (0, 0), (w, 50), (15, 23, 42), -1)
            cv2.putText(frame, "INXH ROBOTICS | DEMO 1: AI FINGER COUNTER (0-5)", (20, 32),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.7, (0, 255, 255), 2)

            cv2.rectangle(frame, (20, h - 60), (320, h - 15), (0, 151, 157), -1)
            cv2.putText(frame, f"FINGERS DETECTED: {count}", (35, h - 30),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.7, (255, 255, 255), 2)

            if count != last_count and (current_time - last_action_time > 0.4):
                bob.display_number(count)
                if count == 5 and (current_time - last_dance_time > 3.5):
                    bob.show_expression("HEART")
                    bob.play_sound("HAPPY")
                    bob.execute_motion("DANCE")
                    last_dance_time = current_time
                last_count = count
                last_action_time = current_time

        # =========================================================================
        # DEMO MODE 2: FACIAL EMOTION & SMILE MIRRORING
        # =========================================================================
        elif demo_mode == 2:
            emotion, frame = emotion_det.detect_emotion(frame, draw=True)

            # Broadcast HUD Banner
            cv2.rectangle(frame, (0, 0), (w, 50), (15, 23, 42), -1)
            cv2.putText(frame, "INXH ROBOTICS | DEMO 2: AI SMILE & EMOTION MIRROR", (20, 32),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.7, (0, 255, 255), 2)

            if emotion != last_emotion and (current_time - last_action_time > 1.2):
                if emotion == "SMILE" and (current_time - last_dance_time > 3.5):
                    bob.show_expression("HEART")
                    bob.play_sound("HAPPY")
                    bob.execute_motion("DANCE")
                    last_dance_time = current_time
                elif emotion == "SURPRISE":
                    bob.show_expression("SURPRISE")
                    bob.play_sound("SURPRISE")
                else:
                    bob.show_expression("NEUTRAL")
                last_emotion = emotion
                last_action_time = current_time

        # =========================================================================
        # DEMO MODE 3: HAND GESTURE CONTROLLER
        # =========================================================================
        elif demo_mode == 3:
            gesture, frame = gesture_rec.detect_gesture(frame, draw=True)

            # Broadcast HUD Banner
            cv2.rectangle(frame, (0, 0), (w, 50), (15, 23, 42), -1)
            cv2.putText(frame, "INXH ROBOTICS | DEMO 3: HAND GESTURE CONTROLLER", (20, 32),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.7, (0, 255, 255), 2)

            if gesture != last_gesture and (current_time - last_action_time > 1.5):
                if gesture == "THUMBS_UP":
                    bob.show_expression("HEART")
                    bob.play_sound("HAPPY")
                elif gesture == "PEACE" and (current_time - last_dance_time > 3.5):
                    bob.show_expression("HAPPY")
                    bob.play_sound("HAPPY")
                    bob.execute_motion("DANCE")
                    last_dance_time = current_time
                elif gesture == "OPEN_PALM":
                    bob.show_expression("NEUTRAL")
                last_gesture = gesture
                last_action_time = current_time

        # =========================================================================
        # DEMO MODE 4: MULTI-MODAL HARDWARE SENSOR TELEMETRY HUD
        # =========================================================================
        elif demo_mode == 4:
            finger_count, frame = finger_counter.count_fingers(frame, draw=True)
            face_found, cx, cy, frame = face_tracker.detect_face(frame, draw=True)

            sensors = bob.read_sensors()
            sonar_dist = sensors.get('sonar', -1.0) if sensors else -1.0
            is_touched = (sensors.get('touch', 0) == 1) if sensors else False
            is_tilted  = (sensors.get('tilt', 0) == 1) if sensors else False

            # Broadcast HUD Banner
            cv2.rectangle(frame, (0, 0), (w, 50), (15, 23, 42), -1)
            cv2.putText(frame, "INXH ROBOTICS | DEMO 4: HARDWARE SENSOR TELEMETRY HUD", (20, 32),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.65, (0, 255, 255), 2)

            # HUD Panel Overlay
            cv2.rectangle(frame, (15, 65), (350, 210), (15, 23, 42), -1)
            cv2.rectangle(frame, (15, 65), (350, 210), (0, 151, 157), 2)

            cv2.putText(frame, f"Face AI: {'DETECTED' if face_found else 'SEARCHING'}", (25, 90),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 255, 0) if face_found else (150, 150, 150), 1)
            cv2.putText(frame, f"Finger AI Count: {finger_count}", (25, 110),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.5, (255, 255, 0), 1)
            cv2.putText(frame, f"Touch Switch: {'PETTED! ❤️' if is_touched else 'IDLE'}", (25, 130),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 255, 0) if is_touched else (150, 150, 150), 1)
            cv2.putText(frame, f"Tilt Sensor: {'FALLEN! ⚠️' if is_tilted else 'UPRIGHT OK'}", (25, 150),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 0, 255) if is_tilted else (0, 255, 0), 1)

            sonar_str = f"{sonar_dist:.1f} cm" if sonar_dist > 0 else "Clear"
            cv2.putText(frame, f"Sonar Distance: {sonar_str}", (25, 175),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.5, (255, 255, 255), 1)

            if is_tilted:
                bob.show_expression("ANGRY")
            elif is_touched:
                bob.show_expression("HEART")
            elif finger_count > 0:
                bob.display_number(finger_count)
            else:
                bob.show_expression("NEUTRAL")

        # Bottom Instructions Line
        cv2.putText(frame, "Press Keys [1] Finger AI | [2] Smile Mirror | [3] Gestures | [4] Sensor HUD | [Q] Quit",
                    (15, h - 15), cv2.FONT_HERSHEY_SIMPLEX, 0.45, (200, 200, 200), 1)

        cv2.imshow("INXH Robotics Bob - Master Video Showcase", frame)

        key = cv2.waitKey(1) & 0xFF
        if key == ord('1'):
            demo_mode = 1
            print(">>> Switched to Mode 1: Finger AI Counter")
            bob.show_expression("NEUTRAL")
        elif key == ord('2'):
            demo_mode = 2
            print(">>> Switched to Mode 2: Smile & Emotion Mirroring")
            bob.show_expression("NEUTRAL")
        elif key == ord('3'):
            demo_mode = 3
            print(">>> Switched to Mode 3: Hand Gesture Controller")
            bob.show_expression("NEUTRAL")
        elif key == ord('4'):
            demo_mode = 4
            print(">>> Switched to Mode 4: Multi-Modal Sensor Telemetry HUD")
            bob.show_expression("NEUTRAL")
        elif key == ord('q'):
            break

    cap.release()
    cv2.destroyAllWindows()
    bob.close()

if __name__ == "__main__":
    main()
