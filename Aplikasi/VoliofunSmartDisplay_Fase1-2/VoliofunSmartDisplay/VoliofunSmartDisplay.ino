// VOLIOFUN Smart Display V1.0 - ESP32 DevKit V1 + SSD1306 128x64
#include "BluetoothManager.h"
#include "DisplayManager.h"
#include "MessageParser.h"

constexpr uint8_t BUTTON_PIN = 0;          // tombol BOOT bawaan
constexpr uint32_t PHONE_TIMEOUT_MS = 90000;

BluetoothManager bluetooth;
DisplayManager screen;
AppState state;
LineBuffer usbLine;                        // uji lewat Serial Monitor
uint32_t lastRxMs = 0, lastButtonMs = 0;
bool lastButton = HIGH;

const char* handleLine(const char* line, uint32_t now) {
  const char* error = parseMessage(line, state, now);
  if (!error) screen.forceRedraw();
  Serial.println(error ? error : "OK");
  return error;
}

void processBluetoothData(uint32_t now) {
  bool connected = bluetooth.connected();
  if (connected != state.btConnected) {
    state.btConnected = connected;
    bluetooth.resetBuffer();
    lastRxMs = now;
    if (!connected) {                      // hapus data pribadi saat putus
      state.clearContent();
      state.battery = -1;
    }
    screen.forceRedraw();
  }
  if (const char* line = bluetooth.readLine(now)) {
    lastRxMs = now;
    bluetooth.reply(handleLine(line, now));
  }
  if (const char* line = usbLine.read(Serial, now)) handleLine(line, now);
  state.phoneStale = connected && now - lastRxMs > PHONE_TIMEOUT_MS;
}

void handleButton(uint32_t now) {
  bool button = digitalRead(BUTTON_PIN);
  if (button != lastButton && now - lastButtonMs > 50) {
    lastButton = button;
    lastButtonMs = now;
    if (button == LOW) {
      state.statusActive = !state.statusActive;
      state.statusMs = now;
      state.unread = false;
      screen.forceRedraw();
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  if (!screen.setupDisplay()) {
    Serial.println("OLED gagal: cek wiring / alamat I2C");
    while (true) delay(1000);
  }
  if (!bluetooth.setupBluetooth("VOLIOFUN_DISPLAY")) Serial.println("Bluetooth gagal");
}

void loop() {
  uint32_t now = millis();
  processBluetoothData(now);
  handleButton(now);
  screen.updateDisplay(state, now);
  delay(5);
}
