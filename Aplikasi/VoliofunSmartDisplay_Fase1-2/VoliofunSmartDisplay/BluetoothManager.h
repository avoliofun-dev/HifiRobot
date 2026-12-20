#pragma once
#include <Arduino.h>
#include <BluetoothSerial.h>

constexpr size_t LINE_MAX_LEN = 768;

// Buffer satu baris; baris terlalu panjang atau terputus dibuang.
class LineBuffer {
 public:
  const char* read(Stream& in, uint32_t now);
  void reset() { len = 0; overflow = false; }
 private:
  char buf[LINE_MAX_LEN];
  size_t len = 0;
  bool overflow = false;
  uint32_t lastByteMs = 0;
};

class BluetoothManager {
 public:
  bool setupBluetooth(const char* name);
  bool connected() { return serial.hasClient(); }
  const char* readLine(uint32_t now) { return line.read(serial, now); }
  void reply(const char* error);
  void resetBuffer() { line.reset(); }
 private:
  BluetoothSerial serial;
  LineBuffer line;
};
