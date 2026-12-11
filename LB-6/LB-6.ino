#include <Servo.h>

Servo myServo;

const int SERVO_PIN = 10;
const int DEMUX_COUNT = 8;
const int DEMUX_PINS[DEMUX_COUNT] = {2, 3, 4, 5, 6, 7, 8, 9};
const int ACTIVE_STATE = LOW;

const int MIN_ANGLE = 0;
const int MAX_ANGLE = 180;
const int MIN_POSITION = 0;
const int MAX_POSITION = 7;
const int INVALID_POSITION = -1;

const unsigned long SERIAL_BAUD_RATE = 9600;
const unsigned long LOOP_DELAY_MS = 20;

int lastPosition = INVALID_POSITION;

void initPins() {
  for (int i = 0; i < DEMUX_COUNT; i++) {
    pinMode(DEMUX_PINS[i], INPUT);
  }
}

int readDemuxPosition() {
  for (int i = 0; i < DEMUX_COUNT; i++) {
    if (digitalRead(DEMUX_PINS[i]) == ACTIVE_STATE) {
      return i;
    }
  }
  return INVALID_POSITION;
}

int calculateServoAngle(int position) {
  int stepCount = MAX_POSITION - MIN_POSITION;
  float stepAngle = (float)(MAX_ANGLE - MIN_ANGLE) / stepCount;
  return round(stepAngle * (position - MIN_POSITION) + MIN_ANGLE);
}

void setServoPosition(int position) {
  if (position < MIN_POSITION || position > MAX_POSITION) {
    return;
  }

  int angle = calculateServoAngle(position);
  myServo.write(angle);
}

void printPositionStatus(int position, int angle) {
  Serial.print("Position: ");
  Serial.print(position);
  Serial.print(" | Angle: ");
  Serial.println(angle);
}

void setup() {
  Serial.begin(SERIAL_BAUD_RATE);
  initPins();
  myServo.attach(SERVO_PIN);
}

void loop() {
  int position = readDemuxPosition();

  if (position != INVALID_POSITION && position != lastPosition) {
    lastPosition = position;
    int angle = calculateServoAngle(position);
    setServoPosition(position);
    printPositionStatus(position, angle);
  }

  delay(LOOP_DELAY_MS);
}
