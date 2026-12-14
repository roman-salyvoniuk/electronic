#include <AFMotor.h>

const int PIN_DIR  = 2;
const int PIN_STOP = A0;
const int CRUISE_SPEED = 110;
const int STRAFE_SPEED = 170;
const unsigned long STUCK_TIME_MS  = 3000;
const unsigned long STRAFE_TIME_MS = 1500;

AF_DCMotor m1(1, MOTOR12_1KHZ);
AF_DCMotor m2(2, MOTOR12_1KHZ);
AF_DCMotor m3(3, MOTOR34_1KHZ);
AF_DCMotor m4(4, MOTOR34_1KHZ);

enum Direction { DIR_STOP, DIR_FORWARD, DIR_BACKWARD, DIR_STRAFE_UP, DIR_STRAFE_DOWN };

Direction currentDir = DIR_STOP;
int speedNow = 0;
unsigned long lastBrakeMs = 0;
unsigned long stuckSince  = 0;
unsigned long strafeStart = 0;

void drive(Direction d, int s) {
  m1.setSpeed(s);
  m2.setSpeed(s);
  m3.setSpeed(s);
  m4.setSpeed(s);

  if (d == DIR_FORWARD) {
    m1.run(FORWARD);  m2.run(FORWARD);  m3.run(FORWARD);  m4.run(FORWARD);
  } else if (d == DIR_BACKWARD) {
    m1.run(BACKWARD); m2.run(BACKWARD); m3.run(BACKWARD); m4.run(BACKWARD);
  } else if (d == DIR_STRAFE_UP) {
    m1.run(BACKWARD); m2.run(FORWARD);  m3.run(BACKWARD); m4.run(FORWARD);
  } else if (d == DIR_STRAFE_DOWN) {
    m1.run(FORWARD);  m2.run(BACKWARD); m3.run(FORWARD);  m4.run(BACKWARD);
  } else {
    m1.run(RELEASE);  m2.run(RELEASE);  m3.run(RELEASE);  m4.run(RELEASE);
  }
}

void setup() {
  pinMode(PIN_DIR, INPUT);
  pinMode(PIN_STOP, INPUT);
  randomSeed(analogRead(A4));
  drive(DIR_STOP, 0);
}

void loop() {
  unsigned long now = millis();

  if (strafeStart > 0) {
    if (now - strafeStart >= STRAFE_TIME_MS) {
      strafeStart = 0;
      currentDir = DIR_STOP;
      speedNow = 0;
      drive(DIR_STOP, 0);
    }
    return;
  }

  Direction targetDir = DIR_BACKWARD;
  if (digitalRead(PIN_STOP) == HIGH)     targetDir = DIR_STOP;
  else if (digitalRead(PIN_DIR) == HIGH) targetDir = DIR_FORWARD;

  if (targetDir == DIR_STOP) {
    if (stuckSince == 0) stuckSince = now;
    if (now - stuckSince >= STUCK_TIME_MS) {
      currentDir = (random(0, 2) == 0) ? DIR_STRAFE_UP : DIR_STRAFE_DOWN;
      speedNow = STRAFE_SPEED;
      strafeStart = now;
      stuckSince = 0;
      drive(currentDir, speedNow);
      return;
    }
  } else {
    stuckSince = 0;
  }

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
      speedNow = (targetDir == DIR_STOP) ? 0 : CRUISE_SPEED;
      drive(currentDir, speedNow);
    }
  }
}
