import os
import math
import urllib.request
import cv2
import mediapipe as mp

_USE_LEGACY_SOLUTIONS = hasattr(mp, "solutions")

_HAND_MODEL_URL = (
    "https://storage.googleapis.com/mediapipe-models/"
    "hand_landmarker/hand_landmarker/float16/1/hand_landmarker.task"
)
_FACE_MODEL_URL = (
    "https://storage.googleapis.com/mediapipe-models/"
    "face_landmarker/face_landmarker/float16/1/face_landmarker.task"
)

_HAND_CONNECTIONS = (
    (0, 1), (1, 2), (2, 3), (3, 4),
    (0, 5), (5, 6), (6, 7), (7, 8),
    (5, 9), (9, 10), (10, 11), (11, 12),
    (9, 13), (13, 14), (14, 15), (15, 16),
    (13, 17), (0, 17), (17, 18), (18, 19), (19, 20),
)


def _ensure_model(filename, url):
    """Downloads and caches MediaPipe .task model bundle on first use."""
    model_dir = os.path.join(os.path.expanduser("~"), ".inxhbob", "models")
    os.makedirs(model_dir, exist_ok=True)
    model_path = os.path.join(model_dir, filename)
    if not os.path.exists(model_path) or os.path.getsize(model_path) == 0:
        print(f"[inxhbob] Downloading AI model '{filename}' (first run only)...")
        try:
            urllib.request.urlretrieve(url, model_path)
            print(f"[inxhbob] Model saved to {model_path}")
        except Exception as e:
            if os.path.exists(model_path):
                os.remove(model_path)
            raise RuntimeError(
                f"Failed to download MediaPipe model '{filename}' from {url}: {e}\n"
                f"Please check internet connection or install legacy mediapipe<=0.10.21."
            ) from e
    return model_path


def _draw_hand_landmarks(img, landmarks):
    """Draws 21 hand landmarks and connections using OpenCV."""
    for start_idx, end_idx in _HAND_CONNECTIONS:
        if start_idx < len(landmarks) and end_idx < len(landmarks):
            pt1 = (landmarks[start_idx][1], landmarks[start_idx][2])
            pt2 = (landmarks[end_idx][1], landmarks[end_idx][2])
            cv2.line(img, pt1, pt2, (255, 255, 255), 2)
    for _, cx, cy in landmarks:
        cv2.circle(img, (cx, cy), 4, (0, 0, 255), -1)


