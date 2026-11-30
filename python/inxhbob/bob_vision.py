import cv2
import math
import mediapipe as mp

class FingerCounter:
    """
    Real-time Hand Landmark & Finger Counting AI using MediaPipe Hands.
    Uses 3D Vector Distance Ratios for accurate 0-5 finger counting.
    """
    def __init__(self, max_hands=1, detection_confidence=0.7, tracking_confidence=0.7):
        self.mp_hands = mp.solutions.hands
        self.hands = self.mp_hands.Hands(
            max_num_hands=max_hands,
            min_detection_confidence=detection_confidence,
            min_tracking_confidence=tracking_confidence
        )
        self.mp_draw = mp.solutions.drawing_utils
        self.tip_ids = [4, 8, 12, 16, 20] # Thumb, Index, Middle, Ring, Pinky

    def count_fingers(self, img, draw=True):
        img_rgb = cv2.cvtColor(img, cv2.COLOR_BGR2RGB)
        results = self.hands.process(img_rgb)
        finger_count = 0

        if results.multi_hand_landmarks:
            for hand_lms in results.multi_hand_landmarks:
                if draw:
                    self.mp_draw.draw_landmarks(img, hand_lms, self.mp_hands.HAND_CONNECTIONS)

                landmarks = []
                for id, lm in enumerate(hand_lms.landmark):
                    h, w, c = img.shape
                    cx, cy = int(lm.x * w), int(lm.y * h)
                    landmarks.append((id, cx, cy))

                if len(landmarks) >= 21:
                    # Thumb Vector Distance Ratio
                    d_tip_index = math.hypot(landmarks[4][1] - landmarks[5][1], landmarks[4][2] - landmarks[5][2])
                    d_ip_index  = math.hypot(landmarks[3][1] - landmarks[5][1], landmarks[3][2] - landmarks[5][2])

                    if d_tip_index > d_ip_index * 1.15:
                        finger_count += 1

                    # 4 Fingers (Index, Middle, Ring, Pinky)
                    for id in range(1, 5):
                        tip_idx = self.tip_ids[id]
                        pip_idx = tip_idx - 2
                        mcp_idx = tip_idx - 3

                        if (landmarks[tip_idx][2] < landmarks[pip_idx][2]) and (landmarks[tip_idx][2] < landmarks[mcp_idx][2]):
                            finger_count += 1

        return finger_count, img


class FaceTracker:
    """
    Real-time Face Detector using OpenCV Haar Cascades.
    """
    def __init__(self, min_detection_confidence=0.6):
        self.face_cascade = cv2.CascadeClassifier(cv2.data.haarcascades + 'haarcascade_frontalface_default.xml')

    def detect_face(self, img, draw=True):
        gray = cv2.cvtColor(img, cv2.COLOR_BGR2GRAY)
        faces = self.face_cascade.detectMultiScale(gray, 1.1, 5, minSize=(60, 60))
        
        found = False
        center_x, center_y = 0, 0

        if len(faces) > 0:
            x, y, w, h = faces[0]
            center_x = x + (w // 2)
            center_y = y + (h // 2)
            found = True

            if draw:
                cv2.rectangle(img, (x, y), (x + w, y + h), (0, 255, 0), 2)
                cv2.circle(img, (center_x, center_y), 5, (0, 0, 255), -1)
                cv2.putText(img, "FACE DETECTED", (x, y - 10),
                            cv2.FONT_HERSHEY_SIMPLEX, 0.6, (0, 255, 0), 2)

        return found, center_x, center_y, img


class GestureRecognizer:
    """
    Recognizes Hand Gestures: 'THUMBS_UP', 'PEACE', 'OPEN_PALM', 'FIST', 'NONE'.
    """
    def __init__(self):
        self.finger_counter = FingerCounter()

    def detect_gesture(self, img, draw=True):
        count, img = self.finger_counter.count_fingers(img, draw=draw)
        
        gesture = "NONE"
        if count == 5:
            gesture = "OPEN_PALM"
        elif count == 2:
            gesture = "PEACE"
        elif count == 1:
            gesture = "THUMBS_UP"
        elif count == 0:
            gesture = "FIST"

        if draw and gesture != "NONE":
            cv2.putText(img, f"GESTURE: {gesture}", (20, 50),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.8, (255, 255, 0), 2)

        return gesture, img


class EmotionDetector:
    """
    Real-time Facial Emotion & Smile AI using MediaPipe Face Mesh.
    """
    def __init__(self):
        self.mp_face_mesh = mp.solutions.face_mesh
        self.face_mesh = self.mp_face_mesh.FaceMesh(
            max_num_faces=1,
            refine_landmarks=True,
            min_detection_confidence=0.6,
            min_tracking_confidence=0.6
        )

    def detect_emotion(self, img, draw=True):
        img_rgb = cv2.cvtColor(img, cv2.COLOR_BGR2RGB)
        results = self.face_mesh.process(img_rgb)
        emotion = "NEUTRAL"

        if results.multi_face_landmarks:
            for face_lms in results.multi_face_landmarks:
                h, w, _ = img.shape
                pts = [(int(lm.x * w), int(lm.y * h)) for lm in face_lms.landmark]

                left_corner  = pts[61]
                right_corner = pts[291]
                top_lip      = pts[13]
                bottom_lip   = pts[14]

                mouth_width  = math.hypot(right_corner[0] - left_corner[0], right_corner[1] - left_corner[1])
                mouth_height = math.hypot(bottom_lip[0] - top_lip[0], bottom_lip[1] - top_lip[1])
                face_width   = math.hypot(pts[454][0] - pts[234][0], pts[454][1] - pts[234][1])

                if face_width > 0:
                    smile_ratio  = mouth_width / face_width
                    open_ratio   = mouth_height / face_width

                    if open_ratio > 0.15:
                        emotion = "SURPRISE"
                    elif smile_ratio > 0.43:
                        emotion = "SMILE"
                    else:
                        emotion = "NEUTRAL"

                if draw:
                    cv2.circle(img, left_corner, 3, (0, 255, 255), -1)
                    cv2.circle(img, right_corner, 3, (0, 255, 255), -1)
                    cv2.line(img, top_lip, bottom_lip, (255, 0, 255), 2)
                    cv2.putText(img, f"EMOTION: {emotion}", (20, 50),
                                cv2.FONT_HERSHEY_SIMPLEX, 1.0, (0, 255, 0), 2)

        return emotion, img
