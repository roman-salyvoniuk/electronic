#include <AFMotor.h>

const int PIN_DIR  = 2;
const int PIN_STOP = A0;
const int SPEED    = 110;

AF_DCMotor m1(1, MOTOR12_1KHZ);
AF_DCMotor m2(2, MOTOR12_1KHZ);
AF_DCMotor m3(3, MOTOR34_1KHZ);
AF_DCMotor m4(4, MOTOR34_1KHZ);

void runMotors(int s, uint8_t cmd) {
  m1.setSpeed(s);
  m2.setSpeed(s);
  m3.setSpeed(s);
  m4.setSpeed(s);

  m1.run(cmd);
  m2.run(cmd);
  m3.run(cmd);
  m4.run(cmd);
}

void setup() {
  pinMode(PIN_DIR, INPUT);
  pinMode(PIN_STOP, INPUT);
  runMotors(0, RELEASE);
}

void loop() {
  if (digitalRead(PIN_STOP) == HIGH) {
    runMotors(0, RELEASE);
  } else if (digitalRead(PIN_DIR) == HIGH) {
    runMotors(SPEED, FORWARD);
  } else {
    runMotors(SPEED, BACKWARD);
  }

  delay(200);
}