class FingerCounter:
    """
    Real-time Hand Landmark & Finger Counting AI using MediaPipe Hands.
    Supports both legacy mp.solutions (<=0.10.21) and modern MediaPipe Tasks (>=0.10.30 / 1.0+).
    Uses 3D Vector Distance Ratios for accurate 0-5 finger counting.
    """
    def __init__(self, max_hands=1, detection_confidence=0.7, tracking_confidence=0.7):
        self.tip_ids = [4, 8, 12, 16, 20]  # Thumb, Index, Middle, Ring, Pinky
        if _USE_LEGACY_SOLUTIONS:
            self._backend = "solutions"
            self.mp_hands = mp.solutions.hands
            self.hands = self.mp_hands.Hands(
                max_num_hands=max_hands,
                min_detection_confidence=detection_confidence,
                min_tracking_confidence=tracking_confidence
            )
            self.mp_draw = mp.solutions.drawing_utils
        else:
            self._backend = "tasks"
            from mediapipe.tasks import python as mp_python
            from mediapipe.tasks.python import vision as mp_vision

            model_path = _ensure_model("hand_landmarker.task", _HAND_MODEL_URL)
            options = mp_vision.HandLandmarkerOptions(
                base_options=mp_python.BaseOptions(model_asset_path=model_path),
                running_mode=mp_vision.RunningMode.IMAGE,
                num_hands=max_hands,
                min_hand_detection_confidence=detection_confidence,
                min_hand_presence_confidence=detection_confidence,
                min_tracking_confidence=tracking_confidence,
            )
            self.hands = mp_vision.HandLandmarker.create_from_options(options)

    def _extract_hands(self, img_rgb):
        """Returns a list of hands, where each hand is an iterable of NormalizedLandmark."""
        if self._backend == "solutions":
            results = self.hands.process(img_rgb)
            if not results.multi_hand_landmarks:
                return []
            return [hand_lms.landmark for hand_lms in results.multi_hand_landmarks]
        mp_image = mp.Image(image_format=mp.ImageFormat.SRGB, data=img_rgb)
        results = self.hands.detect(mp_image)
        return results.hand_landmarks or []

    def count_fingers(self, img, draw=True):
        img_rgb = cv2.cvtColor(img, cv2.COLOR_BGR2RGB)
        hands_list = self._extract_hands(img_rgb)
        finger_count = 0
        h, w, _ = img.shape

        for hand_lms in hands_list:
            landmarks = [
                (idx, int(lm.x * w), int(lm.y * h))
                for idx, lm in enumerate(hand_lms)
            ]

            if draw:
                _draw_hand_landmarks(img, landmarks)

            if len(landmarks) >= 21:
                # Thumb Vector Distance Ratio
                d_tip_index = math.hypot(landmarks[4][1] - landmarks[5][1], landmarks[4][2] - landmarks[5][2])
                d_ip_index  = math.hypot(landmarks[3][1] - landmarks[5][1], landmarks[3][2] - landmarks[5][2])

                if d_tip_index > d_ip_index * 1.15:
                    finger_count += 1

                # 4 Fingers (Index, Middle, Ring, Pinky)
                for idx in range(1, 5):
                    tip_idx = self.tip_ids[idx]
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
    Real-time Facial Emotion & Smile AI using MediaPipe Face Mesh / FaceLandmarker.
    Supports both legacy mp.solutions (<=0.10.21) and modern MediaPipe Tasks (>=0.10.30 / 1.0+).
    """
    def __init__(self):
        if _USE_LEGACY_SOLUTIONS:
            self._backend = "solutions"
            self.mp_face_mesh = mp.solutions.face_mesh
            self.face_mesh = self.mp_face_mesh.FaceMesh(
                max_num_faces=1,
                refine_landmarks=True,
                min_detection_confidence=0.6,
                min_tracking_confidence=0.6
            )
        else:
            self._backend = "tasks"
            from mediapipe.tasks import python as mp_python
            from mediapipe.tasks.python import vision as mp_vision

            model_path = _ensure_model("face_landmarker.task", _FACE_MODEL_URL)
            options = mp_vision.FaceLandmarkerOptions(
                base_options=mp_python.BaseOptions(model_asset_path=model_path),
                running_mode=mp_vision.RunningMode.IMAGE,
                num_faces=1,
                min_face_detection_confidence=0.6,
                min_face_presence_confidence=0.6,
                min_tracking_confidence=0.6,
            )
            self.face_mesh = mp_vision.FaceLandmarker.create_from_options(options)

    def _extract_faces(self, img_rgb):
        """Returns a list of faces, where each face is an iterable of NormalizedLandmark."""
        if self._backend == "solutions":
            results = self.face_mesh.process(img_rgb)
            if not results.multi_face_landmarks:
                return []
            return [face_lms.landmark for face_lms in results.multi_face_landmarks]
        mp_image = mp.Image(image_format=mp.ImageFormat.SRGB, data=img_rgb)
        results = self.face_mesh.detect(mp_image)
        return results.face_landmarks or []

    def detect_emotion(self, img, draw=True):
        img_rgb = cv2.cvtColor(img, cv2.COLOR_BGR2RGB)
        faces_list = self._extract_faces(img_rgb)
        emotion = "NEUTRAL"
        h, w, _ = img.shape

        for face_lms in faces_list:
            pts = [(int(lm.x * w), int(lm.y * h)) for lm in face_lms]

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
