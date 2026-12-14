#include <AFMotor.h>

const int PIN_DIR  = 2;
const int PIN_STOP = A0;

const int MOTOR_FL_CHANNEL = 1;
const int MOTOR_RL_CHANNEL = 2;
const int MOTOR_RR_CHANNEL = 3;
const int MOTOR_FR_CHANNEL = 4;

const int STOP_SPEED   = 0;
const int CRUISE_SPEED = 110;
const unsigned long LOOP_DELAY_MS = 200;

AF_DCMotor motorFL(MOTOR_FL_CHANNEL, MOTOR12_1KHZ);
AF_DCMotor motorRL(MOTOR_RL_CHANNEL, MOTOR12_1KHZ);
AF_DCMotor motorRR(MOTOR_RR_CHANNEL, MOTOR34_1KHZ);
AF_DCMotor motorFR(MOTOR_FR_CHANNEL, MOTOR34_1KHZ);

void initPins() {
  pinMode(PIN_DIR, INPUT);
  pinMode(PIN_STOP, INPUT);
}

void runMotors(int speedValue, uint8_t command) {
  motorFL.setSpeed(speedValue);
  motorRL.setSpeed(speedValue);
  motorRR.setSpeed(speedValue);
  motorFR.setSpeed(speedValue);

  motorFL.run(command);
  motorRL.run(command);
  motorRR.run(command);
  motorFR.run(command);
}

void updateMovement() {
  if (digitalRead(PIN_STOP) == HIGH) {
    runMotors(STOP_SPEED, RELEASE);
  } else if (digitalRead(PIN_DIR) == HIGH) {
    runMotors(CRUISE_SPEED, FORWARD);
  } else {
    runMotors(CRUISE_SPEED, BACKWARD);
  }
}

void setup() {
  initPins();
  runMotors(STOP_SPEED, RELEASE);
}

void loop() {
  updateMovement();
  delay(LOOP_DELAY_MS);
}
