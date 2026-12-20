#include "MessageParser.h"
#include <ArduinoJson.h>

// UTF-8 -> ASCII (font OLED bawaan tidak mendukung emoji). Dipotong sesuai ukuran.
static void copyText(char* dst, size_t size, const char* src) {
  size_t n = 0;
  const uint8_t* p = (const uint8_t*)(src ? src : "");
  while (*p && n < size - 1) {
    if (*p < 0x80) {
      dst[n++] = (*p < 32) ? ' ' : (char)*p;
      p++;
    } else if (p[0] == 0xE2 && p[1] == 0x80 && (p[2] == 0x98 || p[2] == 0x99)) {
      dst[n++] = '\''; p += 3;
    } else if (p[0] == 0xE2 && p[1] == 0x80 && (p[2] == 0x9C || p[2] == 0x9D)) {
      dst[n++] = '"'; p += 3;
    } else {
      dst[n++] = '?'; p++;
      while ((*p & 0xC0) == 0x80) p++;
    }
  }
  dst[n] = '\0';
}
#define COPY(field, key) copyText(s.field, sizeof(s.field), doc[key] | "")

const char* parseMessage(const char* line, AppState& s, uint32_t now) {
  JsonDocument doc;
  if (deserializeJson(doc, line)) return "json";
  const char* type = doc["type"] | "";

  if (!strcmp(type, "notification")) {
    if (!doc["sender"].is<const char*>() && !doc["message"].is<const char*>()) return "isi_kosong";
    COPY(app, "app"); COPY(sender, "sender"); COPY(message, "message");
    s.notifActive = s.unread = true;
    s.notifMs = now;
  } else if (!strcmp(type, "navigation")) {
    const char* d = doc["direction"] | "";
    if (strcmp(d, "LEFT") && strcmp(d, "RIGHT") && strcmp(d, "STRAIGHT") && strcmp(d, "UTURN"))
      return "arah";
    COPY(direction, "direction"); COPY(distance, "distance"); COPY(eta, "eta");
    s.navActive = true;
    s.navMs = now;
  } else if (!strcmp(type, "navigation_end")) {
    s.navActive = false;
  } else if (!strcmp(type, "call")) {
    COPY(caller, "caller"); COPY(number, "number");
    copyText(s.callStatus, sizeof(s.callStatus), doc["status"] | "Panggilan masuk");
    s.callActive = true;
    s.callMs = now;
  } else if (!strcmp(type, "call_end")) {
    s.callActive = false;
  } else if (!strcmp(type, "battery")) {
    int level = doc["level"] | -1;
    if (level < 0 || level > 100) return "level";
    s.battery = level;
  } else if (!strcmp(type, "time")) {
    int h = doc["hour"] | -1, m = doc["minute"] | -1, sec = doc["second"] | 0;
    if (h < 0 || h > 23 || m < 0 || m > 59 || sec < 0 || sec > 59) return "waktu";
    s.timeBaseSec = h * 3600UL + m * 60UL + sec;
    s.timeSyncMs = now;
    s.timeValid = true;
  } else if (!strcmp(type, "status")) {
    s.statusActive = true;
    s.statusMs = now;
  } else if (!strcmp(type, "home")) {
    s.clearContent();
  } else {
    return "type";
  }
  return nullptr;
}
