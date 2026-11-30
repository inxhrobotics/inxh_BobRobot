"""
================================================================================
INXH Robotics Bob Kit - AI Vision Experiment 02: Face Detector & Greeting
================================================================================
Educational Focus:
- Uses OpenCV Face Detection to scan for human face presence in webcam frames.
- When a human face is detected:
    * Bob winks his matrix eyes (E:WINK)
    * Plays a friendly connection chime (S:HAPPY)
- Demonstrates real-time AI computer vision human-robot interaction!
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
    print("  INXH ROBOTICS BOB - AI FACE GREETING EXPERIMENT");
    print("=================================================");

    bob = BobRobotSerial()
    tracker = FaceTracker()

    cap = cv2.VideoCapture(0)
    if not cap.isOpened():
        print("[Error] Could not open laptop webcam.")
        return

    face_active = False
    last_greeting_time = 0

    print("\n[AI Vision Active] Look at your laptop webcam!")
    print("Press 'q' in the camera window to quit.")

    while True:
        success, frame = cap.read()
        if not success:
            break

        frame = cv2.flip(frame, 1)

        # Detect face in camera frame
        found, cx, cy, frame = tracker.detect_face(frame, draw=True)

        if found:
            # Greet user if face newly detected or 5 seconds elapsed
            if not face_active or (time.time() - last_greeting_time > 5):
                print(f"-> Face Detected at Coordinates (X:{cx}, Y:{cy})! Greeting User!")
                bob.show_expression("WINK")
                bob.play_sound("HAPPY")
                last_greeting_time = time.time()
                face_active = True
        else:
            if face_active:
                print("-> Face Left Camera View. Idle Expression.")
                bob.show_expression("NEUTRAL")
                face_active = False

        cv2.imshow("INXH Bob Robot - AI Face Detector", frame)

        if cv2.waitKey(1) & 0xFF == ord('q'):
            break

    cap.release()
    cv2.destroyAllWindows()
    bob.close()

if __name__ == "__main__":
    main()
