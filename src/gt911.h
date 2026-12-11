// Minimaler GT911-Touchtreiber (I2C, Polling, ohne INT/RST-Pin)
#pragma once

#include <Arduino.h>
#include <Wire.h>

class GT911 {
 public:
  // Sucht den Controller auf 0x5D und 0x14. Gibt true zurück, wenn er antwortet.
  bool begin(int sda, int scl, uint32_t freq = 400000);

  // Liest den ersten Touchpunkt. true = Finger liegt auf, x/y in Panel-Koordinaten.
  bool read(uint16_t &x, uint16_t &y);

  uint8_t address() const { return _addr; }
  // Produkt-ID aus Register 0x8140 (z. B. "911")
  const char *productId() const { return _pid; }

 private:
  bool readReg(uint16_t reg, uint8_t *buf, size_t len);
  bool writeReg(uint16_t reg, uint8_t val);

  uint8_t _addr = 0;
  char _pid[5] = {0};
};
