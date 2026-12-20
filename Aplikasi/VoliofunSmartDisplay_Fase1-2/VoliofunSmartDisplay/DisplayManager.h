#pragma once
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>
#include "MessageParser.h"

class DisplayManager {
 public:
  bool setupDisplay();
  void updateDisplay(AppState& s, uint32_t now);
  void forceRedraw() { dirty = true; }
 private:
  Adafruit_SSD1306 oled{128, 64, &Wire, -1};
  uint32_t lastDrawMs = 0;
  bool dirty = true;

  void drawHome(const AppState& s, uint32_t now);
  void drawNotification(const AppState& s, uint32_t now);
  void drawNavigation(const AppState& s);
  void drawIncomingCall(const AppState& s, uint32_t now);
  void drawSystemStatus(const AppState& s, uint32_t now);
  void header(const char* title);
  void centered(const char* text, int y, int size);
};
