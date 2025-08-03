#include "AIP1640.h"

void aip1640::begin() {
  // Setup pins
  pinMode(status_.pinDin, OUTPUT);
  pinMode(status_.pinSclk, OUTPUT);
  digitalWrite(status_.pinSclk, LOW);
  digitalWrite(status_.pinDin, LOW);
  // Initialize controller
  displayClear();
  setContrast();
}

void aip1640::displayOn() {
  busSend(Commands::CMD_DISP_INIT | Commands::CMD_DISP_ON | status_.contrast);
  status_.state = true;
}

void aip1640::displayOff() {
  busSend(Commands::CMD_DISP_INIT | Commands::CMD_DISP_OFF);
  status_.state = false;
}

void aip1640::displayToggle() {
  status_.state ? displayOff() : displayOn();
}

void aip1640::display(uint8_t *dataBuffer,
                      uint8_t dataBytes,
                      uint8_t address) {
  //dataBytes = min(dataBytes, (Geometry::COLUMNS - address));
  if (dataBytes > (Geometry::COLUMNS - address)) dataBytes = (Geometry::COLUMNS - address);
  busSend(Commands::CMD_DATA_INIT | Commands::CMD_DATA_AUTO);
  busSend(Commands::CMD_ADDR_INIT | address, dataBuffer, dataBytes);
  displayOn();
}

void aip1640::display(uint8_t dataByte,
                      uint8_t address) {
  busSend(Commands::CMD_DATA_INIT | Commands::CMD_DATA_FIXED);
  busSend(Commands::CMD_ADDR_INIT | address, dataByte);
  displayOn();
}

void aip1640::displayFill(uint8_t dataByte) {
  busSend(Commands::CMD_DATA_INIT | Commands::CMD_DATA_AUTO);
  busSend(Commands::CMD_ADDR_INIT | Commands::CMD_ADDR_MIN,
          dataByte,
          Geometry::COLUMNS);
  displayOn();
}

void aip1640::displayClear() {
  displayFill(0x00);
}

void aip1640::bufClear(uint8_t *dataBuffer) {
  for (char c = 0; c < Geometry::COLUMNS; c++) {
    dataBuffer[c] = 0x00;
  }
}

void aip1640::invert(uint8_t *dataBuffer) {
  for (char i = 0; i < Geometry::COLUMNS; i++) {
    dataBuffer[i] = ~dataBuffer[i];
  }
  display(dataBuffer);
}

void aip1640::setContrast(uint8_t contrast) {
  status_.contrast = contrast & getContrastMax();
  displayOn();
}

void aip1640::setContrastMin() {
  return setContrast(getContrastMin());
}

void aip1640::setContrastMax() {
  return setContrast(getContrastMax());
}

bool aip1640::isDisplayOn() {
  return status_.state;
}

bool aip1640::isDisplayOff() {
  return !isDisplayOn();
}

uint8_t aip1640::getContrast() {
  return status_.contrast;
}

uint8_t aip1640::getContrastMax() {
  return 7;
}

uint8_t aip1640::getContrastMin() {
  return 0;
}

void aip1640::pinWrite(uint8_t pin, byte value) {
  digitalWrite(pin, value);
  delayMicroseconds(Timing::TIMING_RELAX);
}

void aip1640::beginTransmission() {
  pinWrite(status_.pinSclk, LOW);
  pinWrite(status_.pinDin, HIGH);
  pinWrite(status_.pinSclk, HIGH);
  pinWrite(status_.pinDin, LOW);
}

void aip1640::endTransmission() {
  pinWrite(status_.pinSclk, LOW);
  pinWrite(status_.pinDin, LOW);
  pinWrite(status_.pinSclk, HIGH);
  pinWrite(status_.pinDin, HIGH);
}

void aip1640::busWrite(uint8_t data) {
  // For active rising edge of clock pulse
  // pinWrite(status_.pinSclk, LOW);
  // shiftOut(status_.pinDin, status_.pinSclk, LSBFIRST, data);

  // Bit by bit with delays
  for (uint8_t i = 0; i < Geometry::ROWS; i++) {
    pinWrite(status_.pinSclk, LOW);
    pinWrite(status_.pinDin, data & 0x01);
    pinWrite(status_.pinSclk, HIGH);
    data >>= 1;
  }
}

void aip1640::busSend(uint8_t command) {
  beginTransmission();
  busWrite(command);
  endTransmission();
}

void aip1640::busSend(uint8_t command, uint8_t data) {
  beginTransmission();
  // Send one command byte
  busWrite(command);
  // Send one data byte
  busWrite(data);
  endTransmission();
}

void aip1640::busSend(uint8_t command, uint8_t *buffer, uint8_t bufferLen) {
  beginTransmission();
  busWrite(command);
  for (uint8_t bufferIndex = 0; bufferIndex < bufferLen; bufferIndex++) {
    busWrite(*buffer++);
  }
  endTransmission();
}

void aip1640::busSend(uint8_t command, uint8_t data, uint8_t length) {
  beginTransmission();
  busWrite(command);
  for (uint8_t i = 0; i < length; i++) {
    busWrite(data);
  }
  endTransmission();
}