#include "gt911.h"

static const uint16_t REG_PRODUCT_ID = 0x8140;
static const uint16_t REG_STATUS = 0x814E;
static const uint16_t REG_POINT1 = 0x814F;

bool GT911::begin(int sda, int scl, uint32_t freq) {
  Wire.begin(sda, scl, freq);
  const uint8_t candidates[] = {0x5D, 0x14};
  for (uint8_t a : candidates) {
    Wire.beginTransmission(a);
    if (Wire.endTransmission() == 0) {
      _addr = a;
      uint8_t pid[4] = {0};
      if (readReg(REG_PRODUCT_ID, pid, 4)) {
        memcpy(_pid, pid, 4);
        _pid[4] = 0;
      }
      return true;
    }
  }
  return false;
}

bool GT911::read(uint16_t &x, uint16_t &y) {
  if (!_addr) return false;
  uint8_t status = 0;
  if (!readReg(REG_STATUS, &status, 1)) return false;

  // Bit 7: Puffer gültig, Bits 0-3: Anzahl Punkte
  if (!(status & 0x80)) return false;
  uint8_t points = status & 0x0F;
  bool touched = false;
  if (points > 0 && points <= 5) {
    uint8_t p[7];
    // p[0] = Track-ID, p[1..2] = X, p[3..4] = Y, p[5..6] = Größe
    if (readReg(REG_POINT1, p, sizeof(p))) {
      x = p[1] | (p[2] << 8);
      y = p[3] | (p[4] << 8);
      touched = true;
    }
  }
  // Statusregister zurücksetzen, sonst liefert der GT911 keine neuen Daten
  writeReg(REG_STATUS, 0);
  return touched;
}

bool GT911::readReg(uint16_t reg, uint8_t *buf, size_t len) {
  Wire.beginTransmission(_addr);
  Wire.write(reg >> 8);
  Wire.write(reg & 0xFF);
  if (Wire.endTransmission(false) != 0) return false;
  size_t got = Wire.requestFrom((int)_addr, (int)len);
  if (got != len) return false;
  for (size_t i = 0; i < len; i++) buf[i] = Wire.read();
  return true;
}

bool GT911::writeReg(uint16_t reg, uint8_t val) {
  Wire.beginTransmission(_addr);
  Wire.write(reg >> 8);
  Wire.write(reg & 0xFF);
  Wire.write(val);
  return Wire.endTransmission() == 0;
}
