
#ifndef AIP1640_H
#define AIP1640_H

#if defined(__AVR__)
#include <Arduino.h>
#include <inttypes.h>
#elif defined(ESP8266) || defined(ESP32)
#include <Arduino.h>
#elif defined(PARTICLE)
#include <Particle.h>
#endif

class aip1640 {
public:
  enum Geometry : uint8_t {
    // Hardware implemented rows of leds (data byte)
    ROWS = 8,
    // Hardware implemented columns of leds
    COLUMNS = 16,
  };

  aip1640(uint8_t pinDin, uint8_t pinSclk) {
    status_.pinSclk = pinSclk;
    status_.pinDin = pinDin;
  }
  void begin();
  void displayOn();
  void displayOff();
  void displayToggle();
  void display(uint8_t *dataBuffer,
               uint8_t dataBytes = Geometry::COLUMNS,
               uint8_t address = Commands::CMD_ADDR_MIN);

  void display(uint8_t dataByte,
               uint8_t address = Commands::CMD_ADDR_MIN);

  void displayFill(uint8_t dataByte);
  void displayClear();
  void bufClear(uint8_t *dataBuffer);
  void invert(uint8_t *dataBuffer);
  void setContrast(uint8_t contrast = 3);
  void setContrastMin();
  void setContrastMax();


  bool isDisplayOn();
  bool isDisplayOff();
  uint8_t getContrast();
  uint8_t getContrastMax();
  uint8_t getContrastMin();

private:
  enum Commands : uint8_t {
    // Data command setting (0x40) - upper nibble
    CMD_DATA_INIT = 0b01000000,
    /* Lower nibbles */
    // Address automatically added 1 (0x0) OR-ed with data command setting
    // equal to Universal mode
    CMD_DATA_AUTO = 0b0000,
    // Fixed address (0x4) OR-ed with data command setting
    CMD_DATA_FIXED = 0b0100,
    // Test mode (0x8) OR-ed with data command setting
    CMD_DATA_TEST = 0b1000,

    // Address command setting (0xC0) - upper nibble
    CMD_ADDR_INIT = 0b11000000,
    /* Lower nibbles*/
    // Minimal start or fixed adddress (0x0) OR-ed with address command setting
    CMD_ADDR_MIN = 0b0000,
    // Maximal start or fixed adddress (0xF) OR-ed with address command setting
    CMD_ADDR_MAX = 0b1111,

    // Display control command setting (0x80) - upper nibble
    CMD_DISP_INIT = 0b10000000,
    /* Lower nibbles*/
    // Display OFF (0x0) OR-ed with display control command setting
    CMD_DISP_OFF = 0b0000,
    // Display ON (0x8) OR-ed with display control command setting
    // and OR-ed by contrast 0x0 ~ 0x7
    CMD_DISP_ON = 0b1000,
    // Minimal display contrast (0x0) OR-ed with display control command ON
    CMD_DISP_MIN = 0b000,
    // Maximal display contrast (0x7) OR-ed with display control command ON
    CMD_DISP_MAX = 0b111,
  };
  enum Timing : uint16_t {
    // MCU relaxing delay in microseconds after pin change
    TIMING_RELAX = 3,
  };
  // Microcontroller status features
  struct Status {
    // Number of serial clock pin
    uint8_t pinSclk;
    // Number of data input pin
    uint8_t pinDin;
    // Current contrast level
    uint8_t contrast;
    // Current display ON/OFF state
    bool state = true;
  } status_;
  // Write to pin with delay
  void pinWrite(uint8_t pin, byte value);
  // Start condition - pull down DIN from HIGH to LOW while SCLK is HIGH
  void beginTransmission();
  // Stop condition - pull up DIN from LOW to HIGH while SCLK is HIGH
  void endTransmission();
  // Write byte to the bus
  void busWrite(uint8_t data);
  // Send sole command
  void busSend(uint8_t command);
  // Send data at fixed address
  void busSend(uint8_t command, uint8_t data);
  // Send byte stream at auto-increment addressing
  void busSend(uint8_t command, uint8_t *buffer, uint8_t bufferLen);
  // Send a byte as a byte stream at auto-increment addressing
  void busSend(uint8_t command, uint8_t data, uint8_t length);
};
#endif
