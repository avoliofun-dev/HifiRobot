#include "DisplayManager.h"

constexpr int COLS = 21;

bool DisplayManager::setupDisplay() {
  Wire.begin(21, 22);
  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) return false;
  Wire.setClock(400000);
  oled.setTextColor(SSD1306_WHITE);
  oled.setTextWrap(false);
  oled.clearDisplay();
  oled.display();
  return true;
}

void DisplayManager::centered(const char* text, int y, int size) {
  int w = strlen(text) * 6 * size;
  oled.setTextSize(size);
  oled.setCursor(w < 128 ? (128 - w) / 2 : 0, y);
  oled.print(text);
}

void DisplayManager::header(const char* title) {
  oled.fillRect(0, 0, 128, 11, SSD1306_WHITE);
  oled.setTextColor(SSD1306_BLACK);
  centered(title, 2, 1);
  oled.setTextColor(SSD1306_WHITE);
}

// Memilih halaman berdasarkan prioritas: panggilan > status > notifikasi > navigasi > home
void DisplayManager::updateDisplay(AppState& s, uint32_t now) {
  if (!dirty && now - lastDrawMs < 200) return;
  dirty = false;
  lastDrawMs = now;

  int extraLines = max(0, (int)(strlen(s.message) + COLS - 1) / COLS - 4);
  if (s.notifActive && now - s.notifMs > 10000UL + extraLines * 1200UL) s.notifActive = false;
  if (s.callActive && now - s.callMs > 60000UL) s.callActive = false;
  if (s.navActive && now - s.navMs > 300000UL) s.navActive = false;
  if (s.statusActive && now - s.statusMs > 8000UL) s.statusActive = false;

  oled.clearDisplay();  // hanya buffer RAM, jadi layar tidak berkedip
  if (s.callActive) drawIncomingCall(s, now);
  else if (s.statusActive) drawSystemStatus(s, now);
  else if (s.notifActive) drawNotification(s, now);
  else if (s.navActive) drawNavigation(s);
  else drawHome(s, now);
  oled.display();
}

void DisplayManager::drawHome(const AppState& s, uint32_t now) {
  oled.setTextSize(1);
  oled.setCursor(0, 0);
  oled.print(!s.btConnected ? "BT --" : s.phoneStale ? "BT ??" : "BT OK");
  if (s.unread) { oled.setCursor(52, 0); oled.print("(!)"); }
  oled.setCursor(98, 0);
  if (s.battery >= 0) oled.printf("%3d%%", s.battery);
  else oled.print(" --%");

  char clock[6] = "--:--";
  if (s.timeValid) {
    uint32_t t = (s.timeBaseSec + (now - s.timeSyncMs) / 1000) % 86400UL;
    snprintf(clock, sizeof(clock), "%02u:%02u", (unsigned)(t / 3600), (unsigned)(t / 60 % 60));
  }
  centered(clock, 18, 3);
  centered("VOLIOFUN", 48, 2);
}

void DisplayManager::drawNotification(const AppState& s, uint32_t now) {
  header(s.app[0] ? s.app : "Pesan baru");
  oled.setTextSize(1);
  oled.setCursor(0, 13);
  oled.printf("%.21s", s.sender);
  oled.drawFastHLine(0, 22, 128, SSD1306_WHITE);

  int len = strlen(s.message);
  int lines = (len + COLS - 1) / COLS;
  int first = 0;
  uint32_t age = now - s.notifMs;
  if (lines > 4 && age > 2500) first = min((int)((age - 2500) / 1200) + 1, lines - 4);
  for (int i = 0; i < 4 && first + i < lines; i++) {
    oled.setCursor(0, 25 + i * 10);
    oled.printf("%.21s", s.message + (first + i) * COLS);
  }
}

void DisplayManager::drawNavigation(const AppState& s) {
  header("NAVIGASI");
  const uint16_t W = SSD1306_WHITE;
  const char* label = "LURUS";
  if (!strcmp(s.direction, "LEFT")) {
    label = "KIRI";
    oled.fillTriangle(2, 28, 18, 14, 18, 42, W);
    oled.fillRect(18, 23, 20, 10, W);
    oled.fillRect(28, 23, 10, 30, W);
  } else if (!strcmp(s.direction, "RIGHT")) {
    label = "KANAN";
    oled.fillTriangle(40, 28, 24, 14, 24, 42, W);
    oled.fillRect(4, 23, 20, 10, W);
    oled.fillRect(4, 23, 10, 30, W);
  } else if (!strcmp(s.direction, "UTURN")) {
    label = "PUTAR BALIK";
    oled.fillRect(8, 16, 26, 8, W);
    oled.fillRect(26, 16, 8, 36, W);
    oled.fillRect(8, 16, 8, 22, W);
    oled.fillTriangle(1, 38, 23, 38, 12, 52, W);
  } else {
    oled.fillTriangle(20, 14, 6, 30, 34, 30, W);
    oled.fillRect(15, 30, 10, 23, W);
  }
  oled.setTextSize(strlen(s.distance) <= 6 ? 2 : 1);
  oled.setCursor(48, 18);
  oled.print(s.distance);
  oled.setTextSize(1);
  oled.setCursor(48, 40);
  oled.print(label);
  if (s.eta[0]) { oled.setCursor(48, 54); oled.printf("ETA %s", s.eta); }
}

void DisplayManager::drawIncomingCall(const AppState& s, uint32_t now) {
  header(s.callStatus);
  char name[21];
  snprintf(name, sizeof(name), "%s", s.caller[0] ? s.caller : "Tidak dikenal");
  centered(name, 22, strlen(name) <= 10 ? 2 : 1);
  centered(s.number, 43, 1);
  if ((now / 500) % 2) oled.drawRect(0, 13, 128, 51, SSD1306_WHITE);
}

void DisplayManager::drawSystemStatus(const AppState& s, uint32_t now) {
  header("VOLIOFUN SYSTEM");
  oled.setTextSize(1);
  oled.setCursor(0, 14);
  oled.printf("Bluetooth: %s\n", s.btConnected ? "Tersambung" : "Menunggu");
  oled.printf("HP: %s\n", !s.btConnected ? "-" : s.phoneStale ? "Tidak respons" : "Aktif");
  if (s.battery >= 0) oled.printf("Baterai HP: %d%%\n", s.battery);
  else oled.println("Baterai HP: -");
  oled.printf("RAM: %u KB\n", (unsigned)(ESP.getFreeHeap() / 1024));
  oled.printf("V1.0  Aktif %lu mnt", (unsigned long)(now / 60000));
}
