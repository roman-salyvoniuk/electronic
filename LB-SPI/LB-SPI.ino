#include <SPI.h>
#include <LiquidCrystal.h>

const int SPI_CS_PIN = 10;

const int LCD_RS_PIN = 7;
const int LCD_EN_PIN = 6;
const int LCD_D4_PIN = 5;
const int LCD_D5_PIN = 4;
const int LCD_D6_PIN = 3;
const int LCD_D7_PIN = 2;

const int LCD_COLS = 16;
const int LCD_ROWS = 2;

const byte MCP_WRITE_WIPER0_CMD = 0x00;

const int MIN_WIPER = 0;
const int MAX_WIPER = 127;
const int WIPER_STEP = 4;

const unsigned long SPI_FREQ_100KHZ = 100000UL;
const unsigned long SPI_FREQ_1MHZ = 1000000UL;
const unsigned long SPI_FREQ_4MHZ = 4000000UL;

const unsigned long SERIAL_BAUD_RATE = 9600UL;
const unsigned long SERIAL_TIMEOUT_MS = 50UL;
const unsigned long STEP_INTERVAL_MS = 250UL;

LiquidCrystal lcd(LCD_RS_PIN, LCD_EN_PIN, LCD_D4_PIN, LCD_D5_PIN, LCD_D6_PIN, LCD_D7_PIN);

unsigned long currentSpiFreq = SPI_FREQ_1MHZ;
uint8_t currentSpiMode = SPI_MODE0;
int currentSpiModeIndex = 0;

int wiperValue = MIN_WIPER;
int sweepDirection = 1;
bool autoSweep = true;
unsigned long lastStepTime = 0;

void initSpi() {
  pinMode(SPI_CS_PIN, OUTPUT);
  digitalWrite(SPI_CS_PIN, HIGH);
  SPI.begin();
}

void initLcd() {
  lcd.begin(LCD_COLS, LCD_ROWS);
  lcd.clear();
}

void writePotWiper(byte value) {
  SPI.beginTransaction(SPISettings(currentSpiFreq, MSBFIRST, currentSpiMode));
  digitalWrite(SPI_CS_PIN, LOW);
  SPI.transfer(MCP_WRITE_WIPER0_CMD);
  SPI.transfer(value);
  digitalWrite(SPI_CS_PIN, HIGH);
  SPI.endTransaction();
}

const char* formatFreqLabel(unsigned long freqHz) {
  if (freqHz == SPI_FREQ_100KHZ) {
    return "100kHz";
  }
  if (freqHz == SPI_FREQ_4MHZ) {
    return "4MHz  ";
  }
  return "1MHz  ";
}

void printByteBinary(byte value) {
  for (int bit = 7; bit >= 0; bit--) {
    Serial.print((value >> bit) & 0x01);
  }
}

void printSpiPacket(byte value) {
  Serial.print("CMD=0x00 (00000000) DATA=0x");
  if (value < 0x10) {
    Serial.print("0");
  }
  Serial.print(value, HEX);
  Serial.print(" (");
  printByteBinary(value);
  Serial.print(") | Mode=");
  Serial.print(currentSpiModeIndex);
  Serial.print(" | Freq=");
  Serial.print(currentSpiFreq);
  Serial.println(" Hz");
}

void updateLcdStatus(byte value) {
  lcd.setCursor(0, 0);
  lcd.print("SPI M");
  lcd.print(currentSpiModeIndex);
  lcd.print(" ");
  lcd.print(formatFreqLabel(currentSpiFreq));
  lcd.print("   ");

  lcd.setCursor(0, 1);
  lcd.print("W:");
  if (value < 100) {
    lcd.print(" ");
  }
  if (value < 10) {
    lcd.print(" ");
  }
  lcd.print(value);
  lcd.print(" 0x");
  if (value < 0x10) {
    lcd.print("0");
  }
  lcd.print(value, HEX);
  lcd.print("     ");
}

void applyWiperValue(byte value) {
  writePotWiper(value);
  updateLcdStatus(value);
  printSpiPacket(value);
}

void setSpiModeByIndex(int modeIndex) {
  currentSpiModeIndex = constrain(modeIndex, 0, 3);
  if (currentSpiModeIndex == 0) {
    currentSpiMode = SPI_MODE0;
  } else if (currentSpiModeIndex == 1) {
    currentSpiMode = SPI_MODE1;
  } else if (currentSpiModeIndex == 2) {
    currentSpiMode = SPI_MODE2;
  } else {
    currentSpiMode = SPI_MODE3;
  }
  applyWiperValue((byte)wiperValue);
}

void setSpiFreqByPreset(int preset) {
  if (preset == 1) {
    currentSpiFreq = SPI_FREQ_100KHZ;
  } else if (preset == 2) {
    currentSpiFreq = SPI_FREQ_1MHZ;
  } else if (preset == 3) {
    currentSpiFreq = SPI_FREQ_4MHZ;
  }
  applyWiperValue((byte)wiperValue);
}

void handleSerialCommands() {
  if (Serial.available() == 0) {
    return;
  }

  char cmd = Serial.read();
  if (cmd == 'f' || cmd == 'F') {
    setSpiFreqByPreset(Serial.parseInt());
  } else if (cmd == 'm' || cmd == 'M') {
    setSpiModeByIndex(Serial.parseInt());
  } else if (cmd == 'v' || cmd == 'V') {
    autoSweep = false;
    wiperValue = constrain(Serial.parseInt(), 0, 255);
    applyWiperValue((byte)wiperValue);
  } else if (cmd == 'a' || cmd == 'A') {
    autoSweep = !autoSweep;
    Serial.print("AutoSweep=");
    Serial.println(autoSweep ? "ON" : "OFF");
  } else if (cmd == 's' || cmd == 'S') {
    applyWiperValue((byte)wiperValue);
  }
}

void updateContrastSweep() {
  if (!autoSweep) {
    return;
  }

  unsigned long now = millis();
  if (now - lastStepTime < STEP_INTERVAL_MS) {
    return;
  }
  lastStepTime = now;

  wiperValue += sweepDirection * WIPER_STEP;
  if (wiperValue >= MAX_WIPER) {
    wiperValue = MAX_WIPER;
    sweepDirection = -1;
  } else if (wiperValue <= MIN_WIPER) {
    wiperValue = MIN_WIPER;
    sweepDirection = 1;
  }

  applyWiperValue((byte)wiperValue);
}

void setup() {
  Serial.begin(SERIAL_BAUD_RATE);
  Serial.setTimeout(SERIAL_TIMEOUT_MS);
  initSpi();
  initLcd();
  applyWiperValue((byte)wiperValue);
}

void loop() {
  handleSerialCommands();
  updateContrastSweep();
}
