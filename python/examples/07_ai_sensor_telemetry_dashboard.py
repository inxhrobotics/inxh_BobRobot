"""
================================================================================
INXH Robotics Bob Kit - AI Vision & Sensor Experiment 07: Telemetry Dashboard
================================================================================
Educational Focus:
- Full Real-Time Heads-Up Display (HUD) combining:
    * MediaPipe 3D Hand Tracking & Finger Count AI
    * MediaPipe Face Detection
    * Hardware HC-SR04 Sonar Distance Bar Graph
    * Hardware TTP223 Touch Switch Indicator
    * Hardware SW-520D Tilt Safety Alert Indicator
================================================================================
"""

import cv2
import time
import sys
import os

# Prioritize local inxhbob module path over site-packages
sys.path.insert(0, os.path.abspath(os.path.join(os.path.dirname(__file__), '..')))

from inxhbob import BobRobotSerial, FingerCounter, FaceTracker

def main():
    print("=================================================");
    print("  INXH ROBOTICS BOB - AI & HARDWARE TELEMETRY HUD");
    print("  Full multi-modal dashboard fusing Computer Vision & Sensors!");
    print("=================================================");

    # 1. Connect to Bob Robot over USB Serial
    bob = BobRobotSerial()

    # 2. Initialize AI Vision Modules
    finger_counter = FingerCounter()
    face_tracker   = FaceTracker()

    # 3. Open Laptop Camera
    cap = cv2.VideoCapture(0)
    if not cap.isOpened():
        print("[Error] Could not open laptop webcam.")
        return

    print("\n[Dashboard Active] Interactive Telemetry HUD running!")
    print("Press 'q' in the camera window to quit.")

    while True:
        success, frame = cap.read()
        if not success:
            break

        frame = cv2.flip(frame, 1)
        h, w, _ = frame.shape

        # 1. Computer Vision Processing
        finger_count, frame = finger_counter.count_fingers(frame, draw=True)
        face_found, cx, cy, frame = face_tracker.detect_face(frame, draw=True)

        # 2. Query Physical Hardware Telemetry from Bob
        sensors = bob.read_sensors()
        sonar_dist = -1.0
        is_touched = False
        is_tilted  = False

        if sensors:
            sonar_dist = sensors.get('sonar', -1.0)
            is_touched = (sensors.get('touch', 0) == 1)
            is_tilted  = (sensors.get('tilt', 0) == 1)

        # ------------------- DRAW HUD DASHBOARD OVERLAY -------------------
        # Background Panel
        cv2.rectangle(frame, (10, 10), (350, 180), (0, 0, 0), -1)
        cv2.rectangle(frame, (10, 10), (350, 180), (0, 255, 255), 2)

        cv2.putText(frame, "BOB MULTI-MODAL TELEMETRY HUD", (20, 32),
                    cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 255, 255), 1)

        # Vision AI Status
        cv2.putText(frame, f"Face AI: {'DETECTED' if face_found else 'SEARCHING'}", (20, 55),
                    cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 255, 0) if face_found else (150, 150, 150), 1)
        cv2.putText(frame, f"Finger AI Count: {finger_count}", (20, 75),
                    cv2.FONT_HERSHEY_SIMPLEX, 0.5, (255, 255, 0), 1)

        # Touch Sensor Status
        touch_color = (0, 255, 0) if is_touched else (150, 150, 150)
        cv2.putText(frame, f"Touch Sensor: {'TOUCHED (PETTED!)' if is_touched else 'IDLE'}", (20, 95),
                    cv2.FONT_HERSHEY_SIMPLEX, 0.5, touch_color, 1)

        # Tilt Sensor Status
        tilt_color = (0, 0, 255) if is_tilted else (0, 255, 0)
        cv2.putText(frame, f"Tilt Sensor: {'TUMBLED/FALLEN!' if is_tilted else 'UPRIGHT OK'}", (20, 115),
                    cv2.FONT_HERSHEY_SIMPLEX, 0.5, tilt_color, 1)

        # Sonar Sensor Distance Bar Graph
        cv2.putText(frame, "Sonar Radar Distance:", (20, 140),
                    cv2.FONT_HERSHEY_SIMPLEX, 0.45, (255, 255, 255), 1)
        
        cv2.rectangle(frame, (20, 150), (330, 168), (50, 50, 50), -1)
        if sonar_dist > 0 and sonar_dist <= 50.0:
            bar_w = int((sonar_dist / 50.0) * 310)
            bar_color = (0, 0, 255) if sonar_dist < 15 else ((0, 255, 255) if sonar_dist < 30 else (0, 255, 0))
            cv2.rectangle(frame, (20, 150), (20 + bar_w, 168), bar_color, -1)
            cv2.putText(frame, f"{sonar_dist:.1f} cm", (140, 164),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.45, (0, 0, 0), 1)
        else:
            cv2.putText(frame, "OUT OF RANGE", (130, 164),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.45, (200, 200, 200), 1)

        # Send live matrix update based on active state
        if is_tilted:
            bob.show_expression("ANGRY")
        elif is_touched:
            bob.show_expression("HEART")
        elif finger_count > 0:
            bob.display_number(finger_count)
        else:
            bob.show_expression("NEUTRAL")

        cv2.imshow("INXH Bob Robot - AI & Hardware Telemetry HUD", frame)

        if cv2.waitKey(1) & 0xFF == ord('q'):
            break

    cap.release()
    cv2.destroyAllWindows()
    bob.close()

if __name__ == "__main__":
    main()
