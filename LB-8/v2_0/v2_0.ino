#include <AFMotor.h>

const int PIN_DIR        = 2;
const int PIN_STOP       = A0;
const int PIN_NOISE_SEED = A4;

const int MOTOR_FL_CHANNEL = 1;
const int MOTOR_RL_CHANNEL = 2;
const int MOTOR_RR_CHANNEL = 3;
const int MOTOR_FR_CHANNEL = 4;

const int STOP_SPEED      = 0;
const int MIN_RUN_SPEED   = 55;
const int CRUISE_SPEED    = 110;
const int STRAFE_SPEED    = 170;
const int BRAKE_STEP      = 20;

const int RANDOM_MIN        = 0;
const int RANDOM_CHOICES    = 2;
const int STRAFE_UP_CHOICE  = 0;

const unsigned long TIMER_RESET       = 0;
const unsigned long BRAKE_INTERVAL_MS = 10;
const unsigned long STUCK_TIME_MS     = 3000;
const unsigned long STRAFE_TIME_MS    = 1500;

AF_DCMotor motorFL(MOTOR_FL_CHANNEL, MOTOR12_1KHZ);
AF_DCMotor motorRL(MOTOR_RL_CHANNEL, MOTOR12_1KHZ);
AF_DCMotor motorRR(MOTOR_RR_CHANNEL, MOTOR34_1KHZ);
AF_DCMotor motorFR(MOTOR_FR_CHANNEL, MOTOR34_1KHZ);

enum Direction {
  DIR_STOP,
  DIR_FORWARD,
  DIR_BACKWARD,
  DIR_STRAFE_UP,
  DIR_STRAFE_DOWN
};

Direction currentDir = DIR_STOP;
int speedNow = STOP_SPEED;
unsigned long lastBrakeMs = TIMER_RESET;
unsigned long stuckSince  = TIMER_RESET;
unsigned long strafeStart = TIMER_RESET;

void initPins() {
  pinMode(PIN_DIR, INPUT);
  pinMode(PIN_STOP, INPUT);
  randomSeed(analogRead(PIN_NOISE_SEED));
}

void setAllSpeeds(int speedValue) {
  motorFL.setSpeed(speedValue);
  motorRL.setSpeed(speedValue);
  motorRR.setSpeed(speedValue);
  motorFR.setSpeed(speedValue);
}

void drive(Direction dir, int speedValue) {
  setAllSpeeds(speedValue);

  if (dir == DIR_FORWARD) {
    motorFL.run(FORWARD);  motorRL.run(FORWARD);
    motorRR.run(FORWARD);  motorFR.run(FORWARD);
  } else if (dir == DIR_BACKWARD) {
    motorFL.run(BACKWARD); motorRL.run(BACKWARD);
    motorRR.run(BACKWARD); motorFR.run(BACKWARD);
  } else if (dir == DIR_STRAFE_UP) {
    motorFL.run(BACKWARD); motorRL.run(FORWARD);
    motorRR.run(BACKWARD); motorFR.run(FORWARD);
  } else if (dir == DIR_STRAFE_DOWN) {
    motorFL.run(FORWARD);  motorRL.run(BACKWARD);
    motorRR.run(FORWARD);  motorFR.run(BACKWARD);
  } else {
    motorFL.run(RELEASE);  motorRL.run(RELEASE);
    motorRR.run(RELEASE);  motorFR.run(RELEASE);
  }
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

bool handleActiveStrafe(unsigned long now) {
  if (strafeStart == TIMER_RESET) {
    return false;
  }
  if (now - strafeStart >= STRAFE_TIME_MS) {
    strafeStart = TIMER_RESET;
    currentDir = DIR_STOP;
    speedNow = STOP_SPEED;
    drive(DIR_STOP, STOP_SPEED);
  }
  return true;
}

bool handleStuckTimeout(Direction targetDir, unsigned long now) {
  if (targetDir != DIR_STOP) {
    stuckSince = TIMER_RESET;
    return false;
  }
  if (stuckSince == TIMER_RESET) {
    stuckSince = now;
  }
  if (now - stuckSince < STUCK_TIME_MS) {
    return false;
  }

  currentDir = (random(RANDOM_MIN, RANDOM_CHOICES) == STRAFE_UP_CHOICE)
    ? DIR_STRAFE_UP
    : DIR_STRAFE_DOWN;
  speedNow = STRAFE_SPEED;
  strafeStart = now;
  stuckSince = TIMER_RESET;
  drive(currentDir, speedNow);
  return true;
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

void updateRobot() {
  unsigned long now = millis();
  if (handleActiveStrafe(now)) {
    return;
  }

  Direction targetDir = readTargetDirection();
  if (handleStuckTimeout(targetDir, now)) {
    return;
  }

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
  updateRobot();
}
