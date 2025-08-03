#include "AIP1640.h"

#define IIC_SCL 16
#define IIC_SDA 17

aip1640 display(IIC_SDA, IIC_SCL);

//unsigned char buffer[16] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

byte * buffer = (byte *) calloc(16, sizeof(byte));

bool bit = true;
float alfa = 0;

void setup() {
  Serial.begin(115200);
  display.begin();
  randomSeed(analogRead(0));
}

void loop() {
  //sinFill();
  rndFill();
  //serialFill();
  //rndRoll();
}

void serialFill() {
  uint8_t k = 0;
  char i;
  for (char l = display.Geometry::ROWS; l > 0; l--) {
    uint8_t m = 1;
    for (char y = 0; y < display.Geometry::COLUMNS; y++) {
      uint8_t q = 1;
      for (i = 0; i < l; i++) {
        display.display(q + k, y);
        q = q << 1;
        delay(160 / l);
      }
    }
    m = m << (i - 1);
    k = k + m;
  }
  display.displayClear();
}

void rndFill() {
  uint8_t first = random(0, display.Geometry::ROWS);
  uint8_t second = random(0, display.Geometry::COLUMNS);
  uint8_t inv = random(0, display.Geometry::COLUMNS * 10);
  uint8_t sum = 0;
  if (bit == true) buffer[second] = buffer[second] | (1 << first);
  if (bit == false) buffer[second] &= ~(1 << first);
  display.display(buffer);
  //if (inv > (display.Geometry::COLUMNS * 10 - 5)) display.invert(buffer);
  delay(50);
  for (char t = 0; t < display.Geometry::COLUMNS; t++) {
    if ((buffer[t] == 0xFF && bit == true) || (buffer[t] == 0x00 && bit == false)) sum = sum + 1;
  }
  display.setContrast(display.Geometry::ROWS - 1 - sum / 2);
  if (sum > (display.Geometry::COLUMNS - 3)) {
    bit = !bit;
  }
}

void rndRoll() {
  uint8_t first = random(0, display.Geometry::ROWS);
  uint8_t second = random(0, display.Geometry::COLUMNS);
  if (buffer[second] == 0xFF) buffer[second] = 0x00;
  buffer[second] = buffer[second] | (1 << first);
  display.display(buffer);
  delay(50);
}

void sinFill() {
  int tmp;
  tmp = sin(alfa) * 4;
  for (char s = 0; s < (display.Geometry::COLUMNS - 1); s++) {
   buffer[s] = buffer[s + 1];
  }
  if (tmp < 0) buffer[15] = 0x10 >> abs(tmp);
  if (tmp > 0) buffer[15] = 0x10 << abs(tmp);
  if (tmp == 0) buffer[15] = 0x10;
  alfa = alfa + acos(-1.0)/10;
  if (alfa > acos(-1.0) * 2) alfa = alfa - acos(-1.0) * 2;
  display.display(buffer);
  delay(100);
}

