const int latchPin = 3;
const int clockPin = 4;
const int dataPin  = 2;

const int CENTER_COL = 3;
const int CENTER_ROW = 3;

const int STEP_DELAY = 120;

void shiftOutManual(byte value)
{
  for (int i = 7; i >= 0; --i)
  {
    digitalWrite(dataPin, (value >> i) & 1);
    digitalWrite(clockPin, HIGH);
    digitalWrite(clockPin, LOW);
  }
}

void writeColumnsAndRows(byte colsMask, byte rowsMask)
{
  digitalWrite(latchPin, LOW);

  shiftOutManual(rowsMask); 
  shiftOutManual(colsMask); 

  digitalWrite(latchPin, HIGH);
}

void PinInits()
{
  pinMode(latchPin, OUTPUT);
  pinMode(clockPin, OUTPUT);
  pinMode(dataPin,  OUTPUT);
}

void clearMatrix()
{
  writeColumnsAndRows(0xFF, 0x00);
}

void showPixel(int col, int row)
{
  byte colMask = ~(1 << col);
  byte rowMask = (1 << row);
  writeColumnsAndRows(colMask, rowMask);
}

void scanColumn(int col)
{
  for (int r = 0; r < 8; ++r)
  {
    showPixel(col, r);
    delay(STEP_DELAY);
  }
}

void scanRow(int row)
{
  for (int c = 0; c < 8; ++c)
  {
    showPixel(c, row);
    delay(STEP_DELAY);
  }
}

void setup()
{
  PinInits();
  clearMatrix();
}

void loop()
{
  scanColumn(CENTER_COL);
  scanRow(CENTER_ROW);
}
