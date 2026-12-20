#pragma once
#include <Arduino.h>

struct AppState {
  bool btConnected = false, phoneStale = false;
  int battery = -1;                       // -1 = belum diketahui
  bool timeValid = false;
  uint32_t timeBaseSec = 0, timeSyncMs = 0;

  char app[17] = "", sender[33] = "", message[241] = "";
  bool notifActive = false, unread = false;
  uint32_t notifMs = 0;

  char direction[9] = "", distance[13] = "", eta[13] = "";
  bool navActive = false;
  uint32_t navMs = 0;

  char caller[33] = "", number[21] = "", callStatus[17] = "";
  bool callActive = false;
  uint32_t callMs = 0, statusMs = 0;
  bool statusActive = false;

  void clearContent() {
    notifActive = unread = navActive = callActive = statusActive = false;
    app[0] = sender[0] = message[0] = caller[0] = number[0] = '\0';
  }
};

// Mengembalikan nullptr jika sukses, atau teks kesalahan.
const char* parseMessage(const char* line, AppState& s, uint32_t now);
