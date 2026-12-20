#include "BluetoothManager.h"

const char* LineBuffer::read(Stream& in, uint32_t now) {
  if ((len || overflow) && now - lastByteMs > 3000) reset();
  while (in.available()) {
    char c = (char)in.read();
    lastByteMs = now;
    if (c == '\n') {
      bool ok = !overflow && len > 0;
      buf[len] = '\0';
      reset();
      if (ok) return buf;
    } else if (c != '\r') {
      if (len < LINE_MAX_LEN - 1) buf[len++] = c;
      else overflow = true;
    }
  }
  return nullptr;
}

bool BluetoothManager::setupBluetooth(const char* name) {
  return serial.begin(name);
}

void BluetoothManager::reply(const char* error) {
  if (!connected()) return;
  if (error) serial.printf("{\"ok\":false,\"error\":\"%s\"}\n", error);
  else serial.println("{\"ok\":true}");
}
