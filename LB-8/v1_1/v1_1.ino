#include <AFMotor.h>

const int PIN_DIR  = 2;
const int PIN_STOP = A0;

const int MOTOR_FL_CHANNEL = 1;
const int MOTOR_RL_CHANNEL = 2;
const int MOTOR_RR_CHANNEL = 3;
const int MOTOR_FR_CHANNEL = 4;

const int STOP_SPEED      = 0;
const int MIN_RUN_SPEED   = 55;
const int CRUISE_SPEED    = 110;
const int BRAKE_STEP      = 20;
const unsigned long BRAKE_INTERVAL_MS = 10;

AF_DCMotor motorFL(MOTOR_FL_CHANNEL, MOTOR12_1KHZ);
AF_DCMotor motorRL(MOTOR_RL_CHANNEL, MOTOR12_1KHZ);
AF_DCMotor motorRR(MOTOR_RR_CHANNEL, MOTOR34_1KHZ);
AF_DCMotor motorFR(MOTOR_FR_CHANNEL, MOTOR34_1KHZ);

enum Direction {
  DIR_STOP,
  DIR_FORWARD,
  DIR_BACKWARD
};

Direction currentDir = DIR_STOP;
int speedNow = STOP_SPEED;
unsigned long lastBrakeMs = 0;

void initPins() {
  pinMode(PIN_DIR, INPUT);
  pinMode(PIN_STOP, INPUT);
}

void drive(Direction dir, int speedValue) {
  motorFL.setSpeed(speedValue);
  motorRL.setSpeed(speedValue);
  motorRR.setSpeed(speedValue);
  motorFR.setSpeed(speedValue);

  uint8_t command = RELEASE;
  if (dir == DIR_FORWARD) {
    command = FORWARD;
  } else if (dir == DIR_BACKWARD) {
    command = BACKWARD;
  }

  motorFL.run(command);
  motorRL.run(command);
  motorRR.run(command);
  motorFR.run(command);
}

Direction readTargetDirection() {
  if (digitalRead(PIN_STOP) == HIGH) {
    return DIR_STOP;
  }
  if (digitalRead(PIN_DIR) == HIGH) {
    return DIR_FORWARD;
  }
  return DIR_BACKWARD;
}

void brakeStep(unsigned long now) {
  if (now - lastBrakeMs < BRAKE_INTERVAL_MS) {
    return;
  }
  lastBrakeMs = now;
  speedNow -= BRAKE_STEP;
  if (speedNow < MIN_RUN_SPEED) {
    speedNow = STOP_SPEED;
  }
  drive(currentDir, speedNow);
}

void switchDirection(Direction targetDir) {
  currentDir = targetDir;
  speedNow = (targetDir == DIR_STOP) ? STOP_SPEED : CRUISE_SPEED;
  drive(currentDir, speedNow);
}

void updateMotion() {
  unsigned long now = millis();
  Direction targetDir = readTargetDirection();

  if (currentDir == targetDir) {
    return;
  }
  if (speedNow > STOP_SPEED) {
    brakeStep(now);
  } else {
    switchDirection(targetDir);
  }
}

void setup() {
  initPins();
  drive(DIR_STOP, STOP_SPEED);
}

void loop() {
  updateMotion();
}
