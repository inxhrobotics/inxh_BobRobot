"""
INXH Robotics Bob Python AI Library (inxhbob)
==============================================
Provides high-level Serial Communication and Computer Vision (OpenCV + MediaPipe)
integration for the INXH Robotics Bob Biped Robot Kit.
"""

from .bob_serial import BobRobotSerial
from .bob_vision import FingerCounter, FaceTracker, GestureRecognizer, EmotionDetector

__version__ = "2.0.0"
__author__ = "INXH Robotics"
__all__ = ["BobRobotSerial", "FingerCounter", "FaceTracker", "GestureRecognizer", "EmotionDetector"]
