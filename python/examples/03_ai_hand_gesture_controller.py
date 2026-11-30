"""
================================================================================
INXH Robotics Bob Kit - AI Vision Experiment 03: Hand Gesture Controller
================================================================================
Educational Focus:
- Uses MediaPipe Gesture Recognition to interpret hand gestures:
    * 👍 Thumbs Up (1 Finger) -> Heart Eyes (E:HEART) + Happy Tune (S:HAPPY)
    * ✌️ Peace Sign (2 Fingers)-> Victory Dance (M:DANCE)
    * ✋ Open Palm  (5 Fingers)-> Neutral Expression (E:NEUTRAL)
================================================================================
"""

import cv2
import time
import sys
import os

# Prioritize local inxhbob module path over site-packages
sys.path.insert(0, os.path.abspath(os.path.join(os.path.dirname(__file__), '..')))

from inxhbob import BobRobotSerial, GestureRecognizer

def main():
    print("=================================================");
    print("  INXH ROBOTICS BOB - AI GESTURE CONTROLLER");
    print("=================================================");

    bob = BobRobotSerial()
    recognizer = GestureRecognizer()

    cap = cv2.VideoCapture(0)
    if not cap.isOpened():
        print("[Error] Could not open laptop webcam.")
        return

    last_gesture = ""
    last_action_time = 0

    print("\n[AI Vision Active] Show hand gestures to the laptop webcam!")
    print("  - Thumbs Up (1 finger) : Heart Eyes")
    print("  - Peace Sign (2 fingers): Victory Dance")
    print("  - Open Palm (5 fingers) : Neutral Face")
    print("Press 'q' in the camera window to quit.")

    while True:
        success, frame = cap.read()
        if not success:
            break

        frame = cv2.flip(frame, 1)

        # Recognize Gesture
        gesture, frame = recognizer.detect_gesture(frame, draw=True)

        if gesture != last_gesture and (time.time() - last_action_time > 1.5):
            print(f"-> Gesture Triggered: {gesture}")

            if gesture == "THUMBS_UP":
                bob.show_expression("HEART")
                bob.play_sound("HAPPY")
            elif gesture == "PEACE":
                bob.show_expression("HAPPY")
                bob.play_sound("HAPPY")
                bob.execute_motion("DANCE")
            elif gesture == "OPEN_PALM":
                bob.show_expression("NEUTRAL")

            last_gesture = gesture
            last_action_time = time.time()

        cv2.imshow("INXH Bob Robot - AI Gesture Controller", frame)

        if cv2.waitKey(1) & 0xFF == ord('q'):
            break

    cap.release()
    cv2.destroyAllWindows()
    bob.close()

if __name__ == "__main__":
    main()
