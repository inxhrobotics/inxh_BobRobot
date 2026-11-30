"""
================================================================================
INXH Robotics Bob Kit - AI Vision Experiment 04: Facial Emotion Mirroring
================================================================================
Educational Focus:
- Uses MediaPipe 468-Landmark Face Mesh to detect human facial emotions:
    * SMILE     -> Bob mirrors with Heart Eyes (E:HEART) + Happy Tune (S:HAPPY) + Dance!
    * SURPRISE  -> Bob mirrors with Surprised Eyes (E:SURPRISE) + Chirp Sound!
    * NEUTRAL   -> Bob mirrors with Calm Neutral Face (E:NEUTRAL).
================================================================================
"""

import cv2
import time
import sys
import os

# Prioritize local inxhbob module path over site-packages
sys.path.insert(0, os.path.abspath(os.path.join(os.path.dirname(__file__), '..')))

from inxhbob import BobRobotSerial, EmotionDetector

def main():
    print("=================================================");
    print("  INXH ROBOTICS BOB - AI EMOTION MIRROR EXPERIMENT");
    print("  Smile or open your mouth in front of the laptop camera!");
    print("=================================================");

    # 1. Connect to Bob Robot over USB Serial
    bob = BobRobotSerial()

    # 2. Initialize MediaPipe Emotion AI Detector
    detector = EmotionDetector()

    # 3. Open Laptop Camera
    cap = cv2.VideoCapture(0)
    if not cap.isOpened():
        print("[Error] Could not open laptop webcam.")
        return

    last_emotion = ""
    last_action_time = 0

    print("\n[AI Vision Active] Look at the camera and SMILE!")
    print("Press 'q' in the camera window to quit.")

    while True:
        success, frame = cap.read()
        if not success:
            break

        frame = cv2.flip(frame, 1)

        # Detect Emotion using Face Mesh AI
        emotion, frame = detector.detect_emotion(frame, draw=True)

        # Trigger reaction when emotion changes or after delay
        if emotion != last_emotion and (time.time() - last_action_time > 1.2):
            print(f"-> Detected Facial Emotion: {emotion}")

            if emotion == "SMILE":
                print(">>> SMILE DETECTED! Bob is smiling & dancing!")
                bob.show_expression("HEART")
                bob.play_sound("HAPPY")
                #bob.execute_motion("DANCE")
            elif emotion == "SURPRISE":
                print(">>> SURPRISE DETECTED! Bob is surprised!")
                bob.show_expression("SURPRISE")
                bob.play_sound("SURPRISE")
            else:
                bob.show_expression("NEUTRAL")

            last_emotion = emotion
            last_action_time = time.time()

        cv2.imshow("INXH Bob Robot - AI Emotion Mirror", frame)

        if cv2.waitKey(1) & 0xFF == ord('q'):
            break

    cap.release()
    cv2.destroyAllWindows()
    bob.close()

if __name__ == "__main__":
    main()
