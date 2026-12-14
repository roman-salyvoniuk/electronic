#include <Adafruit_NeoPixel.h>

const int RGB_PIN = 3;
const int NUM_PIXELS = 4;
const int RGB_BRIGHTNESS = 80;

const int MIN_COLOR = 0;
const int MAX_COLOR = 255;

const unsigned long SERIAL_BAUD_RATE = 9600;
const unsigned long SERIAL_TIMEOUT_MS = 25;

Adafruit_NeoPixel rgbDisplay(NUM_PIXELS, RGB_PIN, NEO_GRB + NEO_KHZ800);

void setMatrixColor(int red, int green, int blue) {
  int r = constrain(red, MIN_COLOR, MAX_COLOR);
  int g = constrain(green, MIN_COLOR, MAX_COLOR);
  int b = constrain(blue, MIN_COLOR, MAX_COLOR);

  for (int i = 0; i < NUM_PIXELS; i++) {
    rgbDisplay.setPixelColor(i, r, g, b);
  }
  rgbDisplay.show();
}

void initRgbMatrix() {
  rgbDisplay.begin();
  rgbDisplay.setBrightness(RGB_BRIGHTNESS);
  setMatrixColor(MIN_COLOR, MIN_COLOR, MIN_COLOR);
}

void clearNonDigitBytes() {
  while (Serial.available() > 0 && !isDigit(Serial.peek())) {
    Serial.read();
  }
}

bool readColorFromUart(int& red, int& green, int& blue) {
  clearNonDigitBytes();
  if (Serial.available() == 0) {
    return false;
  }

  red = Serial.parseInt();
  green = Serial.parseInt();
  blue = Serial.parseInt();
  clearNonDigitBytes();
  return true;
}

void initSerial() {
  Serial.begin(SERIAL_BAUD_RATE);
  Serial.setTimeout(SERIAL_TIMEOUT_MS);
}

void updateColorFromUart() {
  int red = MIN_COLOR;
  int green = MIN_COLOR;
  int blue = MIN_COLOR;

  if (readColorFromUart(red, green, blue)) {
    setMatrixColor(red, green, blue);
  }
}

void setup() {
  initSerial();
  initRgbMatrix();
}

void loop() {
  updateColorFromUart();
}
