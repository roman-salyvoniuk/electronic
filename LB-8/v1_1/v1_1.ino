#include <AFMotor.h>

const int PIN_DIR  = 2;
const int PIN_STOP = A0;
const int SPEED    = 110;

AF_DCMotor m1(1, MOTOR12_1KHZ);
AF_DCMotor m2(2, MOTOR12_1KHZ);
AF_DCMotor m3(3, MOTOR34_1KHZ);
AF_DCMotor m4(4, MOTOR34_1KHZ);

enum Direction { DIR_STOP, DIR_FORWARD, DIR_BACKWARD };

Direction currentDir = DIR_STOP;
int speedNow = 0;
unsigned long lastBrakeMs = 0;

void drive(Direction d, int s) {
  m1.setSpeed(s);
  m2.setSpeed(s);
  m3.setSpeed(s);
  m4.setSpeed(s);

  uint8_t cmd = RELEASE;
  if (d == DIR_FORWARD)       cmd = FORWARD;
  else if (d == DIR_BACKWARD) cmd = BACKWARD;

  m1.run(cmd);
  m2.run(cmd);
  m3.run(cmd);
  m4.run(cmd);
}

void setup() {
  pinMode(PIN_DIR, INPUT);
  pinMode(PIN_STOP, INPUT);
  drive(DIR_STOP, 0);
}

void loop() {
  unsigned long now = millis();

  Direction targetDir = DIR_BACKWARD;
  if (digitalRead(PIN_STOP) == HIGH)     targetDir = DIR_STOP;
  else if (digitalRead(PIN_DIR) == HIGH) targetDir = DIR_FORWARD;

  if (currentDir != targetDir) {
    if (speedNow > 0) {
      if (now - lastBrakeMs >= 10) {
        lastBrakeMs = now;
        speedNow -= 20;
        if (speedNow < 55) speedNow = 0;
        drive(currentDir, speedNow);
      }
    } else {
      currentDir = targetDir;
      speedNow = (targetDir == DIR_STOP) ? 0 : SPEED;
      drive(currentDir, speedNow);
    }
  }
}
