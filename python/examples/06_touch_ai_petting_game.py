"""
================================================================================
INXH Robotics Bob Kit - AI Vision & Sensor Experiment 06: Touch AI Game
================================================================================
Educational Focus:
- Combines TTP223 Touch Switch with MediaPipe AI Finger Counter.
- Game Flow:
    1. Touch Bob's head (Pin 7) to start the High-Five Challenge!
    2. Computer screen prompts: "SHOW 5 FINGERS TO CAMERA!"
    3. Student shows 5 fingers to webcam -> MediaPipe AI verifies!
    4. Bob celebrates with Heart Eyes (E:HEART), Happy Chime, and Dance!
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
    print("  INXH ROBOTICS BOB - TOUCH AI HIGH-FIVE GAME");
    print("  1. Touch Bob's head switch to activate!");
    print("  2. Show 5 fingers to the camera to win!");
    print("=================================================");

    # 1. Connect to Bob Robot over USB Serial
    bob = BobRobotSerial()

    # 2. Initialize MediaPipe Finger Counter AI
    counter = FingerCounter()

    # 3. Open Laptop Camera
    cap = cv2.VideoCapture(0)
    if not cap.isOpened():
        print("[Error] Could not open laptop webcam.")
        return

    game_active = False
    game_start_time = 0

    print("\n[Game Ready] Touch Bob's head switch to start!")
    print("Press 'q' in the camera window to quit.")

    while True:
        success, frame = cap.read()
        if not success:
            break

        frame = cv2.flip(frame, 1)

        # 1. Query Hardware Sensors from Bob
        sensors = bob.read_sensors()
        is_touched = False
        if sensors:
            is_touched = (sensors.get('touch', 0) == 1)

        # 2. Check if student touched Bob's head
        if is_touched and not game_active:
            print(">>> HEAD TOUCH DETECTED! High-Five Challenge Started!")
            bob.show_expression("HEART")
            bob.play_sound("HAPPY")
            game_active = True
            game_start_time = time.time()

        # 3. Game Active Mode: MediaPipe AI verifies High-Five (5 fingers)
        if game_active:
            # Count fingers extended
            finger_count, frame = counter.count_fingers(frame, draw=True)

            # Draw Challenge Banner
            cv2.rectangle(frame, (10, 10), (600, 80), (255, 0, 128), -1)
            cv2.putText(frame, "CHALLENGE: SHOW 5 FINGERS (HIGH FIVE!)", (20, 45),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.8, (255, 255, 255), 2)
            cv2.putText(frame, f"Fingers Detected: {finger_count}", (20, 70),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.6, (0, 255, 255), 2)

            # Check for Win Condition (5 fingers)
            if finger_count == 5:
                print(">>> HIGH FIVE VERIFIED BY AI! BOB WINS & DANCES!")
                cv2.rectangle(frame, (100, 200), (540, 300), (0, 255, 0), -1)
                cv2.putText(frame, "YOU WIN! HIGH FIVE!", (120, 260),
                            cv2.FONT_HERSHEY_SIMPLEX, 1.2, (0, 0, 0), 3)

                bob.show_expression("HEART")
                bob.play_sound("HAPPY")
                bob.execute_motion("DANCE")
                game_active = False

            # Timeout after 10 seconds if no high-five
            elif time.time() - game_start_time > 10:
                print("-> Time's up! Resetting game.")
                bob.show_expression("NEUTRAL")
                game_active = False
        else:
            # Idle banner
            cv2.putText(frame, "TOUCH BOB'S HEAD SWITCH TO PLAY!", (20, 40),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.8, (0, 255, 0), 2)

        cv2.imshow("INXH Bob Robot - Touch AI Petting Game", frame)

        if cv2.waitKey(1) & 0xFF == ord('q'):
            break

    cap.release()
    cv2.destroyAllWindows()
    bob.close()

if __name__ == "__main__":
    main()
