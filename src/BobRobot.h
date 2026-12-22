/*
  BobRobot.h - Custom Educational Library for INXH Robotics Otto/Bob Biped Robot
  
  Features:
  - 4-DOF Bipedal Motion Control (Walk Forward/Backward, Turn, Dance, Moonwalk, Tiptoe)
  - Safe Hip Angle Constraints [60°, 120°] to prevent ankle wire binding
  - Bit-Bang MAX7219 8x8 LED Matrix Driver with low-power intensity & 8 symmetry modes
  - Tone & Sound Effect Synthesizer
  - HC-SR04 Ultrasonic Sonar, TTP223 Touch Switch & SW-520D Tilt Sensor Helpers
*/

#ifndef BobRobot_h
#define BobRobot_h

#include <Arduino.h>
#include <Servo.h>

// Facial Expressions enum
enum BobExpression {
  EXP_NEUTRAL,
  EXP_HAPPY,
  EXP_SAD,
  EXP_WINK,
  EXP_SURPRISE,
  EXP_ANGRY,
  EXP_HEART,
  EXP_SLEEP,
  EXP_LOOK_LEFT,
  EXP_LOOK_RIGHT,
  EXP_ARROW_UP,
  EXP_CLEAR
};

// Sound Effects enum
enum BobSound {
  S_CONNECTION,
  S_DISCONNECT,
  S_BUTTON,
  S_HAPPY,
  S_SAD,
  S_SURPRISE,
  S_OHOOH,
  S_CONFUSED,
  S_ALARM
};

class BobRobot {
  public:
    BobRobot();

    // Initialization with Default Pins (v2.0 OttoBlockly Architecture)
    void init(int pinYL = 2, int pinYR = 3, int pinRL = 4, int pinRR = 5,
              int pinBuzzer = 13, int pinTouch = A0, int pinTilt = 10,
              int pinEcho = 9, int pinTrig = 8,
              int pinDin = A3, int pinCs = A2, int pinClk = A1);

    // Servo Trims, Power Control & Safe Positions
    void attachServos();
    void detachServos();
    void setTrims(int trimYL, int trimYR, int trimRL, int trimRR);
    void home();
    void setLegPositions(int yl, int yr, int rl, int rr, int durationMs = 200);

    // Motion Control Routines
    void walkForward(int steps = 1, int speedMs = 1000);
    void walkBackward(int steps = 1, int speedMs = 1000);
    void turnLeft(int steps = 1, int speedMs = 1000);
    void turnRight(int steps = 1, int speedMs = 1000);
    void bendLeft(int steps = 1, int speedMs = 600);
    void bendRight(int steps = 1, int speedMs = 600);
    void shakeLeg(int steps = 1, int speedMs = 800);
    void moonwalk(int steps = 1, int speedMs = 1000);
    void tiptoe(int steps = 1, int speedMs = 800);
    void dance();

    // Audio & Sounds
    void playTone(unsigned int frequency, unsigned long duration);
    void playSound(BobSound sound);

    // MAX7219 LED Matrix Routines
    void initMatrix();
    void clearMatrix();
    void setMatrixRotation(int rotationMode); // 0 to 7 (Default: 0)
    void showExpression(BobExpression exp);
    void drawBitmap(const byte bitmap[8]);
    void setPixel(int x, int y, bool state);
    void scrollText(const char* text, int speedMs = 100);

    // Sensor Helpers
    bool readTouch();
    bool readTilt();
    float getDistanceCM();

  private:
    int _pinYL, _pinYR, _pinRL, _pinRR;
    int _pinBuzzer, _pinTouch, _pinTilt;
    int _pinEcho, _pinTrig;
    int _pinDin, _pinCs, _pinClk;

    Servo _servoYL, _servoYR, _servoRL, _servoRR;

    int _trimYL, _trimYR, _trimRL, _trimRR;
    int _posYL, _posYR, _posRL, _posRR;

    int _matrixRotation; // Mode 0 to 7

    void max7219Write(byte reg, byte data);
};

#endif
