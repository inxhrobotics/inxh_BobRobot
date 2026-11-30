"""
================================================================================
INXH Robotics Bob Kit - EXPERIMENT 1: AI FINGER COUNTER & ROBOT REACTION
================================================================================
Educational & Client Showcase Focus:
- Computer Vision AI Hand Landmark Detection (MediaPipe Hands 21 3D Points).
- Counts open fingers from 0 to 5 in real time on laptop webcam.
- Sends live digit count to Bob's MAX7219 LED Matrix Display over USB Serial.
- High-Five Reaction (5 Fingers) triggers Heart Eyes, Happy Sound & Smooth Dance!
================================================================================
"""

import cv2
import time
import sys
import os

# Prioritize local inxhbob module path over site-packages
sys.path.insert(0, os.path.abspath(os.path.join(os.path.dirname(__file__), '..')))

from inxhbob import BobRobotSerial, FingerCounter

def main():
    print("=================================================");
    print("  INXH ROBOTICS BOB - AI FINGER COUNTER DEMO");
    print("=================================================");

    # 1. Connect to Bob Robot over USB Serial (Auto COM Port)
    bob = BobRobotSerial()

    # 2. Initialize MediaPipe 3D Hand Detector
    detector = FingerCounter(max_hands=1, detection_confidence=0.7)

    # 3. Open Laptop Camera
    cap = cv2.VideoCapture(0)
    if not cap.isOpened():
        print("[Error] Could not open laptop webcam.")
        return

    last_count = -1
    last_dance_time = 0

    print("\n[AI Vision Active] Hold your hand up in front of the laptop webcam!")
    print("Press 'q' in the camera window to quit.")

    while True:
        success, frame = cap.read()
        if not success:
            break

        # Flip frame horizontally for mirror view
        frame = cv2.flip(frame, 1)
        current_time = time.time()

        # Count fingers using AI Vision
        count, frame = detector.count_fingers(frame, draw=True)

        # Display status on webcam window
        cv2.putText(frame, f"Fingers Detected: {count}", (20, 50),
                    cv2.FONT_HERSHEY_SIMPLEX, 1.0, (0, 255, 0), 2)

        # Send updated count to Bob Robot if count changed!
        if count != last_count and (current_time - last_dance_time > 0.5):
            print(f"-> Sending Finger Count to Bob: {count}")
            bob.display_number(count)

            # High-Five Reaction! Showing 5 fingers triggers Smooth Dance (with 3s cooldown)
            if count == 5 and (current_time - last_dance_time > 3.0):
                print(">>> HIGH FIVE DETECTED! Bob is performing a smooth dance!")
                bob.show_expression("HEART")
                bob.play_sound("HAPPY")
                bob.execute_motion("DANCE")
                last_dance_time = current_time

            last_count = count

        cv2.imshow("INXH Bob Robot - AI Finger Counter", frame)

        if cv2.waitKey(1) & 0xFF == ord('q'):
            break

    cap.release()
    cv2.destroyAllWindows()
    bob.close()

if __name__ == "__main__":
    main()
