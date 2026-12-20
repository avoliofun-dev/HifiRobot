 /*
  v1.9.0 VOLIOFUN LINK: Bluepad32/PS4 dihapus, diganti Bluetooth Classic ke HP
  (VOLIOFUN_DISPLAY): notifikasi, panggilan, navigasi, baterai, jam dari HP,
  navigasi GNSS ke lokasi tersimpan (goto <nama>), tombol BOOT: tekan = ganti
  halaman, tahan 1,5 detik = E-STOP.
  PAKAI board package "esp32 by Espressif" (BUKAN esp32_bluepad32),
  library tambahan: ArduinoJson 7, partisi Huge APP.
  ==========================================
     NARAYAN HUMANOID CORE v1.8.2 RGB STATUS
     ESP32 + RTRobot Servo Controller (SSC)
  ==========================================

  v1.1: perintah 'ssc' diperpanjang (sampai 440 karakter) agar aplikasi PC bisa
        menggerakkan banyak servo serempak (panel 32 channel). Buffer RX serial
        dibesarkan dan I2C OLED dipercepat agar baris panjang tidak terpotong.
        'ssc' kini ikut mati saat STOP/servooff. CATATAN: 'ssc' meneruskan teks
        apa adanya sehingga TIDAK memakai batas servolimit; aplikasi PC yang
        membatasi posisi.

  v1.2: + IMU MPU6050 (bus I2C yang sama dengan OLED, alamat 0x68) dan kalibrasi
        gyro. Perintah USB: imu | imucal | imuclear. Offset gyro disimpan di NVS
        sehingga tidak perlu kalibrasi ulang tiap boot. Kalibrasi non-blocking
        (servo/PS4/OLED tetap jalan; servo ditahan diam selama kalibrasi).

  v1.9.17: VRL Syllable Engine; teks dihitung berdasarkan inti suku kata,
            kontur nada mengikuti emosi dan tanda baca.
  v1.9.16: VRL MAX98357A memakai pin audio terbukti; I2C dan motor dipetakan ulang.
            Sintesis nada/intonasi berjalan pada task audio terpisah agar loop
            motor, sensor, Bluetooth, dan OLED tetap responsif.
  v1.9.13: kalibrasi PWM kiri/kanan, ramp arah aman, dan kompensasi motor.
  v1.8.2: indikator RGB eksternal untuk status WiFi (biru), PS4 (hijau),
          dan link SSC (merah); pembaruan non-blocking tanpa mengubah fitur lama.
  v1.8.1b: Chat Bridge USB/WiFi: perintah chat <teks> dan say <teks> khusus,
           ACK @NARAYAN JSON; pesan tidak pernah diperlakukan sebagai perintah servo.
  v1.8.1: Emotion & Personality Engine: respons event GPS, WiFi, PS4, startup,
          dan perintah jaringan; prioritas ekspresi + durasi non-blocking.
  v1.8.0: Sensor Intelligence: klasifikasi orientasi (pitch/roll), aktivitas
          diam/bergerak/guncangan, indikasi jatuh (free-fall diikuti benturan),
          dan perintah imustatus. Fitur v1.7.0 dipertahankan.
  v1.7.0: System Health Monitor (perintah 'health'): memantau uptime, heap,
          OLED, IMU, GNSS/fix, NTP, WiFi, SSC reply dan status E-STOP.
          Monitor bersifat read-only dan tidak mengubah konfigurasi robot.
  v1.6.0: Jam WIB via NTP, menu jam + waktu sholat berbasis koordinat GNSS,
          notifikasi jam 09/12/15/18/21 dan pengingat waktu sholat.
  v1.5.0: Personality Engine: bosan, mengantuk, tidur, bangun, dan marah saat diguncang.
  v1.4.0: Integrasi DFRobot TEL0157 (Quectel L76K) via I2C, status GNSS,
          penyimpanan 8 waypoint di NVS, GPS lock/geofence, dan perintah Serial.
  v1.3.3: 10 ekspresi wajah, deteksi miring/guncangan MPU6050, menu sensor,
          dan buzzer pasif untuk efek suara/notifikasi.
  v1.3.1: indikator koneksi PS4: LED biru GPIO2 menyala saat stik terhubung,
          mati saat semua stik terputus; OLED menampilkan notifikasi singkat.
  v1.3: SSC dibatasi throttle tanpa bypass, perintah raw SSC divalidasi,
        emergency stop menjadi latch (tidak bisa aktif lagi dari SHARE),
        reset E-STOP hanya melalui USB lalu servo harus di-enable manual,
        laporan gagal kirim diperbaiki, dan PS4 disconnect menghentikan output.

  Turunan dari NARAYAN VOLIOFUN INTEGRATED (versi robot beroda).
  Bagian roda/relay/navigasi RSSI DIHAPUS, diganti driver servo humanoid:

  - Wajah OLED 10 ekspresi + reaksi MPU6050
  - Identitas permanen di NVS + protokol @URMK (USB + WiFi TCP 7788 + UDP 7789)
  - Driver RTRobot SSC lewat UART2 (teks ASCII, terbukti jalan di 115200)
  - 1 servo interaksi (default channel 1) dengan batas aman + gerakan (gesture)
  - Ekspresi terhubung ke gerakan servo (senang = melambai, sedih = menunduk, dst)
  - PS4 (Bluepad32): mode AI dan mode MANUAL, menu OPTIONS, STOP darurat (SHARE)

  WIRING
    ESP32 GPIO16 (RX2) <- TX  controller SSC
    ESP32 GPIO17 (TX2) -> RX  controller SSC
    ESP32 GND          -- GND controller SSC   (WAJIB common)
    OLED SDA=21, SCL=19
    MPU6050 SDA=21, SCL=19 (satu bus dengan OLED), VCC 3.3V, AD0 ke GND (0x68)
    DFRobot TEL0157 GNSS: SDA/D-T=21, SCL/C-R=19, GND, VCC; switch posisi I2C
    MAX98357A I2S: BCLK=GPIO26, LRC/WS=GPIO25, DIN=GPIO22
    MAX98357A VIN=5V, GND=GND; speaker ke SPK+ dan SPK- (bukan ke GND)
    GPIO23 tidak lagi dipakai untuk buzzer; keluaran audio memakai I2S.
    Daya servo dari TERMINAL BIRU SSC (4.2-7.2V), bukan dari ESP32.
    Pin 5V dan USB-C SSC jangan dipakai bersamaan sebagai sumber daya CPU.

  Library : Adafruit GFX, Adafruit SSD1306, DFRobot_GNSS, Bluepad32 (board package
            esp32_bluepad32). WiFi/Preferences bawaan core.
  Board   : ESP32 DevKit (ESP32 klasik)
  Ukuran  : Tools -> Partition Scheme -> "Huge APP (3MB No OTA/1MB SPIFFS)"
  Tanpa PS4: set ENABLE_PS4 0 (library Bluepad32 tidak diperlukan).

  KEAMANAN (jujur):
  - Perintah yang menggerakkan servo atau mengubah konfigurasi HANYA lewat USB
    dan PS4. Jalur WiFi hanya: info, verifikasi identitas, dan ganti wajah.
  - Link Key bukan secure element; siapa pun dengan akses USB bisa membacanya.
  - SSC TIDAK punya perintah "lepas torsi". Tombol STOP darurat hanya berhenti
    mengirim perintah baru (servo menahan posisi). Untuk memutus tenaga, putuskan
    daya terminal biru.
  - Ini bukan safety controller. Atur batas servo (servolimit) sesuai mekanik.
*/

#define ENABLE_WIFI 1

#include <Wire.h>
#include "driver/i2s.h"
#include <math.h>
#include <ctype.h>
#include <string.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Preferences.h>
#include <time.h>

// Shared NVS storage; opened in loadRobotIdentity() before gpsInit().
Preferences robotPrefs;
#include "DFRobot_GNSS.h"
#include "mbedtls/md.h"
#include "esp_system.h"

#include <BluetoothSerial.h>
#include <ArduinoJson.h>
#include <sys/time.h>

BluetoothSerial SerialBT;

bool motorInvL = false, motorInvR = false, motorMoving = false;
int motorTargetL = 0, motorTargetR = 0, motorCurL = 0, motorCurR = 0;
bool exploreActive = false;                // mode jelajah otonom
bool autoExplore = false;                  // jalan-jalan sendiri saat bosan (perintah: jalan on)
bool motorDebug = false;                   // cetak PWM tiap pin ke Serial (motordebug on)
int motorDuty[4] = {0, 0, 0, 0};           // PWM terakhir IN1..IN4
bool motorsEnabled = false;                 // mati saat boot; nyalakan dengan "motoron"
int motorMaxPct = 60;                       // batas kecepatan awal 60%
int motorTrimL = 100, motorTrimR = 100;       // kompensasi PWM roda kiri/kanan (%)
volatile unsigned long motorCmdUntil = 0;   // deadman: berhenti jika perintah tidak diperbarui
String btName = "";   // unik per chip: VOLIOFUN-<nama>-<4 ID>
bool btConnected = false;

// Data dari HP (hanya di RAM)
char phApp[17] = "", phSender[33] = "", phMessage[241] = "";
char phCaller[33] = "", phNumber[21] = "";
char navDir[9] = "", navDist[13] = "", navInfo[21] = "";
unsigned long notifSince = 0, notifUntil = 0, callUntil = 0, navUntil = 0;
int phBattery = -1;
bool phCharging = false;
int gotoIndex = -1;   // lokasi tujuan GNSS, -1 = tidak aktif

enum MenuState { MENU_CLOSED, MENU_STATUS, MENU_IDENTITY, MENU_IMU, MENU_GPS, MENU_CLOCK, MENU_PHONE };
MenuState menuState = MENU_CLOSED;
int identityPage = 0;

#if ENABLE_WIFI
  #include <WiFi.h>
  #include <WiFiUdp.h>
  #include <lwip/sockets.h>
  #include <errno.h>
#endif

// Forward declarations: Arduino IDE may generate function prototypes before
// the enum definitions below. Fixed underlying types make these declarations valid.
enum Channel : int;
enum RobotMode : int;
enum Expression : int;
enum EmotionPriority : uint8_t;  // diperlukan sebelum prototype otomatis Arduino IDE

// ---------- DISPLAY ----------
#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
#define OLED_ADDRESS  0x3C
#define OLED_SDA      21
#define OLED_SCL      19
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
bool oledReady = false;

// ---------- INDIKATOR PS4 ----------
// ESP32 DevKit V1 umumnya memakai LED onboard biru pada GPIO2.
// Jika board berbeda, ubah pin ini. Untuk LED eksternal gunakan resistor 220-1k ohm.
#define PS4_LED_PIN 2
#define PS4_LED_ACTIVE HIGH
#define PS4_LED_INACTIVE LOW
bool ps4LedReady = false;
bool ps4IndicatorConnected = false;

void setPs4Indicator(bool connected) {
  ps4IndicatorConnected = connected;
  if (ps4LedReady) digitalWrite(PS4_LED_PIN, connected ? PS4_LED_ACTIVE : PS4_LED_INACTIVE);
}

// ---------- INDIKATOR RGB KONEKSI ----------
// LED RGB 4 kaki: default diasumsikan COMMON CATHODE (kaki common ke GND).
// Jika ternyata COMMON ANODE (common ke 3V3), ubah menjadi 1.
// Setiap jalur R/G/B wajib memakai resistor 220-330 ohm jika LED polos.
#define RGB_LED_R_PIN 18
#define RGB_LED_G_PIN 23
#define RGB_LED_B_PIN 5
#define RGB_COMMON_ANODE 0

bool rgbLedReady = false;
bool rgbLastWifi = false;
bool rgbLastPs4 = false;
bool rgbLastSsc = false;

void rgbWrite(uint8_t pin, bool on) {
  if (!rgbLedReady) return;
#if RGB_COMMON_ANODE
  digitalWrite(pin, on ? LOW : HIGH);
#else
  digitalWrite(pin, on ? HIGH : LOW);
#endif
}

void rgbInit() {
  pinMode(RGB_LED_R_PIN, OUTPUT);
  pinMode(RGB_LED_G_PIN, OUTPUT);
  pinMode(RGB_LED_B_PIN, OUTPUT);
  rgbLedReady = true;
  rgbWrite(RGB_LED_R_PIN, false);
  rgbWrite(RGB_LED_G_PIN, false);
  rgbWrite(RGB_LED_B_PIN, false);
}

// Merah = SSC, hijau = PS4, biru = WiFi. Ketiganya dapat menyala bersamaan.
// Status SSC mengikuti balasan OK aktual, bukan sekadar UART yang aktif.
void rgbUpdate() {
  const bool wifiConnected = wifiIsConnected();
  const bool ps4Connected = btConnected;   // LED hijau = HP tersambung
  const bool sscConnected = (strcmp(sscStatusText(), "LINK OK") == 0);

  if (wifiConnected != rgbLastWifi) {
    rgbLastWifi = wifiConnected;
    rgbWrite(RGB_LED_B_PIN, wifiConnected);
  }
  if (ps4Connected != rgbLastPs4) {
    rgbLastPs4 = ps4Connected;
    rgbWrite(RGB_LED_G_PIN, ps4Connected);
  }
  if (sscConnected != rgbLastSsc) {
    rgbLastSsc = sscConnected;
    rgbWrite(RGB_LED_R_PIN, sscConnected);
  }
}

// ---------- VOLIOFUN ROBOTIC LANGUAGE (VRL) VIA MAX98357A ----------
// Pin audio dipertahankan sesuai sketch tes yang terbukti menghasilkan suara:
// BCLK=26, LRC/WS=25, DIN=22. I2C dipindah ke SDA21/SCL19;
// motor kiri dipindah ke GPIO32/33 dan LED RGB hijau ke GPIO23.
// MAX98357A: VIN=5V, GND common; speaker wajib di SPK+ dan SPK-.
#define VRL_I2S_PORT I2S_NUM_0
#define VRL_BCLK_PIN 26
#define VRL_LRC_PIN  25
#define VRL_DIN_PIN  22
#define VRL_SAMPLE_RATE 22050
#define VRL_BUFFER_FRAMES 256
#define VRL_AMPLITUDE 6200

struct VoiceStyle { int base, spread, slide, len, gap, count; };
enum : uint8_t { V_NORMAL, V_HAPPY, V_SAD, V_ANGRY, V_WOW, V_SLEEPY, V_THINK, V_THANKS, V_ALERT, V_MSG, V_CALL, V_BYE };
// base Hz, variasi Hz, luncuran Hz, durasi suku kata ms, jeda ms, jumlah suku kata
const VoiceStyle VOICE[] = {
  {1500, 500,  200,  80,  40, 4},  // normal: netral dan komunikatif
  {1900, 600,  700,  70,  30, 5},  // happy: ceria, naik
  { 900, 150, -350, 220,  90, 3},  // sad: rendah dan turun
  { 450, 250, -150,  60,  20, 7},  // angry: cepat dan tegas
  {1200, 100, 1800, 180,  50, 2},  // wow: luncuran naik
  { 600, 100, -200, 300, 180, 2},  // sleepy: lambat dan rendah
  {1300, 400,    0,  90, 120, 4},  // think: ketukan terpisah
  {1700, 200,  400, 130,  60, 3},  // thanks: hangat
  {2400,   0, -900, 180,  60, 5},  // alert: tegas dan turun
  {2000, 700,  300,  55,  35, 6},  // message: pendek
  {1800,   0,  600, 120,  50, 4},  // call: pola panggilan
  {1600, 100, -500, 150,  60, 3},  // bye: turun
};

struct VRLEvent {
  uint8_t type;       // 1=speak mood, 2=beep, 3=stop
  uint8_t mood;
  int16_t syllables;
  uint16_t frequency;
  uint16_t durationMs;
  char text[96];             // teks untuk VRL syllable engine (maks. 95 karakter)
};

QueueHandle_t vrlQueue = nullptr;
volatile bool buzzerReady = false;       // dipertahankan agar pemanggil firmware lama kompatibel
volatile bool buzzerTalking = false;     // dipakai personality/navigation untuk status bicara
volatile bool voiceInSyllable = false;   // true saat VRL sedang mengeluarkan satu suku-nada; animasi mulut OLED
volatile bool voiceEnabled = true;
uint8_t voicePitch = 100;                // variasi identitas suara per robot, persen

void audioStop() {
  buzzerTalking = false;
  if (!vrlQueue) return;
  // STOP harus mengalahkan semua suara yang masih mengantre.
  xQueueReset(vrlQueue);
  VRLEvent ev = {3, 0, 0, 0, 0};
  xQueueSend(vrlQueue, &ev, 0);
}

// Semua vokalisasi percakapan memakai teks, termasuk pemanggil lama.
void buzzerSpeakText(uint8_t mood, const char* text);
void buzzerSpeak(uint8_t mood, int syllables = 0) {
  (void)syllables; // kompatibilitas; jumlah suku kata dihitung dari teks
  static const char* const phrases[] = {
    "Halo!", "Aku senang!", "Aku sedih.", "Jangan begitu!",
    "Wah! Apa itu?", "Aku mengantuk.", "Hmm... menarik.",
    "Terima kasih!", "Hati hati!", "Ada pesan baru!", "Ada panggilan!", "Sampai jumpa!"
  };
  unsigned int i = mood < sizeof(phrases)/sizeof(phrases[0]) ? mood : V_NORMAL;
  buzzerSpeakText((uint8_t)i, phrases[i]);
}

// Hitung inti suku kata per kata. Ini dipakai bersama oleh penghitung
// Serial Monitor dan mesin audio agar keduanya memakai aturan yang sama.
uint8_t vrlWordSyllables(const char* word) {
  if (!word) return 0;
  char w[40]; uint8_t n = 0;
  while (*word && n < sizeof(w)-1) {
    char c = *word++;
    if ((uint8_t)c < 128) w[n++] = (char)tolower((unsigned char)c);
  }
  w[n] = '\0';
  uint8_t count = 0;
  for (uint8_t i = 0; i < n;) {
    char c = w[i];
    if (c=='a' || c=='i' || c=='u' || c=='e' || c=='o') {
      count++;
      char next = (i+1 < n) ? w[i+1] : '\0';
      if ((c=='a' && (next=='i' || next=='u')) || (c=='o' && next=='i')) i += 2;
      else i++;
    } else i++;
  }
  if (!strcmp(w, "indonesia")) count = 4;
  if (!strcmp(w, "voliofun")) count = 4;
  return count;
}

uint8_t vrlCountSyllables(const char* text) {
  if (!text) return 0;
  uint8_t total = 0;
  while (*text && total < 48) {
    while (*text && !isalpha((unsigned char)*text)) text++;
    if (!*text) break;
    char word[40]; uint8_t n = 0;
    while (*text && isalpha((unsigned char)*text)) {
      if (n < sizeof(word)-1) word[n++] = *text;
      text++;
    }
    word[n] = '\0';
    total = (uint8_t)min(48, (int)total + (int)vrlWordSyllables(word));
  }
  return total;
}

void buzzerSpeakText(uint8_t mood, const char* text) {
  if (!buzzerReady || !voiceEnabled || !vrlQueue || !text || !text[0]) return;
  VRLEvent ev = {};
  ev.type = 4;
  ev.mood = (uint8_t)constrain((int)mood, 0, (int)(sizeof(VOICE) / sizeof(VOICE[0])) - 1);
  strncpy(ev.text, text, sizeof(ev.text)-1);
  ev.text[sizeof(ev.text)-1] = '\0';
  if (xQueueSend(vrlQueue, &ev, 0) != pdTRUE) {
    VRLEvent discarded; xQueueReceive(vrlQueue, &discarded, 0); xQueueSend(vrlQueue, &ev, 0);
  }
  buzzerTalking = true;
}

void buzzerBeep(uint16_t frequency = 1000, uint16_t duration = 100) {
  if (!buzzerReady || !voiceEnabled || !vrlQueue) return;
  VRLEvent ev = {2, 0, 1, (uint16_t)constrain((int)frequency, 120, 6000),
                 (uint16_t)constrain((int)duration, 20, 2000)};
  if (xQueueSend(vrlQueue, &ev, 0) != pdTRUE) {
    VRLEvent discarded;
    xQueueReceive(vrlQueue, &discarded, 0);
    xQueueSend(vrlQueue, &ev, 0);
  }
  buzzerTalking = false;
}

void buzzerStartTalk() { buzzerSpeak(V_NORMAL, 8); }

// Task audio menghasilkan gelombang PCM dan mengirimkannya ke MAX98357A.
// Task terpisah mencegah pemutaran nada memblokir loop motor/sensor utama.
void vrlAudioTask(void*) {
  static int16_t samples[VRL_BUFFER_FRAMES * 2];
  bool active = false, beepMode = false, textMode = false;
  uint8_t mood = V_NORMAL;
  int syllablesLeft = 0;
  uint32_t toneRemaining = 0, toneTotal = 0, gapRemaining = 0;
  float phase = 0.0f, freqFrom = 0.0f, freqTo = 0.0f;
  uint16_t gapMs = 0;
  int syllableIndex = 0, syllableTotal = 0;
  char phraseEnd = '.';
  uint8_t wordSyllables[32] = {};
  uint16_t wordPauses[32] = {};
  char wordEnds[32] = {};
  uint8_t wordCount = 0, wordIndex = 0, syllableInWord = 0;

  for (;;) {
    if (!voiceEnabled) {
      active = false;
      beepMode = false;
      toneRemaining = gapRemaining = 0;
      buzzerTalking = false;
      voiceInSyllable = false;
    }
    VRLEvent ev;
    if (xQueueReceive(vrlQueue, &ev, 0) == pdTRUE) {
      if (ev.type == 3 || !voiceEnabled) {
        active = false; beepMode = false; textMode = false;
        toneRemaining = gapRemaining = 0;
        buzzerTalking = false;
        voiceInSyllable = false;
      } else if ((ev.type == 1 || ev.type == 4) && voiceEnabled) {
        mood = ev.mood;
        textMode = (ev.type == 4);
        if (textMode) {
          syllablesLeft = 0; wordCount = wordIndex = syllableInWord = 0;
          memset(wordPauses, 0, sizeof(wordPauses));
          memset(wordEnds, 0, sizeof(wordEnds));
          const char* p = ev.text;
          while (*p && wordCount < 32 && syllablesLeft < 48) {
            while (*p && !isalpha((unsigned char)*p)) p++;
            if (!*p) break;
            char word[40]; uint8_t n = 0;
            while (*p && isalpha((unsigned char)*p)) { if (n < sizeof(word)-1) word[n++] = *p; p++; }
            word[n] = '\0';
            uint8_t wc = vrlWordSyllables(word);
            if (!wc) { while (*p && !isalpha((unsigned char)*p)) p++; continue; }
            wordSyllables[wordCount] = wc; syllablesLeft += wc; wordCount++;
            // Baca tanda baca/spasi setelah kata untuk menentukan jeda alami.
            while (*p && !isalpha((unsigned char)*p)) {
              if (*p == ',' || *p == ';' || *p == ':') { wordPauses[wordCount-1] = 300; wordEnds[wordCount-1] = *p; }
              else if (*p == '.' || *p == '!' || *p == '?') { wordPauses[wordCount-1] = 470; wordEnds[wordCount-1] = *p; }
              p++;
            }
            if (wordPauses[wordCount-1] == 0) wordPauses[wordCount-1] = 220;
          }
          syllableIndex = 0;
          syllableTotal = syllablesLeft;
          size_t textLen = strlen(ev.text);
          phraseEnd = '.';
          while (textLen) { char c = ev.text[--textLen]; if (!isspace((unsigned char)c)) { phraseEnd = c; break; } }
          if (syllablesLeft == 0) syllablesLeft = 1;
        } else {
          syllablesLeft = ev.syllables > 0 ? constrain((int)ev.syllables, 2, 16) : VOICE[mood].count;
          syllableIndex = 0;
          syllableTotal = syllablesLeft;
          phraseEnd = '.';
        }
        gapMs = VOICE[mood].gap;
        active = true; beepMode = false;
        toneRemaining = gapRemaining = 0;
        buzzerTalking = true;
        voiceInSyllable = false;
      } else if (ev.type == 2 && voiceEnabled) {
        active = true; beepMode = true; textMode = false;
        syllablesLeft = 0;
        freqFrom = freqTo = ev.frequency;
        toneTotal = toneRemaining = (uint32_t)VRL_SAMPLE_RATE * ev.durationMs / 1000UL;
        gapRemaining = 0; phase = 0.0f;
        voiceInSyllable = true;
      }
    }

    for (int i = 0; i < VRL_BUFFER_FRAMES; ++i) {
      float value = 0.0f;
      if (active) {
        if (toneRemaining == 0 && gapRemaining == 0) {
          if (beepMode || syllablesLeft <= 0) {
            active = false;
            buzzerTalking = false;
            voiceInSyllable = false;
          } else {
            const VoiceStyle& style = VOICE[mood];
            // Kontur frasa: turun-naik secara bertahap, bukan nada acak.
            // Pertanyaan/seruan memakai tanda baca pada akhir tiap kata.
            const float pos = syllableTotal > 1 ? (float)syllableIndex / (syllableTotal - 1) : 0.5f;
            const int baseHz = (style.base * (int)voicePitch) / 100;
            const bool wordEnd = textMode && wordCount && syllableInWord + 1 >= wordSyllables[wordIndex];
            const char mark = (textMode && wordCount && wordEnd) ? wordEnds[wordIndex] : 0;
            const float inWord = (textMode && wordCount && wordSyllables[wordIndex] > 1)
              ? (float)syllableInWord / (wordSyllables[wordIndex]-1) : 0.5f;
            // Awal frasa membuka, tengah sedikit terangkat, akhir menurun.
            float contour = 100.0f * sinf(PI * pos) - 130.0f * pos;
            float bend = -75.0f;
            if (textMode && wordCount && wordSyllables[wordIndex] > 1) {
              contour += 85.0f * sinf(PI * inWord);
              bend = inWord < 0.5f ? 95.0f : -95.0f;
            }
            if (mark == ',') { contour += 45; bend = 65; }
            if (mark == '?') { contour += 90; bend = 260; }
            if (mark == '!') { contour += 100; bend = 90; }
            if (mark == '.') { contour -= 100; bend = -180; }
            if (mood == V_THINK) bend *= 0.7f;
            if (mood == V_SAD || mood == V_SLEEPY) bend -= 45;
            freqFrom = constrain((float)baseHz + contour, 120.0f, 6000.0f);
            freqTo = constrain(freqFrom + bend, 120.0f, 6000.0f);
            uint16_t naturalLen = style.len;
            // Perlambat artikulasi: suku kata ringan lebih pendek, suku kata
            // penutup sedikit lebih panjang. Emosi tetap mengubah tempo dasarnya.
            if (mood == V_NORMAL || mood == V_MSG || mood == V_CALL) naturalLen = max((uint16_t)185, naturalLen);
            if (mood == V_HAPPY) naturalLen = max((uint16_t)165, naturalLen);
            if (mood == V_THINK || mood == V_THANKS) naturalLen = max((uint16_t)195, naturalLen);
            if (mood == V_SAD || mood == V_SLEEPY) naturalLen = max((uint16_t)230, naturalLen);
            if (syllablesLeft == 1) naturalLen = (uint16_t)(naturalLen * 1.18f);
            const uint16_t lenMs = (uint16_t)(naturalLen * (wordEnd ? 1.10f : 0.96f));
            syllableIndex++;
            toneTotal = toneRemaining = (uint32_t)VRL_SAMPLE_RATE * lenMs / 1000UL;
            gapMs = style.gap;
            if (textMode && wordCount > 0) {
              syllableInWord++;
              if (syllableInWord >= wordSyllables[wordIndex]) {
                gapMs = wordPauses[wordIndex];
                syllableInWord = 0;
                if (wordIndex + 1 < wordCount) wordIndex++;
              } else gapMs = max((uint16_t)90, (uint16_t)(style.gap + 45));
            } else gapMs = max((uint16_t)75, (uint16_t)(style.gap + 35));
            phase = 0.0f;
            voiceInSyllable = true;
            syllablesLeft--;
          }
        }

        if (toneRemaining > 0) {
          const uint32_t elapsed = toneTotal - toneRemaining;
          const float progress = toneTotal > 1 ? (float)elapsed / (float)(toneTotal - 1) : 1.0f;
          const float hz = freqFrom + (freqTo - freqFrom) * progress;
          phase += 2.0f * PI * hz / (float)VRL_SAMPLE_RATE;
          if (phase >= 2.0f * PI) phase -= 2.0f * PI;
          float envelope = 1.0f;
          const uint32_t attack = max((uint32_t)1, (uint32_t)VRL_SAMPLE_RATE * 5UL / 1000UL);
          const uint32_t release = max((uint32_t)1, (uint32_t)VRL_SAMPLE_RATE * 8UL / 1000UL);
          if (elapsed < attack) envelope = (float)elapsed / attack;
          if (toneRemaining < release) envelope = min(envelope, (float)toneRemaining / release);
          value = (sinf(phase) + 0.18f * sinf(2.0f * phase)) * (VRL_AMPLITUDE / 1.18f) * envelope;
          toneRemaining--;
          if (toneRemaining == 0 && !beepMode) {
            gapRemaining = (uint32_t)VRL_SAMPLE_RATE * gapMs / 1000UL;
            voiceInSyllable = false;
          }
          if (toneRemaining == 0 && beepMode) { active = false; buzzerTalking = false; voiceInSyllable = false; }
        } else if (gapRemaining > 0) {
          voiceInSyllable = false;
          gapRemaining--;
        }
      }
      const int16_t pcm = (int16_t)value;
      samples[i * 2] = pcm;
      samples[i * 2 + 1] = pcm;
    }

    size_t bytesWritten = 0;
    const esp_err_t wr = i2s_write(VRL_I2S_PORT, samples, sizeof(samples), &bytesWritten, portMAX_DELAY);
    if (wr != ESP_OK) {
      buzzerTalking = false;
      voiceInSyllable = false;
      vTaskDelay(pdMS_TO_TICKS(10));
    }
  }
}

bool audioBegin() {
  i2s_config_t config = {};
  config.mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX);
  config.sample_rate = VRL_SAMPLE_RATE;
  config.bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT;
  config.channel_format = I2S_CHANNEL_FMT_RIGHT_LEFT;
  config.communication_format = I2S_COMM_FORMAT_STAND_I2S;
  config.intr_alloc_flags = 0;
  config.dma_buf_count = 8;
  config.dma_buf_len = VRL_BUFFER_FRAMES;
  config.use_apll = false;
  config.tx_desc_auto_clear = true;
  config.fixed_mclk = 0;

  i2s_pin_config_t pins = {};
  pins.mck_io_num = I2S_PIN_NO_CHANGE;
  pins.bck_io_num = VRL_BCLK_PIN;
  pins.ws_io_num = VRL_LRC_PIN;
  pins.data_out_num = VRL_DIN_PIN;
  pins.data_in_num = I2S_PIN_NO_CHANGE;

  esp_err_t result = i2s_driver_install(VRL_I2S_PORT, &config, 0, nullptr);
  if (result != ESP_OK) {
    Serial.printf("VRL: I2S driver gagal (%d)\n", (int)result);
    return false;
  }
  result = i2s_set_pin(VRL_I2S_PORT, &pins);
  if (result != ESP_OK) {
    Serial.printf("VRL: konfigurasi pin I2S gagal (%d)\n", (int)result);
    i2s_driver_uninstall(VRL_I2S_PORT);
    return false;
  }
  i2s_zero_dma_buffer(VRL_I2S_PORT);

  vrlQueue = xQueueCreate(8, sizeof(VRLEvent));
  if (!vrlQueue) {
    Serial.println("VRL: gagal membuat antrean audio");
    i2s_driver_uninstall(VRL_I2S_PORT);
    return false;
  }
  if (xTaskCreate(vrlAudioTask, "VRL_Audio", 4096, nullptr, 2, nullptr) != pdPASS) {
    Serial.println("VRL: gagal membuat task audio");
    vQueueDelete(vrlQueue); vrlQueue = nullptr;
    i2s_driver_uninstall(VRL_I2S_PORT);
    return false;
  }
  buzzerReady = true;
  Serial.println("VRL: MAX98357A READY (I2S GPIO 26/25/22)");
  return true;
}

// Kompatibilitas: semua pemanggilan buzzerUpdate() lama tetap aman.
// Mesin suara sekarang berjalan pada task FreeRTOS tersendiri.
void buzzerUpdate() {}


// ---------- DFRobot TEL0157 GNSS (Quectel L76K, I2C) ----------
#define GNSS_I2C_ADDRESS GNSS_DEVICE_ADDR  // DFRobot library default: 0x20
#define GNSS_UPDATE_MS 1000
#define GNSS_MAX_LOCATIONS 8
#define GNSS_DEFAULT_LOCK_RADIUS_M 30.0f
DFRobot_GNSS_I2C gnss(&Wire, GNSS_I2C_ADDRESS);
bool gnssReady = false;
bool gnssDataValid = false;
bool gnssLockEnabled = false;
bool gnssOutsideAlerted = false;
uint8_t gnssSatellites = 0;
uint8_t gnssConstellationMode = 0;
double gnssLatitude = 0.0, gnssLongitude = 0.0, gnssAltitude = 0.0;
double gnssSpeedKmh = 0.0, gnssCourse = 0.0;
unsigned long gnssLastRead = 0;
float gnssLockRadiusM = GNSS_DEFAULT_LOCK_RADIUS_M;
double gnssLockLat = 0.0, gnssLockLon = 0.0;
String gnssLastEvent = "NORMAL";

struct GpsSavedLocation { String name; double lat; double lon; };
GpsSavedLocation gpsLocations[GNSS_MAX_LOCATIONS];
uint8_t gpsLocationCount = 0;

bool gpsCoordinateValid(double lat, double lon) {
  return isfinite(lat) && isfinite(lon) && fabs(lat) <= 90.0 && fabs(lon) <= 180.0 &&
         (fabs(lat) > 0.000001 || fabs(lon) > 0.000001);
}

void gpsLoadMemory() {
  gpsLocationCount = (uint8_t)constrain((int)robotPrefs.getUChar("gps_count", 0), 0, GNSS_MAX_LOCATIONS);
  for (uint8_t i = 0; i < GNSS_MAX_LOCATIONS; i++) {
    String nk = "gps_n" + String(i), lk = "gps_l" + String(i), ok = "gps_o" + String(i);
    gpsLocations[i].name = robotPrefs.getString(nk.c_str(), "");
    gpsLocations[i].lat = robotPrefs.getDouble(lk.c_str(), 0.0);
    gpsLocations[i].lon = robotPrefs.getDouble(ok.c_str(), 0.0);
    if (i >= gpsLocationCount) gpsLocations[i].name = "";
  }
  gnssLockEnabled = robotPrefs.getBool("gps_lock", false);
  gnssLockLat = robotPrefs.getDouble("gps_locklat", 0.0);
  gnssLockLon = robotPrefs.getDouble("gps_locklon", 0.0);
  gnssLockRadiusM = robotPrefs.getFloat("gps_radius", GNSS_DEFAULT_LOCK_RADIUS_M);
  if (gnssLockRadiusM < 5.0f || gnssLockRadiusM > 1000.0f) gnssLockRadiusM = GNSS_DEFAULT_LOCK_RADIUS_M;
}

void gpsInit() {
  // Wire.begin() sudah dipanggil sebelum fungsi ini; GNSS berbagi bus I2C OLED + MPU6050.
  if (!gnss.begin()) {
    Serial.println("GNSS TEL0157 TIDAK TERDETEKSI pada I2C 0x20; cek switch I2C/kabel.");
    return;
  }
  gnss.enablePower();
  gnss.setGnss(eGPS_BeiDou_GLONASS);
  gnss.setRgbOn();
  gnssReady = true;
  gpsLoadMemory();
  Serial.println("GNSS TEL0157 READY (I2C 0x20, GPS+BeiDou+GLONASS)");
}

void gpsUpdate() {
  if (!gnssReady || millis() - gnssLastRead < GNSS_UPDATE_MS) return;
  gnssLastRead = millis();
  sLonLat_t lat = gnss.getLat();
  sLonLat_t lon = gnss.getLon();
  gnssSatellites = gnss.getNumSatUsed();
  gnssAltitude = gnss.getAlt();
  gnssSpeedKmh = gnss.getSog() * 1.852; // library returns knots
  gnssCourse = gnss.getCog();
  gnssConstellationMode = gnss.getGnssMode();
  gnssLatitude = lat.latitudeDegree;
  gnssLongitude = lon.lonitudeDegree;
  gnssDataValid = gnssSatellites >= 4 && gpsCoordinateValid(gnssLatitude, gnssLongitude);

  if (gnssLockEnabled && gnssDataValid) {
    double dLat = radians(gnssLatitude - gnssLockLat);
    double dLon = radians(gnssLongitude - gnssLockLon);
    double a = sin(dLat/2)*sin(dLat/2) + cos(radians(gnssLockLat))*cos(radians(gnssLatitude))*sin(dLon/2)*sin(dLon/2);
    double distanceM = 6371000.0 * 2.0 * atan2(sqrt(a), sqrt(1.0-a));
    if (distanceM > gnssLockRadiusM) {
      gnssLastEvent = "DI LUAR AREA";
      if (!gnssOutsideAlerted) {
        gnssOutsideAlerted = true;
        buzzerBeep(950, 250);
        Serial.printf("GPS ALERT: DI LUAR AREA (%.1f m, radius %.1f m)\n", distanceM, gnssLockRadiusM);
      }
    } else {
      gnssLastEvent = "DALAM AREA";
      gnssOutsideAlerted = false;
    }
  } else if (!gnssDataValid) {
    gnssLastEvent = "DATA BELUM VALID";
  } else {
    gnssLastEvent = "LOCK NONAKTIF";
  }
}

double gpsDistanceMeters(double lat1, double lon1, double lat2, double lon2) {
  double dLat = radians(lat2-lat1), dLon = radians(lon2-lon1);
  double a = sin(dLat/2)*sin(dLat/2) + cos(radians(lat1))*cos(radians(lat2))*sin(dLon/2)*sin(dLon/2);
  return 6371000.0 * 2.0 * atan2(sqrt(a), sqrt(1.0-a));
}

bool gpsSaveLocation(const String& rawName, Print* reply) {
  String name = rawName; name.trim();
  if (!gnssReady || !gnssDataValid) { reply->println("GPS SAVE GAGAL: koordinat belum valid (perlu >=4 satelit dan koordinat valid)."); return false; }
  if (name.length() == 0) name = "TITIK";
  if (name.length() > 14) name = name.substring(0,14);
  int slot = -1;
  for (uint8_t i=0; i<gpsLocationCount; i++) if (gpsLocations[i].name.equalsIgnoreCase(name)) { slot=i; break; }
  if (slot < 0) { if (gpsLocationCount >= GNSS_MAX_LOCATIONS) { reply->println("MEMORI PENUH: maksimum 8 lokasi."); return false; } slot = gpsLocationCount++; }
  gpsLocations[slot].name = name;
  gpsLocations[slot].lat = gnssLatitude;
  gpsLocations[slot].lon = gnssLongitude;
  String nk="gps_n"+String(slot), lk="gps_l"+String(slot), ok="gps_o"+String(slot);
  robotPrefs.putString(nk.c_str(), name);
  robotPrefs.putDouble(lk.c_str(), gnssLatitude);
  robotPrefs.putDouble(ok.c_str(), gnssLongitude);
  robotPrefs.putUChar("gps_count", gpsLocationCount);
  reply->print("LOKASI TERSIMPAN: "); reply->print(name); reply->print(" | ");
  reply->print(gnssLatitude,6); reply->print(", "); reply->println(gnssLongitude,6);
  return true;
}

void gpsPrintStatus(Print* outp) {
  outp->println("========== GNSS TEL0157 ==========");
  outp->print("Status       : "); outp->println(gnssReady ? (gnssDataValid ? "DATA VALID (indikasi satelit >=4)" : "MENUNGGU DATA VALID") : "TIDAK TERDETEKSI");
  if (gnssReady) {
    outp->print("Latitude     : "); outp->println(gnssLatitude,6);
    outp->print("Longitude    : "); outp->println(gnssLongitude,6);
    outp->print("Satelit dipakai: "); outp->println(gnssSatellites);
    outp->print("Altitude     : "); outp->print(gnssAltitude,2); outp->println(" m");
    outp->print("Speed        : "); outp->print(gnssSpeedKmh,2); outp->println(" km/h");
    outp->print("Course       : "); outp->print(gnssCourse,2); outp->println(" deg");
    outp->print("Constellation: "); outp->println(gnssConstellationMode);
    outp->print("Location Lock: "); outp->println(gnssLockEnabled ? "ON" : "OFF");
    if (gnssLockEnabled) { outp->print("Radius       : "); outp->print(gnssLockRadiusM,1); outp->println(" m"); }
  }
  outp->println("==================================");
}

void gpsPrintLocations(Print* outp) {
  outp->println("===== LOKASI TERSIMPAN =====");
  if (!gpsLocationCount) outp->println("Belum ada lokasi.");
  for (uint8_t i=0; i<gpsLocationCount; i++) {
    outp->print(i+1); outp->print(". "); outp->print(gpsLocations[i].name); outp->print(" : ");
    outp->print(gpsLocations[i].lat,6); outp->print(", "); outp->println(gpsLocations[i].lon,6);
  }
  outp->println("============================");
}

bool gpsSetLock(float radiusM, Print* reply) {
  if (!gnssDataValid) { reply->println("GPS LOCK GAGAL: data lokasi belum valid."); return false; }
  if (radiusM < 5.0f || radiusM > 1000.0f) { reply->println("Radius harus 5 sampai 1000 meter."); return false; }
  gnssLockLat = gnssLatitude; gnssLockLon = gnssLongitude; gnssLockRadiusM = radiusM;
  gnssLockEnabled = true; gnssOutsideAlerted = false;
  robotPrefs.putDouble("gps_locklat", gnssLockLat);
  robotPrefs.putDouble("gps_locklon", gnssLockLon);
  robotPrefs.putFloat("gps_radius", gnssLockRadiusM);
  robotPrefs.putBool("gps_lock", true);
  reply->print("LOCATION LOCK AKTIF. Radius "); reply->print(radiusM,1); reply->println(" meter.");
  return true;
}

void gpsUnlock(Print* reply) {
  gnssLockEnabled = false; gnssOutsideAlerted = false;
  robotPrefs.putBool("gps_lock", false);
  reply->println("LOCATION LOCK DIMATIKAN.");
}

// ---------- SSC (RTRobot Servo Controller) ----------
#define SSC_RX_PIN 16     // ke TX controller
#define SSC_TX_PIN 17     // ke RX controller
#define SSC_DEFAULT_BAUD 115200
#define SSC_MIN_INTERVAL_MS 40   // jeda minimal antar perintah

// ---------- IDENTITAS ----------
const char* DEFAULT_ROBOT_NAME = "Jaka";
const char* FIRMWARE        = "VOLIOFUN v1.9.20.1";
const char* PREF_NAMESPACE  = "narayan_h";
const char* DEFAULT_PROFILE = "humanoid";
const int   URMK_PROTO      = 1;

String robotName = DEFAULT_ROBOT_NAME;
String robotId = "";
String deviceProfile = DEFAULT_PROFILE;
String linkKeyHex = "";
uint8_t linkKey[16];
bool savedAutoIdle = true;

// ---------- JALUR KOMUNIKASI ----------
enum Channel : int { CH_USB, CH_WIFI, CH_BT };
const unsigned int LINE_MAX_LEN = 768;
const uint16_t TCP_PORT = 7788;
const uint16_t UDP_PORT = 7789;

Print* out = &Serial;
Channel currentChannel = CH_USB;
String usbBuffer = "";
String btBuffer = "";

#if ENABLE_WIFI
WiFiServer tcpServer(TCP_PORT);
WiFiClient tcpClient;
WiFiUDP udp;
String tcpBuffer = "";
String wifiSsid = "";
String wifiPass = "";
bool wifiConfigured = false;
bool serversStarted = false;
unsigned long lastWifiTry = 0;
#endif

// ---------- MODE ROBOT ----------
// (enum harus dideklarasikan SEBELUM fungsi pertama agar prototipe otomatis Arduino IDE valid)
enum RobotMode : int { MODE_AI, MODE_MANUAL };
RobotMode robotMode = MODE_AI;

// ---------- EKSPRESI ----------
enum Expression : int { NORMAL, THINKING, SORRY, BLINK, SLEEPY, HAPPY, SURPRISED, SLEEP, THANKS, ANGRY };
const char* EXPRESSION_NAMES[] = {"normal", "mikir", "maaf", "kedip", "ngantuk", "senang", "kaget", "tidur", "makasih", "marah"};
const uint8_t EXPRESSION_COUNT = sizeof(EXPRESSION_NAMES) / sizeof(EXPRESSION_NAMES[0]);
Expression currentExpression = NORMAL;

// ---------- PERSONALITY ENGINE v1.0 ----------
// Tanpa sensor sentuh: interaksi fisik hanya bisa diperkirakan dari MPU6050.
// Tombol X pada PS4 berfungsi sebagai simulasi sapaan/sentuhan positif.
bool personalityEnabled = true;
// ---------- KARAKTER ----------
const char* CHARACTER_NAMES[] = {"ceria", "penasaran", "semangat", "kalem"};
uint8_t robotCharacter = 0;
bool spontaneousEnabled = true;
unsigned long nextSpontaneous = 20000;
unsigned long personalityLastActivity = 0;
unsigned long personalityMoodUntil = 0;
unsigned long personalityShakeWindow = 0;
uint8_t personalityShakeCount = 0;
bool personalityShakeWasHigh = false;
const unsigned long PERSONALITY_BORED_MS  = 45000UL;
const unsigned long PERSONALITY_SLEEPY_MS = 90000UL;
const unsigned long PERSONALITY_SLEEP_MS  = 180000UL;
const unsigned long PERSONALITY_SHAKE_WINDOW_MS = 10000UL;
const unsigned long PERSONALITY_ANGRY_MS = 7000UL;

// ---------- EMOTION & PERSONALITY ENGINE v1.8.1 ----------
enum EmotionPriority : uint8_t { EMO_NONE=0, EMO_CONNECTIVITY=1, EMO_DEVICE=2, EMO_INTERACTION=3, EMO_MOTION=4, EMO_SAFETY=5 };
Expression emotionBaseExpression = NORMAL;
Expression emotionEventExpression = NORMAL;
EmotionPriority emotionPriority = EMO_NONE;
unsigned long emotionUntil = 0;
bool emotionOverrideActive = false;
bool emotionGpsFixSeen = false;
#if ENABLE_WIFI
bool emotionWifiStateKnown = false;
bool emotionWifiWasConnected = false;
#endif


bool autoIdle = true;
bool blinking = false;
int gazeX = 0, gazeY = 0;
int thinkFrame = 0;
unsigned long lastBlink = 0, blinkStart = 0, nextBlink = 3000;
unsigned long moodStart = 0, lastGaze = 0, gazeHoldUntil = 0;
unsigned long lastAuth = 0, lastDisplay = 0;

char msgText[22] = "";
unsigned long msgUntil = 0;
void setMsg(const char* s) {
  strncpy(msgText, s, sizeof(msgText) - 1);
  msgText[sizeof(msgText) - 1] = 0;
  msgUntil = millis() + 1800;
}

void emotionPost(Expression e, EmotionPriority priority, unsigned long durationMs, const char* message) {
  const unsigned long now = millis();
  if (emotionOverrideActive && now < emotionUntil && priority < emotionPriority) return;
  if (!emotionOverrideActive || now >= emotionUntil) emotionBaseExpression = currentExpression;
  emotionEventExpression = e;
  emotionPriority = priority;
  emotionUntil = now + durationMs;
  emotionOverrideActive = true;
  currentExpression = e;
  moodStart = now;
  if (message && message[0]) setMsg(message);
}

void emotionUpdate() {
  if (!emotionOverrideActive) return;
  if (millis() < emotionUntil) {
    currentExpression = emotionEventExpression;
    return;
  }
  emotionOverrideActive = false;
  emotionPriority = EMO_NONE;
  currentExpression = emotionBaseExpression;
  moodStart = millis();
}

void emotionGpsUpdate() {
  if (gnssDataValid && !emotionGpsFixSeen) {
    emotionGpsFixSeen = true;
    emotionPost(THINKING, EMO_DEVICE, 3500UL, "GPS MENEMUKAN LOKASI");
  } else if (!gnssDataValid) {
    emotionGpsFixSeen = false;
  }
}

// ---------- JAM WIB + JADWAL NOTIFIKASI + WAKTU SHOLAT ----------
// Jam disinkronkan dari NTP ketika Wi-Fi tersambung. Zona waktu default WIB (UTC+7).
// Waktu sholat dihitung lokal dari koordinat GNSS dengan pendekatan astronomi:
// Fajr -20°, Isha -18°, Asr Syafi'i (faktor bayangan 1), sunset -0.833°.
bool clockNtpStarted = false;
bool clockValid = false;
bool hourlyNotifyEnabled = true;
bool prayerNotifyEnabled = true;
int lastClockDayKey = -1;
int lastHourlyKey = -1;
uint8_t prayerNotifiedMask = 0;
struct PrayerTimes { int fajr, dhuhr, asr, maghrib, isha; bool valid; } todayPrayer = {0,0,0,0,0,false};
unsigned long lastPrayerCalc = 0;

void clockStartNtp() {
#if ENABLE_WIFI
  if (clockNtpStarted) return;
  setenv("TZ", "WIB-7", 1);
  tzset();
  configTime(0, 0, "pool.ntp.org", "time.google.com", "time.cloudflare.com");
  clockNtpStarted = true;
  Serial.println("NTP: sinkronisasi dimulai (WIB / UTC+7)");
#endif
}

bool getLocalClock(struct tm &ti) {
  time_t now = time(nullptr);
  if (now < 1700000000) { clockValid = false; return false; }
  localtime_r(&now, &ti);
  clockValid = true;
  return true;
}

int wrapMinutes(double v) {
  int n = (int)lround(v);
  while (n < 0) n += 1440;
  while (n >= 1440) n -= 1440;
  return n;
}

double julianDay(int year, int month, int day) {
  if (month <= 2) { year--; month += 12; }
  int A = year / 100;
  int B = 2 - A + A / 4;
  return floor(365.25 * (year + 4716)) + floor(30.6001 * (month + 1)) + day + B - 1524.5;
}

// Equation of time (menit) dan deklinasi matahari (radian).
void solarPositionTerms(int year, int month, int day, double &eqMinutes, double &declRad) {
  double T = (julianDay(year, month, day) - 2451545.0) / 36525.0;
  double L0 = fmod(280.46646 + T * (36000.76983 + 0.0003032*T), 360.0);
  double M = 357.52911 + T * (35999.05029 - 0.0001537*T);
  double Mr = radians(M);
  double e = 0.016708634 - T * (0.000042037 + 0.0000001267*T);
  double C = sin(Mr)*(1.914602 - T*(0.004817 + 0.000014*T)) + sin(2*Mr)*(0.019993 - 0.000101*T) + sin(3*Mr)*0.000289;
  double omega = 125.04 - 1934.136*T;
  double lambda = radians(L0 + C - 0.00569 - 0.00478*sin(radians(omega)));
  double epsilon0 = 23.0 + (26.0 + (21.448 - T*(46.815 + T*(0.00059 - T*0.001813)))/60.0)/60.0;
  double epsilon = radians(epsilon0 + 0.00256*cos(radians(omega)));
  declRad = asin(sin(epsilon)*sin(lambda));
  double y = tan(epsilon/2.0); y *= y;
  double L0r = radians(L0);
  double eq = y*sin(2*L0r) - 2*e*sin(Mr) + 4*e*y*sin(Mr)*cos(2*L0r) - 0.5*y*y*sin(4*L0r) - 1.25*e*e*sin(2*Mr);
  eqMinutes = 4.0 * degrees(eq);
}

double solarHourAngle(double altitudeDeg, double latRad, double declRad) {
  double alt = radians(altitudeDeg);
  double den = cos(latRad)*cos(declRad);
  if (fabs(den) < 1e-9) return NAN;
  double c = (sin(alt) - sin(latRad)*sin(declRad)) / den;
  if (c < -1.0 || c > 1.0) return NAN;
  return degrees(acos(c));
}

// Mengisi variabel global todayPrayer dan mengembalikan status berhasil.
// Return type dibuat bool agar prototype otomatis Arduino IDE tidak perlu
// mengenali tipe struct khusus sebelum deklarasinya.
bool calculatePrayerTimes(int year, int month, int day, double lat, double lon) {
  todayPrayer.valid = false;
  if (!gpsCoordinateValid(lat, lon)) return false;
  double eq, dec;
  solarPositionTerms(year, month, day, eq, dec);
  double latR = radians(lat);
  const double tz = 7.0; // WIB
  double noon = 720.0 - 4.0*lon + tz*60.0 - eq;
  double fajrH = solarHourAngle(-20.0, latR, dec);
  double riseH = solarHourAngle(-0.833, latR, dec);
  double setH  = riseH;
  double ishaH = solarHourAngle(-18.0, latR, dec);
  double asrAlt = degrees(atan(1.0 / (1.0 + tan(fabs(latR-dec)))));
  double asrH = solarHourAngle(asrAlt, latR, dec);
  if (!isfinite(fajrH) || !isfinite(riseH) || !isfinite(ishaH) || !isfinite(asrH)) return false;
  todayPrayer.fajr = wrapMinutes(noon - 4.0*fajrH);
  todayPrayer.dhuhr = wrapMinutes(noon + 2.0); // zawal buffer 2 menit
  todayPrayer.asr = wrapMinutes(noon + 4.0*asrH);
  todayPrayer.maghrib = wrapMinutes(noon + 4.0*setH);
  todayPrayer.isha = wrapMinutes(noon + 4.0*ishaH);
  todayPrayer.valid = true;
  return true;
}

String formatPrayerMinute(int minute) {
  if (minute < 0 || minute >= 1440) return "--:--";
  char b[6]; snprintf(b, sizeof(b), "%02d:%02d", minute/60, minute%60);
  return String(b);
}

void prayerRefresh(const struct tm &ti) {
  if (!gnssDataValid) { todayPrayer.valid = false; return; }
  if (millis() - lastPrayerCalc < 60000UL && todayPrayer.valid) return;
  lastPrayerCalc = millis();
  calculatePrayerTimes(ti.tm_year+1900, ti.tm_mon+1, ti.tm_mday, gnssLatitude, gnssLongitude);
}

void clockPrayerUpdate() {
  struct tm ti;
  if (!getLocalClock(ti)) return;
  if (ti.tm_yday != lastClockDayKey) {
    lastClockDayKey = ti.tm_yday;
    prayerNotifiedMask = 0;
    lastHourlyKey = -1;
    lastPrayerCalc = 0;
  }
  prayerRefresh(ti);
  int minuteNow = ti.tm_hour*60 + ti.tm_min;
  bool prayerFired = false;
  if (prayerNotifyEnabled && todayPrayer.valid && ti.tm_sec < 8) {
    const int mins[5] = {todayPrayer.fajr,todayPrayer.dhuhr,todayPrayer.asr,todayPrayer.maghrib,todayPrayer.isha};
    const char* names[5] = {"SUBUH", "DZUHUR", "ASHAR", "MAGHRIB", "ISYA"};
    for (int i=0; i<5; i++) {
      uint8_t bit = (uint8_t)(1U<<i);
      if (minuteNow == mins[i] && !(prayerNotifiedMask & bit)) {
        prayerNotifiedMask |= bit;
        prayerFired = true;
        currentExpression = THANKS;
        moodStart = millis();
        setMsg(names[i]);
        buzzerBeep(1100, 180);
        Serial.print("NOTIF WAKTU SHOLAT: "); Serial.println(names[i]);
      }
    }
  }
  // Pengingat jam pilihan: 09:00, 12:00, 15:00, 18:00, 21:00.
  const uint8_t notifyHours[] = {9,12,15,18,21};
  if (hourlyNotifyEnabled && ti.tm_min == 0 && ti.tm_sec < 8 && !prayerFired) {
    int key = (ti.tm_yday*24) + ti.tm_hour;
    bool selected = false;
    for (uint8_t i=0; i<sizeof(notifyHours); i++) if (ti.tm_hour == notifyHours[i]) selected = true;
    if (selected && key != lastHourlyKey) {
      lastHourlyKey = key;
      char msg[22]; snprintf(msg, sizeof(msg), "SEKARANG %02d:00 WIB", ti.tm_hour);
      setMsg(msg);
      buzzerBeep(1500, 100);
      Serial.print("NOTIF JAM: "); Serial.println(msg);
    }
  }
}

String clockText() {
  struct tm ti;
  if (!getLocalClock(ti)) return "BELUM SYNC";
  char b[16]; snprintf(b, sizeof(b), "%02d:%02d:%02d", ti.tm_hour, ti.tm_min, ti.tm_sec);
  return String(b);
}


// ---------- MODE ROBOT ----------
const char* modeName() { return robotMode == MODE_AI ? "AI" : "MANUAL"; }

// ==========================================
// STATE SERVO / SSC
// ==========================================
uint32_t sscBaud = SSC_DEFAULT_BAUD;
int svCh  = 1;        // channel SSC 1..32
int svMin = 1000;     // batas aman (default sempit; lebarkan dengan servolimit)
int svMax = 2000;
int svCtr = 1500;
int svPos = 1500;     // perintah terakhir yang dikirim
bool servoEnabled = true;
bool emergencyStopLatched = false;  // latch E-STOP; hanya reset eksplisit via USB
bool autoGesture = true;

unsigned long lastSscSend = 0, lastSscOk = 0;
uint32_t sscSent = 0, sscOkCount = 0;
char sscPrev = 0;
bool imuCalibrating = false;   // true saat kalibrasi gyro: servo ditahan diam

// ==========================================
// UTILITAS
// ==========================================
String jsonEscape(const String& s) {
  String o = "";
  for (unsigned int i = 0; i < s.length(); i++) {
    char c = s[i];
    if (c == '"' || c == '\\') { o += '\\'; o += c; }
    else if ((uint8_t)c >= 32 && (uint8_t)c < 127) { o += c; }
  }
  return o;
}

String bytesToHex(const uint8_t* data, size_t len) {
  const char* h = "0123456789abcdef";
  String s = "";
  for (size_t i = 0; i < len; i++) { s += h[data[i] >> 4]; s += h[data[i] & 0x0F]; }
  return s;
}

int hexVal(char c) {
  if (c >= '0' && c <= '9') return c - '0';
  if (c >= 'a' && c <= 'f') return c - 'a' + 10;
  if (c >= 'A' && c <= 'F') return c - 'A' + 10;
  return -1;
}

bool hexToBytes(const String& hex, uint8_t* outBuf, size_t len) {
  if (hex.length() != len * 2) return false;
  for (size_t i = 0; i < len; i++) {
    int hi = hexVal(hex[i * 2]), lo = hexVal(hex[i * 2 + 1]);
    if (hi < 0 || lo < 0) return false;
    outBuf[i] = (uint8_t)((hi << 4) | lo);
  }
  return true;
}

bool isHexString(const String& s) {
  if (s.length() == 0) return false;
  for (unsigned int i = 0; i < s.length(); i++) if (hexVal(s[i]) < 0) return false;
  return true;
}

bool hmacSha256(const uint8_t* key, size_t keyLen, const uint8_t* msg, size_t msgLen, uint8_t result[32]) {
  const mbedtls_md_info_t* info = mbedtls_md_info_from_type(MBEDTLS_MD_SHA256);
  if (info == NULL) return false;
  return mbedtls_md_hmac(info, key, keyLen, msg, msgLen, result) == 0;
}

const char* channelName(int ch) { return ch == CH_USB ? "usb" : (ch == CH_BT ? "bt" : "wifi"); }

// ==========================================
// DRIVER SSC
// ==========================================
void sscBegin() {
  Serial2.end();
  Serial2.begin(sscBaud, SERIAL_8N1, SSC_RX_PIN, SSC_TX_PIN);
}

// Kirim satu servo. T = durasi gerak (ms) 100..9999. Posisi dibatasi svMin..svMax.
bool sscMove(int pos, int timeMs) {
  if (!servoEnabled || emergencyStopLatched) return false;
  if (imuCalibrating) return false;   // getaran servo merusak kalibrasi
  if (millis() - lastSscSend < SSC_MIN_INTERVAL_MS) return false;
  pos = constrain(pos, svMin, svMax);
  timeMs = constrain(timeMs, 100, 9999);
  Serial2.print("#"); Serial2.print(svCh);
  Serial2.print("P"); Serial2.print(pos);
  Serial2.print("T"); Serial2.print(timeMs);
  Serial2.print("\r\n");
  svPos = pos;
  sscSent++;
  lastSscSend = millis();
  return true;
}

// Validasi paket multi-servo SSC: #channelPpositionTduration berulang.
// Setiap posisi dibatasi svMin..svMax; format mentah lain ditolak.
bool isSafeSscBatch(const String& cmd) {
  if (cmd.length() == 0 || cmd.length() > 440) return false;
  int i = 0, count = 0;
  while (i < (int)cmd.length()) {
    if (cmd[i++] != '#') return false;
    int start = i;
    while (i < (int)cmd.length() && isDigit(cmd[i])) i++;
    if (i == start || i >= (int)cmd.length()) return false;
    int ch = cmd.substring(start, i).toInt();
    if (ch < 1 || ch > 32 || cmd[i++] != 'P') return false;
    start = i;
    while (i < (int)cmd.length() && isDigit(cmd[i])) i++;
    if (i == start || i >= (int)cmd.length()) return false;
    int pos = cmd.substring(start, i).toInt();
    if (pos < svMin || pos > svMax || cmd[i++] != 'T') return false;
    start = i;
    while (i < (int)cmd.length() && isDigit(cmd[i])) i++;
    if (i == start) return false;
    int duration = cmd.substring(start, i).toInt();
    if (duration < 100 || duration > 9999) return false;
    count++;
  }
  return count > 0;
}

bool sscSendBatch(const String& cmd) {
  if (!servoEnabled || emergencyStopLatched || imuCalibrating) return false;
  if (!isSafeSscBatch(cmd)) return false;
  if (millis() - lastSscSend < SSC_MIN_INTERVAL_MS) return false;
  Serial2.print(cmd); Serial2.print("\r\n");
  sscSent++;
  lastSscSend = millis();
  return true;
}

// Baca balasan "OK" dari controller (bisa tanpa newline).
void sscPoll() {
  while (Serial2.available()) {
    char c = (char)Serial2.read();
    if (sscPrev == 'O' && c == 'K') { sscOkCount++; lastSscOk = millis(); }
    sscPrev = c;
  }
}

const char* sscStatusText() {
  if (sscSent == 0) return "IDLE";
  if (sscOkCount == 0) return "NO REPLY";
  if (lastSscSend > lastSscOk && lastSscSend - lastSscOk > 1500) return "NO REPLY";
  return "LINK OK";
}

// ==========================================
// GERAKAN (GESTURE) NON-BLOCKING
// delta = selisih dari posisi tengah (us), ms = durasi gerak
// ==========================================
struct GStep { int16_t delta; uint16_t ms; };
struct Gesture { const char* name; const GStep* steps; uint8_t n; };

const GStep G_WAVE[]    = {{300,350},{-300,350},{300,350},{-300,350},{0,400}};
const GStep G_NOD[]     = {{200,300},{-100,300},{200,300},{0,300}};
const GStep G_SHAKE[]   = {{250,200},{-250,200},{250,200},{-250,200},{0,250}};
const GStep G_SWEEP[]   = {{-400,800},{400,1600},{0,800}};
const GStep G_PEEK[]    = {{180,600},{180,900},{0,600}};
const GStep G_DROOP[]   = {{-300,900},{-300,1500},{0,900}};
const GStep G_THINKG[]  = {{120,700},{-120,700},{0,500}};
const GStep G_IDLE[]    = {{70,500},{-70,500},{0,500}};

const Gesture GESTURES[] = {
  {"wave",  G_WAVE,   sizeof(G_WAVE)   / sizeof(GStep)},
  {"nod",   G_NOD,    sizeof(G_NOD)    / sizeof(GStep)},
  {"shake", G_SHAKE,  sizeof(G_SHAKE)  / sizeof(GStep)},
  {"sweep", G_SWEEP,  sizeof(G_SWEEP)  / sizeof(GStep)},
  {"peek",  G_PEEK,   sizeof(G_PEEK)   / sizeof(GStep)},
  {"droop", G_DROOP,  sizeof(G_DROOP)  / sizeof(GStep)},
  {"think", G_THINKG, sizeof(G_THINKG) / sizeof(GStep)},
  {"idle",  G_IDLE,   sizeof(G_IDLE)   / sizeof(GStep)},
};
const int GESTURE_COUNT = sizeof(GESTURES) / sizeof(Gesture);
const int GESTURE_MENU_COUNT = 7;       // "idle" tidak ditampilkan di menu
const char* gestureMenuItems[] = {"wave", "nod", "shake", "sweep", "peek", "droop", "think"};

// ekspresi -> gerakan (-1 = kembali ke tengah)
const int8_t EXPR_GESTURE[] = {-1, 6, 5, -1, 5, 0, 4, 5, 0, 2};

int gestIdx = -1;
uint8_t gestStep = 0;
unsigned long gestNext = 0;
unsigned long nextIdleMove = 15000;

bool gestureBusy() { return gestIdx >= 0; }
void stopGesture() { gestIdx = -1; }

int findGesture(const String& name) {
  for (int i = 0; i < GESTURE_COUNT; i++) if (name == GESTURES[i].name) return i;
  return -1;
}

void startGesture(int idx) {
  if (!servoEnabled || idx < 0 || idx >= GESTURE_COUNT) return;
  gestIdx = idx;
  gestStep = 0;
  gestNext = 0;
}

void updateGesture() {
  if (gestIdx < 0) return;
  unsigned long now = millis();
  if (now < gestNext) return;
  const Gesture& g = GESTURES[gestIdx];
  if (gestStep >= g.n) { gestIdx = -1; return; }
  const GStep& s = g.steps[gestStep];
  if (!sscMove(svCtr + s.delta, s.ms)) {
    if (!servoEnabled) gestIdx = -1;
    return;                              // coba lagi di putaran berikutnya
  }
  gestNext = now + s.ms + 40;
  gestStep++;
}

// ==========================================
// IMU MPU6050 + KALIBRASI GYRO
// Range: accel +-8g (4096 LSB/g), gyro +-500 dps (65.5 LSB/dps)
// ==========================================
#define MPU_ADDR 0x68
const float IMU_GYRO_SCALE = 65.5;
const float IMU_ACC_SCALE  = 4096.0;
const int   IMU_CAL_SAMPLES = 1000;
const unsigned long IMU_CAL_SETTLE_MS  = 2000;    // jeda agar robot benar-benar diam
const unsigned long IMU_CAL_TIMEOUT_MS = 20000;   // batal bila sensor tidak merespons

bool imuReady = false;
float gyroOffX = 0, gyroOffY = 0, gyroOffZ = 0;   // deg/s (disimpan di NVS)

int imuCalCount = 0;
long imuCalSumX = 0, imuCalSumY = 0, imuCalSumZ = 0;
unsigned long imuCalStart = 0, imuCalLast = 0;

float imuPitch = 0.0f, imuRoll = 0.0f;
float imuGx = 0.0f, imuGy = 0.0f, imuGz = 0.0f;
float imuMotionMagnitude = 0.0f;
float imuAccelMagnitude = 1.0f;
const char* imuOrientationText = "TEGAK";
const char* imuActivityText = "DIAM";
unsigned long imuLastUpdate = 0, imuLastEvent = 0;
unsigned long imuFreeFallStart = 0, imuFallArmedUntil = 0;
bool imuFreeFallDetected = false;
const float IMU_TILT_TRIGGER_DEG = 25.0f;
const float IMU_SHAKE_TRIGGER_DPS = 180.0f;
const float IMU_IMPACT_TRIGGER_G = 2.50f;       // ambang awal, perlu diuji pada rangka robot
const float IMU_FREEFALL_TRIGGER_G = 0.35f;     // indikasi jatuh bebas, bukan diagnosis pasti
const unsigned long IMU_FREEFALL_MIN_MS = 120;
const unsigned long IMU_FALL_WINDOW_MS = 1800;
const unsigned long IMU_EVENT_COOLDOWN_MS = 2200;
const char* imuEventText = "NORMAL";

bool imuWrite(byte reg, byte val) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(reg);
  Wire.write(val);
  return Wire.endTransmission() == 0;
}

// Burst 14 byte dari 0x3B: r[0..2]=accel XYZ, r[3]=suhu, r[4..6]=gyro XYZ
bool imuReadRaw(int16_t r[7]) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom((uint8_t)MPU_ADDR, (uint8_t)14) != 14) return false;
  for (int i = 0; i < 7; i++) {
    uint8_t hi = Wire.read();
    uint8_t lo = Wire.read();
    r[i] = (int16_t)((hi << 8) | lo);
  }
  return true;
}

void imuBegin() {
  imuReady = imuWrite(0x6B, 0x00);   // bangunkan dari sleep
  if (!imuReady) return;
  imuWrite(0x1C, 0x10);              // accel +-8g
  imuWrite(0x1B, 0x08);              // gyro  +-500 dps
  delay(100);
}

void imuLoadOffsets() {
  gyroOffX = robotPrefs.getFloat("gyro_ox", 0);
  gyroOffY = robotPrefs.getFloat("gyro_oy", 0);
  gyroOffZ = robotPrefs.getFloat("gyro_oz", 0);
}

void imuSaveOffsets() {
  robotPrefs.putFloat("gyro_ox", gyroOffX);
  robotPrefs.putFloat("gyro_oy", gyroOffY);
  robotPrefs.putFloat("gyro_oz", gyroOffZ);
}

void imuStartCal() {
  stopGesture();
  imuCalibrating = true;
  imuCalCount = 0;
  imuCalSumX = imuCalSumY = imuCalSumZ = 0;
  imuCalStart = millis();
  imuCalLast = 0;
  Serial.println();
  Serial.println("KALIBRASI GYRO - JANGAN GERAKKAN ROBOT! (+-5 detik)");
}

// Dipanggil dari loop(); mengambil sampel tanpa menahan program lain.
void imuUpdateCal() {
  if (!imuCalibrating) return;
  unsigned long now = millis();

  if (now - imuCalStart > IMU_CAL_TIMEOUT_MS) {
    imuCalibrating = false;
    Serial.println("KALIBRASI GAGAL: sensor tidak merespons (offset lama dipertahankan)");
    return;
  }
  if (now - imuCalStart < IMU_CAL_SETTLE_MS) return;
  if (now - imuCalLast < 3) return;
  imuCalLast = now;

  int16_t r[7];
  if (!imuReadRaw(r)) return;        // sampel gagal tidak ikut dihitung
  imuCalSumX += r[4]; imuCalSumY += r[5]; imuCalSumZ += r[6];
  imuCalCount++;

  if (imuCalCount >= IMU_CAL_SAMPLES) {
    gyroOffX = (float)imuCalSumX / IMU_CAL_SAMPLES / IMU_GYRO_SCALE;
    gyroOffY = (float)imuCalSumY / IMU_CAL_SAMPLES / IMU_GYRO_SCALE;
    gyroOffZ = (float)imuCalSumZ / IMU_CAL_SAMPLES / IMU_GYRO_SCALE;
    imuSaveOffsets();
    imuCalibrating = false;
    Serial.println("KALIBRASI SELESAI (tersimpan di NVS)");
    Serial.print("Offset X: "); Serial.println(gyroOffX, 3);
    Serial.print("Offset Y: "); Serial.println(gyroOffY, 3);
    Serial.print("Offset Z: "); Serial.println(gyroOffZ, 3);
  }
}

void printImu() {
  if (!imuReady) { out->println("IMU: TIDAK TERDETEKSI (cek SDA21/SCL19, VCC 3.3V, alamat 0x68)"); return; }
  int16_t r[7];
  if (!imuReadRaw(r)) { out->println("IMU: GAGAL BACA"); return; }

  float ax = r[0] / IMU_ACC_SCALE, ay = r[1] / IMU_ACC_SCALE, az = r[2] / IMU_ACC_SCALE;
  float gx = r[4] / IMU_GYRO_SCALE - gyroOffX;
  float gy = r[5] / IMU_GYRO_SCALE - gyroOffY;
  float gz = r[6] / IMU_GYRO_SCALE - gyroOffZ;
  float pitch = atan2(ax, sqrt(ay * ay + az * az)) * 180.0 / PI;
  float roll  = atan2(ay, az) * 180.0 / PI;

  out->println("===== IMU =====");
  out->print("ACC  (g)  : "); out->print(ax, 3); out->print(" | "); out->print(ay, 3); out->print(" | "); out->println(az, 3);
  out->print("GYRO (dps): "); out->print(gx, 2); out->print(" | "); out->print(gy, 2); out->print(" | "); out->println(gz, 2);
  out->print("PITCH     : "); out->println(pitch, 2);
  out->print("ROLL      : "); out->println(roll, 2);
  out->println("===============");
}

void printImuStatus() {
  if (!imuReady) { out->println("IMU STATUS: MPU6050 TIDAK TERDETEKSI"); return; }
  if (imuLastUpdate == 0) { out->println("IMU STATUS: menunggu sampel pertama"); return; }
  out->println("===== IMU INTELLIGENCE v1.8 =====");
  out->print("ORIENTASI : "); out->println(imuOrientationText);
  out->print("AKTIVITAS : "); out->println(imuActivityText);
  out->print("PITCH     : "); out->print(imuPitch, 1); out->println(" deg");
  out->print("ROLL      : "); out->print(imuRoll, 1); out->println(" deg");
  out->print("ACC MAG   : "); out->print(imuAccelMagnitude, 2); out->println(" g");
  out->print("GYRO MAG  : "); out->print(imuMotionMagnitude, 1); out->println(" dps");
  out->print("EVENT     : "); out->println(imuEventText);
  out->print("UPDATE    : "); out->print((millis() - imuLastUpdate) / 1000UL); out->println(" detik lalu");
  out->println("=================================");
}

void imuUpdateMotion() {
  if (!imuReady || imuCalibrating || millis() - imuLastUpdate < 40) return;
  imuLastUpdate = millis();
  int16_t r[7];
  if (!imuReadRaw(r)) return;

  float ax = r[0] / IMU_ACC_SCALE;
  float ay = r[1] / IMU_ACC_SCALE;
  float az = r[2] / IMU_ACC_SCALE;
  imuGx = r[4] / IMU_GYRO_SCALE - gyroOffX;
  imuGy = r[5] / IMU_GYRO_SCALE - gyroOffY;
  imuGz = r[6] / IMU_GYRO_SCALE - gyroOffZ;
  imuPitch = atan2(ax, sqrt(ay * ay + az * az)) * 180.0f / PI;
  imuRoll = atan2(ay, az) * 180.0f / PI;
  imuMotionMagnitude = sqrt(imuGx * imuGx + imuGy * imuGy + imuGz * imuGz);
  imuAccelMagnitude = sqrt(ax * ax + ay * ay + az * az);

  // Klasifikasi orientasi relatif terhadap pemasangan MPU6050.
  // Arah fisik DEPAN/BELAKANG/KIRI/KANAN perlu diverifikasi saat uji rangka.
  if (fabs(imuPitch) < 12.0f && fabs(imuRoll) < 12.0f) {
    imuOrientationText = "TEGAK";
  } else if (fabs(imuPitch) >= fabs(imuRoll)) {
    imuOrientationText = (imuPitch >= 0) ? "MIRING DEPAN" : "MIRING BELAKANG";
  } else {
    imuOrientationText = (imuRoll >= 0) ? "MIRING KANAN" : "MIRING KIRI";
  }

  // Aktivitas berbasis besar kecepatan sudut.
  if (imuMotionMagnitude >= IMU_SHAKE_TRIGGER_DPS) imuActivityText = "DIGUNCANG";
  else if (imuMotionMagnitude >= 45.0f || fabs(imuPitch) >= 12.0f || fabs(imuRoll) >= 12.0f)
    imuActivityText = "BERGERAK";
  else imuActivityText = "DIAM";

  const unsigned long now = millis();

  // Deteksi jatuh hanya sebagai indikasi: akselerasi rendah harus diikuti benturan.
  // Kondisi ini tidak digunakan untuk mengaktifkan/mematikan servo.
  if (imuAccelMagnitude < IMU_FREEFALL_TRIGGER_G) {
    if (imuFreeFallStart == 0) imuFreeFallStart = now;
    if (!imuFreeFallDetected && now - imuFreeFallStart >= IMU_FREEFALL_MIN_MS) {
      imuFreeFallDetected = true;
      imuFallArmedUntil = now + IMU_FALL_WINDOW_MS;
    }
  } else {
    imuFreeFallStart = 0;
  }
  if (imuFreeFallDetected && now > imuFallArmedUntil) imuFreeFallDetected = false;

  if (now - imuLastEvent < IMU_EVENT_COOLDOWN_MS) return;

  if (imuFreeFallDetected && imuAccelMagnitude >= IMU_IMPACT_TRIGGER_G) {
    imuLastEvent = now;
    imuEventText = "INDIKASI JATUH";
    imuFreeFallDetected = false;
    imuFreeFallStart = 0;
    setExpression(SURPRISED, false);
    setMsg("INDIKASI ROBOT JATUH!");
    buzzerBeep(520, 260);
  } else if (imuAccelMagnitude >= IMU_IMPACT_TRIGGER_G) {
    imuLastEvent = now;
    imuEventText = "BENTURAN";
    setExpression(SURPRISED, false);
    setMsg("BENTURAN TERDETEKSI");
    buzzerBeep(900, 150);
  } else if (fabs(imuPitch) >= IMU_TILT_TRIGGER_DEG || fabs(imuRoll) >= IMU_TILT_TRIGGER_DEG) {
    imuLastEvent = now;
    imuEventText = "MIRING";
    setExpression(SURPRISED, false);
    setMsg("ROBOT MIRING!");
    buzzerBeep(1450, 160);
  } else if (imuMotionMagnitude >= IMU_SHAKE_TRIGGER_DPS) {
    imuLastEvent = now;
    imuEventText = "DIGUNCANG";
    setExpression(SURPRISED, false);
    setMsg("ADA GERAKAN!");
    buzzerBeep(1900, 100);
  } else if (fabs(imuPitch) < 12.0f && fabs(imuRoll) < 12.0f &&
             imuMotionMagnitude < 45.0f && imuAccelMagnitude > 0.80f && imuAccelMagnitude < 1.20f) {
    imuEventText = "NORMAL";
  }
}

// ==========================================
// EKSPRESI
// ==========================================
void setExpression(int expressionValue, bool trusted) {
  Expression e = (Expression)expressionValue;
  currentExpression = e;
  moodStart = millis();
  if (trusted) {
    personalityLastActivity = millis();
    personalityMoodUntil = 0;
  }
  // Hanya sumber tepercaya (USB / PS4) yang boleh menggerakkan servo.
  if (trusted && autoGesture && servoEnabled && robotMode == MODE_AI) {
    int g = EXPR_GESTURE[e];
    if (g >= 0) startGesture(g);
    else { stopGesture(); sscMove(svCtr, 700); }
  }
}

void setMode(int modeValue) {
  RobotMode m = (RobotMode)modeValue;
  stopGesture();
  robotMode = m;
  personalityLastActivity = millis();
  personalityMoodUntil = 0;
  if (m == MODE_AI) { currentExpression = HAPPY; setMsg("AI MODE"); }
  else { currentExpression = THINKING; setMsg("MANUAL MODE"); }
  moodStart = millis();
}

// ==========================================
// IDENTITAS & NVS
// ==========================================
void buildRobotId() {
  uint64_t chipId = ESP.getEfuseMac();
  char b[20];
  snprintf(b, sizeof(b), "NR-%04X%08X", (uint16_t)(chipId >> 32), (uint32_t)chipId);
  robotId = String(b);
}

void generateLinkKey() {
  for (int i = 0; i < 16; i++) linkKey[i] = (uint8_t)(esp_random() & 0xFF);
  linkKeyHex = bytesToHex(linkKey, 16);
  robotPrefs.putString("link_key", linkKeyHex);
}

void loadLinkKey() {
  linkKeyHex = robotPrefs.getString("link_key", "");
  if (!hexToBytes(linkKeyHex, linkKey, 16)) generateLinkKey();
}

void loadRobotIdentity() {
  robotPrefs.begin(PREF_NAMESPACE, false);

  robotName = robotPrefs.getString("robot_name", DEFAULT_ROBOT_NAME);
  robotName.trim();
  if (robotName.length() == 0) { robotName = DEFAULT_ROBOT_NAME; robotPrefs.putString("robot_name", robotName); }

  buildRobotId();
  if (robotPrefs.getString("device_id", "") != robotId) robotPrefs.putString("device_id", robotId);

  deviceProfile = robotPrefs.getString("profile", DEFAULT_PROFILE);
  if (deviceProfile.length() == 0) { deviceProfile = DEFAULT_PROFILE; robotPrefs.putString("profile", deviceProfile); }

  savedAutoIdle = robotPrefs.getBool("auto_idle", true);
  autoIdle = savedAutoIdle;
  autoGesture = robotPrefs.getBool("auto_gest", true);

  sscBaud = robotPrefs.getUInt("ssc_baud", SSC_DEFAULT_BAUD);
  svCh  = robotPrefs.getInt("sv_ch", 1);
  svMin = robotPrefs.getInt("sv_min", 1000);
  svMax = robotPrefs.getInt("sv_max", 2000);
  svCtr = robotPrefs.getInt("sv_ctr", 1500);
  if (svCh < 1 || svCh > 32) svCh = 1;
  if (svMin < 500 || svMax > 2500 || svMin >= svMax) { svMin = 1000; svMax = 2000; }
  svCtr = constrain(svCtr, svMin, svMax);
  svPos = svCtr;

  loadLinkKey();

#if ENABLE_WIFI
  wifiSsid = robotPrefs.getString("wifi_ssid", "");
  wifiPass = robotPrefs.getString("wifi_pass", "");
  wifiConfigured = wifiSsid.length() > 0;
#endif
}

bool saveRobotName(String n) {
  n.trim();
  if (n.length() == 0 || n.length() > 16) return false;
  for (unsigned int i = 0; i < n.length(); i++) if ((uint8_t)n[i] < 32 || (uint8_t)n[i] > 126) return false;
  if (robotPrefs.putString("robot_name", n) == 0) return false;
  robotName = n;
  return true;
}

bool saveDeviceProfile(String p) {
  p.trim(); p.toLowerCase();
  if (p.length() == 0 || p.length() > 16) return false;
  for (unsigned int i = 0; i < p.length(); i++) {
    char c = p[i];
    if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_' || c == '-')) return false;
  }
  if (robotPrefs.putString("profile", p) == 0) return false;
  deviceProfile = p;
  return true;
}

bool saveAutoIdleSetting(bool en) {
  if (robotPrefs.putBool("auto_idle", en) == 0) return false;
  savedAutoIdle = en;
  autoIdle = en;
  if (en) { currentExpression = NORMAL; gazeX = gazeY = 0; moodStart = millis(); }
  return true;
}

void saveServoConfig() {
  robotPrefs.putInt("sv_ch", svCh);
  robotPrefs.putInt("sv_min", svMin);
  robotPrefs.putInt("sv_max", svMax);
  robotPrefs.putInt("sv_ctr", svCtr);
}

void printRobotIdentity() {
  out->println();
  out->println("===== DEVICE IDENTITY =====");
  out->print("ROBOT NAME : "); out->println(robotName);
  out->print("ROBOT ID   : "); out->println(robotId);
  out->print("BLUETOOTH  : "); out->println(btName);
  out->print("FIRMWARE   : "); out->println(FIRMWARE);
  out->print("PROFILE    : "); out->println(deviceProfile);
  out->println("===========================");
}

void printMemoryStatus() {
  out->println();
  out->println("===== PERMANENT LOCAL MEMORY =====");
  out->print("NVS NAMESPACE : "); out->println(PREF_NAMESPACE);
  out->print("AUTO IDLE CFG : "); out->println(savedAutoIdle ? "ON" : "OFF");
  out->print("AUTO GESTURE  : "); out->println(autoGesture ? "ON" : "OFF");
  out->print("SSC BAUD      : "); out->println(sscBaud);
  out->print("SERVO CH      : "); out->println(svCh);
  out->print("SERVO LIMIT   : "); out->print(svMin); out->print(" - "); out->println(svMax);
  out->print("SERVO CENTER  : "); out->println(svCtr);
  out->print("GYRO OFFSET   : "); out->print(gyroOffX, 3); out->print(" / "); out->print(gyroOffY, 3);
  out->print(" / "); out->println(gyroOffZ, 3);
  out->println("LINK KEY      : TERSIMPAN (lihat: pairkey, hanya USB)");
  out->println("==================================");
}

void printStatus() {
  out->println();
  out->println("===== STATUS =====");
  out->print("MODE       : "); out->println(modeName());
  out->print("EXPRESSION : "); out->println(EXPRESSION_NAMES[currentExpression]);
  out->print("SERVO      : "); out->println(emergencyStopLatched ? "E-STOP LATCHED" : (servoEnabled ? "ENABLED" : "DISABLED"));
  out->print("  channel  : "); out->println(svCh);
  out->print("  posisi   : "); out->println(svPos);
  out->print("  batas    : "); out->print(svMin); out->print(" - "); out->println(svMax);
  out->print("  gerakan  : "); out->println(gestureBusy() ? GESTURES[gestIdx].name : "-");
  out->print("SSC        : "); out->print(sscStatusText());
  out->print(" (baud "); out->print(sscBaud); out->print(", sent "); out->print(sscSent);
  out->print(", ok "); out->print(sscOkCount); out->println(")");
  out->print("IMU        : "); out->print(imuReady ? "OK" : "TIDAK ADA");
  out->print(" (gyro offset "); out->print(gyroOffX, 2); out->print(" / "); out->print(gyroOffY, 2);
  out->print(" / "); out->print(gyroOffZ, 2); out->println(")");
  out->println("==================");
}


// ==========================================
// SYSTEM HEALTH MONITOR v1.7.0 (dipertahankan pada v1.8.0)
// Hanya membaca status; tidak mengubah mode atau menggerakkan servo.
// ==========================================
void printHealth() {
  const unsigned long now = millis();
  out->println();
  out->println("========== NARAYAN SYSTEM HEALTH ==========");
  out->print("Firmware       : "); out->println(FIRMWARE);
  out->print("Uptime         : "); out->print(now / 1000UL); out->println(" detik");
  out->print("Free heap      : "); out->print(ESP.getFreeHeap()); out->println(" byte");
  out->print("E-STOP         : "); out->println(emergencyStopLatched ? "AKTIF (LATCHED)" : "NORMAL");
  out->print("Servo output   : "); out->println(servoEnabled ? "ENABLED" : "DISABLED");

  out->print("OLED           : "); out->println(oledReady ? "READY" : "TIDAK TERDETEKSI");
  out->print("MPU6050        : ");
  if (!imuReady) out->println("TIDAK TERDETEKSI");
  else if (imuCalibrating) out->println("KALIBRASI");
  else if (imuLastUpdate == 0) out->println("READY / MENUNGGU PEMBACAAN");
  else {
    out->print("AKTIF, data "); out->print((now - imuLastUpdate) / 1000UL); out->println(" detik lalu");
  }

  out->print("GNSS TEL0157   : ");
  if (!gnssReady) out->println("TIDAK TERDETEKSI");
  else if (!gnssDataValid) {
    out->print("READY, BELUM FIX ("); out->print(gnssSatellites); out->println(" satelit)");
  } else {
    out->print("FIX VALID, "); out->print(gnssSatellites);
    out->print(" satelit, data "); out->print((now - gnssLastRead) / 1000UL);
    out->println(" detik lalu");
  }

  out->print("NTP / JAM WIB  : "); out->println(clockValid ? "VALID" : "BELUM SINKRON");
#if ENABLE_WIFI
  out->print("WiFi           : ");
  if (!wifiConfigured) out->println("BELUM DIKONFIGURASI");
  else if (WiFi.status() == WL_CONNECTED) {
    out->print("CONNECTED, RSSI "); out->print(WiFi.RSSI());
    out->print(" dBm, IP "); out->println(WiFi.localIP());
  } else out->println("DISCONNECTED");
#else
  out->println("WiFi           : NONAKTIF DI FIRMWARE");
#endif

  out->print("HP Bluetooth   : "); out->println(btConnected ? "TERHUBUNG" : "TIDAK TERHUBUNG");

  out->print("SSC            : "); out->print(sscStatusText());
  out->print(" | command sent "); out->print(sscSent);
  out->print(" | reply OK "); out->println(sscOkCount);
  if (sscOkCount > 0) {
    out->print("SSC last reply : "); out->print((now - lastSscOk) / 1000UL);
    out->println(" detik lalu");
  } else if (sscSent == 0) {
    out->println("SSC note       : belum ada perintah gerak sejak boot");
  } else {
    out->println("SSC note       : belum menerima balasan OK sejak boot");
  }
  out->println("==========================================");
}

// ==========================================
// PROTOKOL @URMK
// ==========================================
#if ENABLE_WIFI
bool wifiIsConnected() { return WiFi.status() == WL_CONNECTED; }
String liveSsid() { return WiFi.SSID(); }
String liveIp()   { return WiFi.localIP().toString(); }
int    liveRssi() { return WiFi.RSSI(); }
const char* wifiStateText() {
  if (!wifiConfigured) return "NOT SET";
  return wifiIsConnected() ? "CONNECTED" : "DISCONNECTED";
}
bool tcpClientAlive() {
  int fd = tcpClient.fd();
  if (fd < 0) return false;
  uint8_t b;
  int r = recv(fd, &b, 1, MSG_PEEK | MSG_DONTWAIT);
  if (r > 0) return true;
  if (r == 0) return false;
  return (errno == EWOULDBLOCK || errno == EAGAIN);
}
bool urmkAppConnected() { return serversStarted && wifiIsConnected() && tcpClientAlive(); }
#else
bool wifiIsConnected() { return false; }
String liveSsid() { return "-"; }
String liveIp()   { return "-"; }
int    liveRssi() { return 0; }
const char* wifiStateText() { return "DISABLED"; }
bool urmkAppConnected() { return false; }
#endif

String buildInfoJson() {
  String j = "{\"ok\":true,\"proto\":";
  j += String(URMK_PROTO);
  j += ",\"device\":\"narayan-humanoid-esp32\",\"robot_id\":\"";
  j += robotId;
  j += "\",\"name\":\"" + jsonEscape(robotName);
  j += "\",\"fw\":\"" + String(FIRMWARE);
  j += "\",\"profile\":\"" + jsonEscape(deviceProfile);
  j += "\",\"auto_idle\":" + String(savedAutoIdle ? "true" : "false");
  j += ",\"expression\":\"" + String(EXPRESSION_NAMES[currentExpression]);
  j += "\",\"robot_mode\":\"" + String(modeName());
  j += "\",\"uptime_s\":" + String((unsigned long)(millis() / 1000UL));
  j += ",\"heap\":" + String((unsigned long)ESP.getFreeHeap());
  j += ",\"channel\":\"" + String(channelName(currentChannel));
  j += "\",\"servo\":{\"ch\":" + String(svCh);
  j += ",\"pos\":" + String(svPos);
  j += ",\"min\":" + String(svMin);
  j += ",\"max\":" + String(svMax);
  j += ",\"enabled\":" + String(servoEnabled ? "true" : "false");
  j += ",\"ssc\":\"" + String(sscStatusText());
  j += "\",\"baud\":" + String(sscBaud) + "}";
#if ENABLE_WIFI
  j += ",\"wifi\":{\"enabled\":true,\"configured\":" + String(wifiConfigured ? "true" : "false");
  j += ",\"connected\":" + String(wifiIsConnected() ? "true" : "false");
  if (wifiIsConnected()) {
    j += ",\"ip\":\"" + WiFi.localIP().toString();
    j += "\",\"rssi\":" + String(WiFi.RSSI());
    j += ",\"tcp_port\":" + String(TCP_PORT);
  }
  j += "}";
#else
  j += ",\"wifi\":{\"enabled\":false}";
#endif
  j += "}";
  return j;
}

void sendUrmk(const String& json) { out->print("@URMK "); out->println(json); }

void urmkError(const char* code) {
  String j = "{\"ok\":false,\"err\":\"";
  j += code;
  j += "\"}";
  sendUrmk(j);
}

// urmk.auth <nonce_hex> -> HMAC-SHA256(link_key, "URMK1|<robot_id>|<nonce_hex>")
void urmkAuth(String nonce) {
  nonce.trim(); nonce.toLowerCase();
  if (nonce.length() < 16 || nonce.length() > 64 || !isHexString(nonce)) { urmkError("bad_nonce"); return; }
  if (millis() - lastAuth < 150) { urmkError("too_fast"); return; }
  lastAuth = millis();

  String msg = "URMK1|" + robotId + "|" + nonce;
  uint8_t digest[32];
  if (!hmacSha256(linkKey, 16, (const uint8_t*)msg.c_str(), msg.length(), digest)) { urmkError("crypto_fail"); return; }

  String j = "{\"ok\":true,\"robot_id\":\"" + robotId + "\",\"nonce\":\"" + nonce;
  j += "\",\"proof\":\"" + bytesToHex(digest, 32) + "\"}";
  sendUrmk(j);
}

// ==========================================
// WIFI
// ==========================================
#if ENABLE_WIFI
void startWifiConnect() {
  if (!wifiConfigured) return;
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(wifiSsid.c_str(), wifiPass.c_str());
  lastWifiTry = millis();
}

void startNetworkServers() {
  tcpServer.begin();
  udp.begin(UDP_PORT);
  serversStarted = true;
}

void updateWifi() {
  const bool connectedNow = (WiFi.status() == WL_CONNECTED);
  if (!emotionWifiStateKnown) {
    emotionWifiWasConnected = connectedNow;
    emotionWifiStateKnown = true;
  } else if (connectedNow != emotionWifiWasConnected) {
    emotionWifiWasConnected = connectedNow;
    if (connectedNow) emotionPost(HAPPY, EMO_CONNECTIVITY, 3000UL, "WIFI TERHUBUNG");
    else emotionPost(SORRY, EMO_CONNECTIVITY, 4000UL, "WIFI TERPUTUS");
  }
  if (WiFi.status() != WL_CONNECTED && tcpClient.fd() >= 0) { tcpClient.stop(); tcpBuffer = ""; }
  if (!wifiConfigured) return;
  if (WiFi.status() == WL_CONNECTED) {
    if (!clockNtpStarted) clockStartNtp();
    if (!serversStarted) startNetworkServers();
  } else if (millis() - lastWifiTry > 15000UL) {
    WiFi.disconnect();
    startWifiConnect();
  }
}

void enableTcpKeepAlive(WiFiClient& c) {
  int fd = c.fd();
  if (fd < 0) return;
  int on = 1, idle = 5, intvl = 2, cnt = 3;
  setsockopt(fd, SOL_SOCKET, SO_KEEPALIVE, &on, sizeof(on));
  setsockopt(fd, IPPROTO_TCP, TCP_KEEPIDLE, &idle, sizeof(idle));
  setsockopt(fd, IPPROTO_TCP, TCP_KEEPINTVL, &intvl, sizeof(intvl));
  setsockopt(fd, IPPROTO_TCP, TCP_KEEPCNT, &cnt, sizeof(cnt));
}

void printWifiStatus() {
  out->println("===== WIFI =====");
  out->print("CONFIGURED : "); out->println(wifiConfigured ? "YES" : "NO");
  if (wifiConfigured) { out->print("SSID       : "); out->println(wifiSsid); }
  out->print("STATUS     : "); out->println(wifiIsConnected() ? "CONNECTED" : "NOT CONNECTED");
  if (wifiIsConnected()) {
    out->print("IP         : "); out->println(WiFi.localIP());
    out->print("RSSI       : "); out->println(WiFi.RSSI());
    out->print("TCP / UDP  : "); out->print(TCP_PORT); out->print(" / "); out->println(UDP_PORT);
  }
  out->print("APP URMK   : "); out->println(urmkAppConnected() ? "CONNECTED" : "DISCONNECTED");
  out->println("================");
}

// setwifi <ssid>|<password>
bool saveWifiCredentials(String arg) {
  int sep = arg.indexOf('|');
  if (sep < 1) return false;
  String ssid = arg.substring(0, sep);
  String pass = arg.substring(sep + 1);
  ssid.trim();
  if (ssid.length() == 0 || ssid.length() > 32 || pass.length() > 63) return false;
  if (pass.length() > 0 && pass.length() < 8) return false;
  if (robotPrefs.putString("wifi_ssid", ssid) == 0) return false;
  robotPrefs.putString("wifi_pass", pass);
  wifiSsid = ssid; wifiPass = pass; wifiConfigured = true;
  startWifiConnect();
  return true;
}

void clearWifiCredentials() {
  robotPrefs.remove("wifi_ssid");
  robotPrefs.remove("wifi_pass");
  wifiSsid = ""; wifiPass = ""; wifiConfigured = false;
  tcpClient.stop(); tcpBuffer = "";
  WiFi.disconnect(true);
}

void handleUdpDiscovery() {
  if (!serversStarted) return;
  int size = udp.parsePacket();
  if (size <= 0) return;
  char buf[32];
  int n = udp.read(buf, sizeof(buf) - 1);
  if (n < 0) n = 0;
  buf[n] = 0;
  if (strncmp(buf, "URMK?", 5) == 0) {
    currentChannel = CH_WIFI;
    String j = buildInfoJson();
    udp.beginPacket(udp.remoteIP(), udp.remotePort());
    udp.print("@URMK ");
    udp.print(j);
    udp.endPacket();
  }
}

void acceptTcp() {
  WiFiClient nc = tcpServer.available();
  if (!nc) return;
  if (tcpClientAlive()) { nc.stop(); return; }     // satu aplikasi pada satu waktu
  tcpClient = nc;
  tcpBuffer = "";
  tcpClient.setNoDelay(true);
  enableTcpKeepAlive(tcpClient);
}
#endif

// ==========================================
// TAMPILAN WAJAH
// ==========================================
// Opening OLED: visual only; does not change robot control or Bluetooth.
void bootCenter(const String &s, int y, uint8_t size) {
  display.setTextSize(size);
  int16_t x, yy; uint16_t w, h;
  display.getTextBounds(s.c_str(), 0, 0, &x, &yy, &w, &h);
  int left = (SCREEN_WIDTH - (int)w) / 2;
  display.setCursor(left < 0 ? 0 : left, y);
  display.print(s);
}
void showBootScreen() {
  if (!oledReady) return;
  display.setTextWrap(false);
  display.setTextColor(SSD1306_WHITE);
  // Page 1: brand
  display.clearDisplay();
  bootCenter("VOLIOFUN", 9, 2);
  display.drawFastHLine(15, 29, 98, SSD1306_WHITE);
  bootCenter("AI ROBOTICS", 37, 1);
  bootCenter("SYSTEM BOOT", 50, 1);
  display.display(); delay(1000);
  // Page 2: identity (uses saved robot name)
  display.clearDisplay();
  bootCenter("ROBOT IDENTITY", 3, 1);
  bootCenter(robotName, 18, robotName.length() > 10 ? 1 : 2);
  bootCenter("v1.9.20.1", 39, 1);
  bootCenter(String("ID: ") + robotId.substring(3, 7), 52, 1);
  display.display(); delay(1000);
  // Page 3: actual status flags, not simulated hardware tests
  display.clearDisplay();
  bootCenter("SYSTEM STATUS", 0, 1);
  display.setTextSize(1);
  display.setCursor(3, 13); display.print("OLED: OK");
  display.setCursor(3, 23); display.print("IMU: "); display.print(imuReady ? "OK" : "NOT FOUND");
  display.setCursor(3, 33); display.print("BT: "); display.print(btConnected ? "CONNECTED" : "WAIT HP");
  display.drawRect(4, 49, 120, 10, SSD1306_WHITE);
  for (int i=0; i<=10; ++i) {
    display.fillRect(6, 51, i*11, 6, SSD1306_WHITE);
    display.display(); delay(65);
  }
  // Page 4: developer credit
  display.clearDisplay();
  bootCenter("DEVELOPED BY", 8, 1);
  bootCenter("VOLIOFUN", 23, 2);
  bootCenter("AI ROBOTICS", 46, 1);
  display.display(); delay(1000);
  // Normal face resumes in the existing loop.
  display.clearDisplay();
  display.display();
}

void eyeRect(int x, int y, int w, int h, int r) { display.fillRoundRect(x, y, w, h, r, SSD1306_WHITE); }
void pupil(int cx, int cy, int r) { display.fillCircle(cx + gazeX, cy + gazeY, r, SSD1306_BLACK); }
void thickLine(int x0, int y0, int x1, int y1) {
  display.drawLine(x0, y0, x1, y1, SSD1306_WHITE);
  display.drawLine(x0, y0 + 1, x1, y1 + 1, SSD1306_WHITE);
}

void drawFace() {
  if (!oledReady) return;
  const int LX = 20, RX = 73, EY = 8, EW = 35, EH = 30;
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  switch (currentExpression) {
    case NORMAL:
      if (blinking) {
        display.drawLine(LX, EY + 15, LX + EW, EY + 15, SSD1306_WHITE);
        display.drawLine(RX, EY + 15, RX + EW, EY + 15, SSD1306_WHITE);
      } else {
        eyeRect(LX, EY, EW, EH, 11); eyeRect(RX, EY, EW, EH, 11);
        pupil(LX + 17, EY + 15, 6); pupil(RX + 17, EY + 15, 6);
      }
      display.drawLine(54, 48, 74, 48, SSD1306_WHITE);
      break;

    case HAPPY:
      thickLine(LX, EY + 26, LX + 17, EY + 6); thickLine(LX + 17, EY + 6, LX + 35, EY + 26);
      thickLine(RX, EY + 26, RX + 17, EY + 6); thickLine(RX + 17, EY + 6, RX + 35, EY + 26);
      display.drawLine(52, 44, 58, 50, SSD1306_WHITE);
      display.drawLine(58, 50, 70, 50, SSD1306_WHITE);
      display.drawLine(70, 50, 76, 44, SSD1306_WHITE);
      break;

    case SORRY:
      eyeRect(LX, EY + 10, EW, 22, 9); eyeRect(RX, EY + 10, EW, 22, 9);
      pupil(LX + 17, EY + 21, 5); pupil(RX + 17, EY + 21, 5);
      display.drawLine(LX, EY + 9, LX + EW, EY + 1, SSD1306_WHITE);
      display.drawLine(RX, EY + 1, RX + EW, EY + 9, SSD1306_WHITE);
      display.drawLine(52, 50, 58, 44, SSD1306_WHITE);
      display.drawLine(58, 44, 70, 44, SSD1306_WHITE);
      display.drawLine(70, 44, 76, 50, SSD1306_WHITE);
      break;

    case ANGRY:
      eyeRect(LX, EY + 4, EW, EH - 2, 8); eyeRect(RX, EY + 4, EW, EH - 2, 8);
      display.fillTriangle(LX - 1, EY + 3, LX + EW + 1, EY + 3, LX + EW + 1, EY + 19, SSD1306_BLACK);
      display.fillTriangle(RX - 1, EY + 3, RX + EW + 1, EY + 3, RX - 1, EY + 19, SSD1306_BLACK);
      pupil(LX + 17, EY + 24, 5); pupil(RX + 17, EY + 24, 5);
      display.drawLine(52, 48, 58, 45, SSD1306_WHITE);
      display.drawLine(58, 45, 64, 48, SSD1306_WHITE);
      display.drawLine(64, 48, 70, 45, SSD1306_WHITE);
      display.drawLine(70, 45, 76, 48, SSD1306_WHITE);
      break;

    case SURPRISED:
      eyeRect(LX, EY, EW, EH, 11); eyeRect(RX, EY + 6, EW, EH - 6, 9);
      pupil(LX + 17, EY + 15, 6); pupil(RX + 17, EY + 18, 5);
      display.drawLine(RX, EY + 1, RX + EW, EY - 3, SSD1306_WHITE);
      display.drawCircle(64, 48, 3, SSD1306_WHITE);
      break;

    case SLEEPY:
      eyeRect(LX, EY, EW, EH, 11); eyeRect(RX, EY, EW, EH, 11);
      display.fillRect(LX - 1, EY - 1, EW + 2, 17, SSD1306_BLACK);
      display.fillRect(RX - 1, EY - 1, EW + 2, 17, SSD1306_BLACK);
      display.drawLine(LX, EY + 16, LX + EW, EY + 16, SSD1306_WHITE);
      display.drawLine(RX, EY + 16, RX + EW, EY + 16, SSD1306_WHITE);
      pupil(LX + 17, EY + 24, 4); pupil(RX + 17, EY + 24, 4);
      display.setTextSize(1); display.setCursor(112, 0); display.print("zZ");
      display.drawLine(58, 48, 70, 48, SSD1306_WHITE);
      break;

    case THINKING: {
      eyeRect(LX, EY, EW, EH, 11); eyeRect(RX, EY, EW, EH, 11);
      display.fillCircle(LX + 25, EY + 8, 6, SSD1306_BLACK);
      display.fillCircle(RX + 25, EY + 8, 6, SSD1306_BLACK);
      for (int i = 0; i < 3; i++) display.fillCircle(54 + i * 10, 48, (i == thinkFrame % 3) ? 3 : 1, SSD1306_WHITE);
      break;
    }

    case BLINK:
      display.drawLine(LX, EY + 15, LX + EW, EY + 15, SSD1306_WHITE);
      display.drawLine(RX, EY + 15, RX + EW, EY + 15, SSD1306_WHITE);
      display.drawLine(55, 48, 73, 48, SSD1306_WHITE);
      break;

    case SLEEP:
      display.drawLine(LX, EY + 18, LX + EW, EY + 18, SSD1306_WHITE);
      display.drawLine(RX, EY + 18, RX + EW, EY + 18, SSD1306_WHITE);
      display.setTextSize(1); display.setCursor(92, 0); display.print("Zzz");
      display.drawLine(58, 49, 70, 49, SSD1306_WHITE);
      break;

    case THANKS:
      eyeRect(LX, EY + 4, EW, EH - 4, 11); eyeRect(RX, EY + 4, EW, EH - 4, 11);
      pupil(LX + 17, EY + 19, 5); pupil(RX + 17, EY + 19, 5);
      display.drawLine(52, 45, 58, 51, SSD1306_WHITE);
      display.drawLine(58, 51, 70, 51, SSD1306_WHITE);
      display.drawLine(70, 51, 76, 45, SSD1306_WHITE);
      display.drawPixel(16, 4, SSD1306_WHITE); display.drawPixel(111, 4, SSD1306_WHITE);
      break;
  }

  if (buzzerTalking) {
    display.fillRect(46, 40, 36, 14, SSD1306_BLACK);
    int h = voiceInSyllable ? 8 + (millis() / 90) % 5 : 3;
    display.fillRoundRect(54, 47 - h / 2, 20, h, h / 2, SSD1306_WHITE);
  }

  // pesan singkat di bawah
  if (millis() < msgUntil && msgText[0]) {
    display.fillRect(0, 54, 128, 10, SSD1306_WHITE);
    display.setTextColor(SSD1306_BLACK);
    display.setTextSize(1);
    int w = strlen(msgText) * 6;
    display.setCursor((128 - w) / 2 > 0 ? (128 - w) / 2 : 0, 55);
    display.print(msgText);
    display.setTextColor(SSD1306_WHITE);
  }
  display.display();
}

// ==========================================
// PERINTAH
// ==========================================
void printHelp() {
  out->println("FACE : normal mikir maaf kedip ngantuk senang kaget tidur makasih marah");
  out->println("GAZE : lookleft lookright center idle");
  out->println("INFO : identity memory status health wifi");
  out->println("URMK : urmk.hello | urmk.info | urmk.auth <nonce_hex>");
  if (currentChannel == CH_USB) {
    out->println("SERVO: servo <pos> | servo center | do <wave|nod|shake|sweep|peek|droop|think>");
    out->println("       servoch <1-32> | servolimit <min> <max> | servocenter <pos>");
    out->println("       servoon | servooff | emergencyreset | autogesture on|off | mode ai|manual");
    out->println("SSC  : sscbaud <4800..115200> (sisi ESP32) | group <n> [kali] | groupstop");
    out->println("       ssc <batch aman> contoh: ssc #1P1500T500#2P1500T500 (ikut batas servolimit)");
    out->println("RENAME: setname <nama> | setprofile <n> | setidle on|off");
    out->println("WIFI : setwifi <ssid>|<password> , clearwifi");
    out->println("LINK : pairkey , resetkey");
    out->println("IMU  : imu | imustatus | imucal (robot harus DIAM) | imuclear");
    out->println("PERSONALITY: personality on | personality off | personality status");
    out->println("SOUND: beep | talk | vrltest | sound on|off (bahasa robot VRL)");
    out->println("GNSS : gps | gpssave <nama> | gpslist | gpslock <radius_m> | gpsunlock");
    out->println("JAM  : time | hourly on|off | prayer on|off (WIB, NTP + koordinat GNSS)");
    out->println("HEALTH: health (monitor kondisi sistem, read-only) | EMOTION: event ekspresi otomatis v1.8.1");
  } else {
    out->println("(servo & konfigurasi hanya lewat USB / PS4)");
  }
  out->println("JELAJAH: explore [detik] | explorestop | jalan on|off");
  out->println("RODA : motoron | motoroff | drive <x> <y> [ms] | motorstop | motor | motorspeed | motortrim <L> <R> | motorinvert l|r | motortest");
  out->println("HP   : estop | goto <nama> | gotostop | page face|status|identity|imu|gps|clock|phone");
  out->println("HELP : help");
}

bool requireTrusted() {          // USB atau HP
  if (currentChannel == CH_USB || currentChannel == CH_BT) return true;
  out->println("DENIED: USB/BT ONLY");
  return false;
}

bool requireUsb() {
  if (currentChannel == CH_USB) return true;
  out->println("DENIED: USB ONLY");
  return false;
}

void handleCommand(String command, int channelValue, Print* replyTo) {
  Channel ch = (Channel)channelValue;
  out = replyTo;
  currentChannel = ch;
  command.trim();
  if (command.length() == 0) return;

  String lc = command; lc.toLowerCase();
  String cmd = lc, argRaw = "";
  int sp = command.indexOf(' ');
  if (sp > 0) { cmd = lc.substring(0, sp); argRaw = command.substring(sp + 1); argRaw.trim(); }
  String argLc = argRaw; argLc.toLowerCase();

  // ---- URMK (semua jalur) ----
  if (cmd == "urmk.hello" || cmd == "urmk.info") { sendUrmk(buildInfoJson()); return; }
  if (cmd == "urmk.auth") { urmkAuth(argRaw); return; }

  // ---- Wajah (semua jalur; dari WiFi hanya mengubah wajah, TIDAK menggerakkan servo) ----
  for (int i = 0; i < EXPRESSION_COUNT; i++) {
    if (cmd == EXPRESSION_NAMES[i]) {
      setExpression((Expression)i, ch != CH_WIFI);
      if (ch == CH_WIFI) emotionPost(THINKING, EMO_INTERACTION, 1800UL, "PERINTAH DITERIMA");
      out->print("EXPR: "); out->println(EXPRESSION_NAMES[i]);
      return;
    }
  }
  if (cmd == "lookleft")  { gazeX = -8; gazeY = 0; gazeHoldUntil = millis() + 5000; out->println("GAZE: LEFT"); return; }
  if (cmd == "lookright") { gazeX = 8;  gazeY = 0; gazeHoldUntil = millis() + 5000; out->println("GAZE: RIGHT"); return; }
  if (cmd == "center")    { gazeX = 0;  gazeY = 0; gazeHoldUntil = millis() + 5000; out->println("GAZE: CENTER"); return; }
  if (cmd == "idle")      { gazeHoldUntil = 0; out->println("GAZE: AUTO"); return; }

  // ---- Kanal percakapan khusus: teks tidak pernah dieksekusi sebagai command lain ----
  // Tersedia melalui USB dan WiFi. Maksimum teks dibatasi dan kontrol karakter dibuang.
  if (cmd == "chat") {
    String safeText = argRaw;
    safeText.replace("\r", " "); safeText.replace("\n", " ");
    if (safeText.length() > 180) safeText.remove(180);
    for (unsigned int i = 0; i < safeText.length(); i++) {
      if ((uint8_t)safeText[i] < 32 || (uint8_t)safeText[i] == 127) safeText.setCharAt(i, ' ');
    }
    safeText.trim();
    if (!safeText.length()) { out->println("CHAT: EMPTY"); return; }
    emotionPost(THINKING, EMO_INTERACTION, 2200UL, "MEMBACA PESAN...");
    out->print("@NARAYAN {\"type\":\"chat_received\",\"chars\":");
    out->print(safeText.length()); out->println("}");
    return;
  }
  if (cmd == "say") {
    String safeText = argRaw;
    safeText.replace("\r", " "); safeText.replace("\n", " ");
    if (safeText.length() > 120) safeText.remove(120);
    for (unsigned int i = 0; i < safeText.length(); i++) {
      if ((uint8_t)safeText[i] < 32 || (uint8_t)safeText[i] == 127) safeText.setCharAt(i, ' ');
    }
    safeText.trim();
    if (!safeText.length()) { out->println("SAY: EMPTY"); return; }
    // Audio menerima teks utuh (maks. 95 karakter di antrean VRL).
    // OLED tetap dibatasi 21 karakter agar tata letak lama tidak berubah.
    buzzerSpeakText(V_NORMAL, safeText.c_str());
    if (safeText.length() > 21) safeText.remove(21);
    setMsg(safeText.c_str());
    out->println("SAY: OLED PREVIEW SHOWN");
    return;
  }

  if (cmd == "estop") { emergencyStopNow(channelName(ch)); out->println("E-STOP AKTIF"); return; }
  if (cmd == "goto") { if (requireTrusted()) startGoto(argRaw); return; }
  if (cmd == "gotostop") { if (requireTrusted()) { gotoIndex = -1; navUntil = 0; out->println("GOTO: STOP"); } return; }
  if (cmd == "page") { showPage(argLc); return; }
  if (cmd == "help" || cmd == "?") { printHelp(); return; }
  if (cmd == "identity") { printRobotIdentity(); return; }
  if (cmd == "status")   { printStatus(); return; }
  if (cmd == "health")   { printHealth(); return; }
  if (cmd == "personality") {
    if (!requireUsb()) return;
    if (argLc == "on") {
      personalityEnabled = true;
      personalityLastActivity = millis();
      personalityMoodUntil = 0;
      currentExpression = NORMAL;
      moodStart = millis();
      out->println("PERSONALITY: ON");
    } else if (argLc == "off") {
      personalityEnabled = false;
      personalityMoodUntil = 0;
      currentExpression = NORMAL;
      moodStart = millis();
      out->println("PERSONALITY: OFF");
    } else {
      out->print("PERSONALITY: "); out->println(personalityEnabled ? "ON" : "OFF");
      out->print("IDLE DETIK: "); out->println((millis() - personalityLastActivity) / 1000UL);
      out->print("SHAKE COUNT: "); out->println(personalityShakeCount);
    }
    return;
  }
  if (cmd == "time") {
    struct tm ti;
    if (!getLocalClock(ti)) out->println("JAM BELUM TERSINKRON. Sambungkan Wi-Fi untuk NTP.");
    else {
      out->print("WIB: "); out->println(clockText());
      out->print("Tanggal: "); out->print(ti.tm_mday); out->print("-");
      out->print(ti.tm_mon+1); out->print("-"); out->println(ti.tm_year+1900);
      prayerRefresh(ti);
      if (todayPrayer.valid) {
        out->print("Subuh "); out->print(formatPrayerMinute(todayPrayer.fajr));
        out->print(" | Dzuhur "); out->print(formatPrayerMinute(todayPrayer.dhuhr));
        out->print(" | Ashar "); out->print(formatPrayerMinute(todayPrayer.asr));
        out->print(" | Maghrib "); out->print(formatPrayerMinute(todayPrayer.maghrib));
        out->print(" | Isya "); out->println(formatPrayerMinute(todayPrayer.isha));
      } else out->println("Waktu sholat menunggu koordinat GNSS valid.");
    }
    return;
  }
  if (cmd == "hourly") {
    if (!requireUsb()) return;
    hourlyNotifyEnabled = (argLc == "on");
    out->print("NOTIF JAM: "); out->println(hourlyNotifyEnabled ? "ON (09,12,15,18,21)" : "OFF");
    return;
  }
  if (cmd == "prayer") {
    if (!requireUsb()) return;
    prayerNotifyEnabled = (argLc == "on");
    out->print("NOTIF SHOLAT: "); out->println(prayerNotifyEnabled ? "ON" : "OFF");
    return;
  }
  if (cmd == "sound") {
    if (!requireTrusted()) return;
    voiceEnabled = argLc != "off";
    if (!voiceEnabled) { audioStop(); buzzerTalking = false; }
    robotPrefs.putBool("voice", voiceEnabled);
    out->println(voiceEnabled ? "SOUND: ON" : "SOUND: OFF");
    return;
  }
  if (cmd == "karakter") {
    if (argLc.length()) {
      if (!requireTrusted()) return;
      int found = -1;
      for (int i = 0; i < 4; i++) if (argLc == CHARACTER_NAMES[i]) found = i;
      if (argLc == "auto") { robotPrefs.remove("karakter"); found = strtol(robotId.substring(3, 7).c_str(), nullptr, 16) % 4; }
      else if (found >= 0) robotPrefs.putUChar("karakter", found);
      if (found < 0) { out->println("FORMAT: karakter ceria|penasaran|semangat|kalem|auto"); return; }
      robotCharacter = found;
      nextSpontaneous = millis() + 3000;
    }
    out->print("KARAKTER: "); out->println(CHARACTER_NAMES[robotCharacter]);
    return;
  }
  if (cmd == "spontan") {
    if (!requireTrusted()) return;
    spontaneousEnabled = argLc != "off";
    out->println(spontaneousEnabled ? "SPONTAN: ON" : "SPONTAN: OFF");
    return;
  }
  if (cmd == "beep") { buzzerBeep(1200, 120); out->println("VRL: BEEP"); return; }
  if (cmd == "talk") { buzzerStartTalk(); out->println("VRL: POLA NORMAL"); return; }
  if (cmd == "vrltest") {
    // Demonstrasi beberapa emosi; setiap pola dimasukkan ke antrean audio.
    buzzerSpeak(V_HAPPY, 4);
    buzzerSpeak(V_THINK, 3);
    buzzerSpeakText(V_WOW, "Wah, ada halangan!");
    buzzerSpeak(V_ALERT, 3);
    buzzerSpeak(V_THANKS, 3);
    out->println("VRL: DEMO EMOSI DIMULAI");
    return;
  }
  if (cmd == "gps") { gpsPrintStatus(out); return; }
  if (cmd == "gpslist") { gpsPrintLocations(out); return; }
  if (cmd == "gpssave") { if (!requireTrusted()) return; gpsSaveLocation(argRaw, out); return; }
  if (cmd == "gpslock") { if (!requireTrusted()) return; float r = argRaw.length() ? argRaw.toFloat() : GNSS_DEFAULT_LOCK_RADIUS_M; gpsSetLock(r, out); return; }
  if (cmd == "gpsunlock") { if (!requireTrusted()) return; gpsUnlock(out); return; }
#if ENABLE_WIFI
  if (cmd == "wifi")     { printWifiStatus(); return; }
#else
  if (cmd == "wifi")     { out->println("WIFI DISABLED"); return; }
#endif

  // ---- Roda ----
  if (cmd == "explore") {
    if (!requireTrusted()) return;
    int sec = argRaw.length() ? argRaw.toInt() : 120;
    const char* err = exploreStart(constrain(sec, 15, 900));
    if (err) { out->print("DITOLAK: "); out->println(err); }
    else { setMsg("AYO JALAN-JALAN!"); buzzerSpeakText(V_HAPPY, "Ayo jalan jalan!"); out->println("JELAJAH: MULAI"); }
    return;
  }
  if (cmd == "jalan") {
    if (!requireTrusted()) return;
    autoExplore = argLc == "on";
    robotPrefs.putBool("autoexp", autoExplore);
    out->println(autoExplore ? "JALAN-JALAN OTOMATIS: ON (butuh motoron)" : "JALAN-JALAN OTOMATIS: OFF");
    return;
  }
  if (cmd == "motorstop" || cmd == "explorestop") { exploreStop(false); motorsStop(); out->println("RODA: BERHENTI"); return; }
  if (cmd == "drive") {
    if (!requireTrusted()) return;
    int x = 0, y = 0, ms = 500;
    int n = sscanf(argRaw.c_str(), "%d %d %d", &x, &y, &ms);
    if (n < 2) { out->println("FORMAT: drive <belok -100..100> <maju -100..100> [ms 100..3000]"); return; }
    ms = constrain(ms, 100, 3000);
    if (exploreActive) exploreStop(false);
    if (!motorDriveFor(x, y, ms)) out->println("DITOLAK: roda nonaktif (motoron) atau E-STOP");
    return;
  }
  if (cmd == "motoron") {
    if (!requireTrusted()) return;
    if (emergencyStopLatched) { out->println("DITOLAK: E-STOP aktif"); return; }
    motorsEnabled = true; buzzerSpeakText(V_HAPPY, "Roda aktif!"); out->println("RODA: AKTIF");
    return;
  }
  if (cmd == "motoroff") { if (requireTrusted()) { motorsStop(); motorsEnabled = false; out->println("RODA: NONAKTIF"); } return; }
  if (cmd == "motordebug") {
    if (!requireTrusted()) return;
    motorDebug = argLc != "off";
    out->println(motorDebug ? "MOTORDEBUG: ON (lihat Serial Monitor USB)" : "MOTORDEBUG: OFF");
    return;
  }
  if (cmd == "motor") {
    if (!requireTrusted()) return;
    out->printf("RODA: %s | batas %d%% | kiri %d%% kanan %d%% | balik L=%d R=%d\n",
                motorsEnabled ? "AKTIF" : "NONAKTIF", motorMaxPct, motorCurL, motorCurR, motorInvL, motorInvR);
    out->printf("TRIM PWM: kiri=%d%% kanan=%d%%\n", motorTrimL, motorTrimR);
    return;
  }
  if (cmd == "motorspeed" || cmd == "motortrim" || cmd == "motorinvert" || cmd == "motortest" || cmd == "motorraw") {
    if (!requireUsb()) return;
    if (cmd == "motorspeed") {
      int v = argRaw.toInt();
      if (v < 10 || v > 100) { out->println("FORMAT: motorspeed 10..100"); return; }
      motorMaxPct = v; robotPrefs.putInt("motorMax", v);
      out->printf("BATAS KECEPATAN: %d%%\n", v);
    } else if (cmd == "motortrim") {
      int l = 100, r = 100;
      if (sscanf(argRaw.c_str(), "%d %d", &l, &r) != 2 || l < 50 || l > 150 || r < 50 || r > 150) {
        out->println("FORMAT: motortrim <kiri 50..150> <kanan 50..150> (100 = normal)"); return;
      }
      motorTrimL = l; motorTrimR = r;
      robotPrefs.putInt("trimL", motorTrimL); robotPrefs.putInt("trimR", motorTrimR);
      out->printf("KALIBRASI PWM: kiri=%d%% kanan=%d%%\n", motorTrimL, motorTrimR);
    } else if (cmd == "motorraw") {
      int n = argRaw.toInt();
      if (n < 1 || n > 4) { out->println("FORMAT: motorraw 1..4  (IN1=25 IN2=26 IN3=27 IN4=14)"); return; }
      out->printf("IN%d aktif 1 detik (roda terangkat!)\n", n);
      motorRaw(n);
      out->println("SELESAI");
    } else if (cmd == "motorinvert") {
      if (argLc == "l") { motorInvL = !motorInvL; robotPrefs.putBool("invL", motorInvL); }
      else if (argLc == "r") { motorInvR = !motorInvR; robotPrefs.putBool("invR", motorInvR); }
      else { out->println("FORMAT: motorinvert l|r"); return; }
      out->printf("BALIK ARAH: L=%d R=%d\n", motorInvL, motorInvR);
    } else {
      if (emergencyStopLatched) { out->println("DITOLAK: E-STOP aktif"); return; }
      out->println("TES RODA: angkat roda dari lantai! Mulai..."); motorTest(); out->println("SELESAI");
    }
    return;
  }

  // ---- Selebihnya: USB; HP hanya boleh perintah gerak dasar ----
  bool btAllowed = ch == CH_BT && (cmd == "do" || cmd == "servo" || cmd == "mode" ||
                   cmd == "servoon" || cmd == "servooff" || cmd == "imustatus");
  if (!btAllowed && !requireUsb()) return;

  if (cmd == "memory") { printMemoryStatus(); return; }

  // ---- IMU MPU6050 ----
  if (cmd == "imu") { printImu(); return; }
  if (cmd == "imustatus") { printImuStatus(); return; }
  if (cmd == "imucal") {
    if (imuCalibrating) { out->println("IMU: kalibrasi sedang berjalan"); return; }
    if (!imuReady) imuBegin();
    if (!imuReady) { out->println("IMU: TIDAK TERDETEKSI (cek SDA21/SCL19, VCC 3.3V, alamat 0x68)"); return; }
    imuStartCal();
    return;
  }
  if (cmd == "imuclear") {
    gyroOffX = gyroOffY = gyroOffZ = 0;
    imuSaveOffsets();
    out->println("GYRO OFFSET DIRESET ke 0 (jalankan imucal lagi)");
    return;
  }
  if (imuCalibrating && (cmd == "servo" || cmd == "do" || cmd == "ssc" || cmd == "group")) {
    out->println("IMU SEDANG KALIBRASI - tunggu selesai");
    return;
  }

  // servo <pos> | servo center
  if (cmd == "servo") {
    if (!servoEnabled) { out->println("SERVO DISABLED (ketik: servoon)"); return; }
    stopGesture();
    if (argLc == "center") {
      if (sscMove(svCtr, 600)) out->println("SERVO: CENTER COMMAND SENT");
      else out->println("SERVO: GAGAL DIKIRIM (throttle/kalibrasi/STOP)");
      return;
    }
    int pos = argRaw.toInt();
    if (pos < 500 || pos > 2500) { out->println("ERROR: posisi 500-2500"); return; }
    if (pos < svMin || pos > svMax) { out->print("DIBATASI ke "); out->print(svMin); out->print("-"); out->println(svMax); }
    if (sscMove(pos, 500)) { out->print("SERVO COMMAND SENT: "); out->println(svPos); }
    else out->println("SERVO: GAGAL DIKIRIM (throttle/kalibrasi/STOP)");
    return;
  }

  if (cmd == "do") {
    int g = findGesture(argLc);
    if (g < 0) { out->println("GESTURE: wave nod shake sweep peek droop think"); return; }
    if (!servoEnabled) { out->println("SERVO DISABLED (ketik: servoon)"); return; }
    startGesture(g);
    out->print("DO: "); out->println(argLc);
    return;
  }

  if (cmd == "servoch") {
    int c = argRaw.toInt();
    if (c < 1 || c > 32) { out->println("ERROR: channel 1-32"); return; }
    svCh = c; saveServoConfig();
    out->print("SERVO CH = "); out->println(svCh);
    return;
  }

  if (cmd == "servolimit") {
    int sp2 = argRaw.indexOf(' ');
    if (sp2 < 1) { out->println("FORMAT: servolimit <min> <max>"); return; }
    int mn = argRaw.substring(0, sp2).toInt();
    int mx = argRaw.substring(sp2 + 1).toInt();
    if (mn < 500 || mx > 2500 || mn >= mx) { out->println("ERROR: 500 <= min < max <= 2500"); return; }
    svMin = mn; svMax = mx;
    svCtr = constrain(svCtr, svMin, svMax);
    saveServoConfig();
    out->print("LIMIT = "); out->print(svMin); out->print(" - "); out->print(svMax);
    out->print("  CENTER = "); out->println(svCtr);
    return;
  }

  if (cmd == "servocenter") {
    int p = argRaw.toInt();
    if (p < svMin || p > svMax) { out->println("ERROR: di luar batas servolimit"); return; }
    svCtr = p; saveServoConfig();
    out->print("CENTER = "); out->println(svCtr);
    return;
  }

  if (cmd == "servooff") {
    stopGesture(); servoEnabled = false;
    Serial2.print("~ST"); lastSscSend = millis();
    out->println("SERVO DISABLED (servo menahan posisi; daya tidak terputus)"); return;
  }
  if (cmd == "servoon") {
    if (emergencyStopLatched) { out->println("DITOLAK: E-STOP masih aktif. Ketik emergencyreset via USB dahulu."); return; }
    servoEnabled = true; out->println("SERVO ENABLED"); return;
  }
  if (cmd == "emergencyreset") {
    if (!requireUsb()) return;
    emergencyStopLatched = false;
    servoEnabled = false;  // reset latch tidak otomatis mengaktifkan aktuator
    stopGesture();
    out->println("E-STOP RESET. Servo tetap DISABLED; periksa mekanik lalu ketik servoon.");
    return;
  }

  if (cmd == "autogesture") {
    if (argLc == "on" || argLc == "off") {
      autoGesture = (argLc == "on");
      robotPrefs.putBool("auto_gest", autoGesture);
      out->print("AUTO GESTURE: "); out->println(autoGesture ? "ON" : "OFF");
    } else out->println("FORMAT: autogesture on|off");
    return;
  }

  if (cmd == "mode") {
    if (argLc == "ai") setMode(MODE_AI);
    else if (argLc == "manual") setMode(MODE_MANUAL);
    else { out->println("FORMAT: mode ai|manual"); return; }
    out->print("MODE: "); out->println(modeName());
    return;
  }

  if (cmd == "sscbaud") {
    long b = argRaw.toInt();
    if (b == 4800 || b == 9600 || b == 19200 || b == 38400 || b == 57600 || b == 115200) {
      sscBaud = (uint32_t)b;
      robotPrefs.putUInt("ssc_baud", sscBaud);
      sscBegin();
      out->print("SSC BAUD (sisi ESP32) = "); out->println(sscBaud);
      out->println("Catatan: baud controller diubah lewat software PC (Setting > Hardware).");
    } else out->println("ERROR: 4800 9600 19200 38400 57600 115200");
    return;
  }

  if (cmd == "group") {
    int sp2 = argRaw.indexOf(' ');
    int g = argRaw.toInt();
    int times = (sp2 > 0) ? argRaw.substring(sp2 + 1).toInt() : 1;
    if (g < 0 || g > 254 || times < 0 || times > 254) { out->println("FORMAT: group <0-254> [kali 0-254]"); return; }
    if (!servoEnabled || emergencyStopLatched) { out->println("SERVO DISABLED / E-STOP"); return; }
    if (millis() - lastSscSend < SSC_MIN_INTERVAL_MS) { out->println("SSC BUSY: coba lagi sebentar"); return; }
    Serial2.print("G"); Serial2.print(g); Serial2.print("F"); Serial2.print(times); Serial2.print("\r\n");
    sscSent++; lastSscSend = millis();
    out->print("GROUP COMMAND SENT "); out->print(g); out->print(" x"); out->println(times);
    return;
  }
  if (cmd == "groupstop") { stopGesture(); Serial2.print("~ST"); lastSscSend = millis(); out->println("GROUP STOP SENT"); return; }

  if (cmd == "ssc") {
    if (argRaw == "~ST") {
      stopGesture(); Serial2.print("~ST"); lastSscSend = millis();
      out->println("SSC STOP SENT"); return;
    }
    if (!isSafeSscBatch(argRaw)) {
      out->println("DITOLAK: format harus #chPposTdurasi berulang; posisi ikut servolimit.");
      return;
    }
    if (sscSendBatch(argRaw)) { out->print("SSC BATCH SENT: "); out->println(argRaw); }
    else out->println("SSC BATCH GAGAL: servo disabled/E-STOP/kalibrasi/throttle");
    return;
  }

  if (cmd == "setname") {
    if (saveRobotName(argRaw)) { out->print("NAME SAVED: "); out->println(robotName); out->println("Restart agar nama Bluetooth ikut berubah."); }
    else out->println("ERROR: nama 1-16 karakter ASCII");
    return;
  }
  if (cmd == "setprofile") {
    if (saveDeviceProfile(argRaw)) { out->print("PROFILE SAVED: "); out->println(deviceProfile); }
    else out->println("ERROR: profil a-z 0-9 _ - (maks 16)");
    return;
  }
  if (cmd == "setidle") {
    if (argLc == "on" || argLc == "off") { saveAutoIdleSetting(argLc == "on"); out->print("AUTO IDLE: "); out->println(savedAutoIdle ? "ON" : "OFF"); }
    else out->println("FORMAT: setidle on|off");
    return;
  }

#if ENABLE_WIFI
  if (cmd == "setwifi") {
    if (saveWifiCredentials(argRaw)) out->println("WIFI SAVED, menyambung...");
    else out->println("FORMAT: setwifi <ssid>|<password> (password kosong atau 8-63 karakter)");
    return;
  }
  if (cmd == "clearwifi") { clearWifiCredentials(); out->println("WIFI CLEARED"); return; }
#endif

  if (cmd == "pairkey") {
    out->print("ROBOT ID : "); out->println(robotId);
    out->print("LINK KEY : "); out->println(linkKeyHex);
    out->println("Rahasia! Masukkan ke aplikasi URMK, jangan dibagikan.");
    return;
  }
  if (cmd == "resetkey") {
    generateLinkKey();
    out->println("LINK KEY BARU DIBUAT. Pasangkan ulang aplikasi (pairkey).");
    return;
  }

  out->println("UNKNOWN COMMAND (ketik: help)");
}

void feedLine(String& buffer, char c, int channelValue, Print* replyTo) {
  Channel ch = (Channel)channelValue;
  if (c == '\r') return;
  if (c == '\n') {
    String line = buffer;
    buffer = "";
    if (line.startsWith("\x01")) return;
    if (ch == CH_BT && line.startsWith("{")) handlePhoneJson(line);
    else handleCommand(line, ch, replyTo);
    return;
  }
  if (buffer.length() < LINE_MAX_LEN) buffer += c;
  else buffer = "\x01";   // baris terlalu panjang
}

void processSerial() {
  while (Serial.available()) feedLine(usbBuffer, (char)Serial.read(), CH_USB, &Serial);

#if ENABLE_WIFI
  if (serversStarted) {
    acceptTcp();
    if (tcpClient.fd() >= 0) {
      if (tcpClientAlive()) {
        while (tcpClient.available()) feedLine(tcpBuffer, (char)tcpClient.read(), CH_WIFI, &tcpClient);
      } else {
        tcpClient.stop();
        tcpBuffer = "";
      }
    }
    handleUdpDiscovery();
  }
#endif
  currentChannel = CH_USB;
  out = &Serial;
}

// ==========================================
// ANIMASI WAJAH + IDLE
// ==========================================
// ==========================================
// PERSONALITY ENGINE
// ==========================================
void personalityUpdate() {
  if (!personalityEnabled || !autoIdle || imuCalibrating) return;
  const unsigned long now = millis();

  // Satu burst guncangan dihitung sekali, bukan setiap sampel MPU.
  if (imuReady && imuMotionMagnitude >= 180.0f && !personalityShakeWasHigh) {
    personalityShakeWasHigh = true;
    if (now - personalityShakeWindow > PERSONALITY_SHAKE_WINDOW_MS) {
      personalityShakeWindow = now;
      personalityShakeCount = 0;
    }
    personalityShakeCount++;
    personalityLastActivity = now;
    if (personalityShakeCount >= 2) {
      currentExpression = ANGRY;
      moodStart = now;
      personalityMoodUntil = now + PERSONALITY_ANGRY_MS;
      setMsg("JANGAN DIGUNCANG!");
      buzzerBeep(520, 260);
      personalityShakeCount = 0;
      personalityShakeWindow = now;
      return;
    }
  }
  if (imuMotionMagnitude < 100.0f) personalityShakeWasHigh = false;

  // Gerakan yang cukup jelas membangunkan robot dari tidur.
  if (imuReady && (imuMotionMagnitude > 65.0f || fabs(imuPitch) > 18.0f || fabs(imuRoll) > 18.0f)) {
    personalityLastActivity = now;
    if (currentExpression == SLEEP || currentExpression == SLEEPY) {
      currentExpression = SURPRISED;
      moodStart = now;
      personalityMoodUntil = now + 2500UL;
      setMsg("OH! SUDAH BANGUN");
      buzzerBeep(1250, 90);
    }
  }

  // Emosi marah/terkejut sementara harus selesai sebelum tahap idle berikutnya.
  if (personalityMoodUntil && now < personalityMoodUntil) return;
  if (personalityMoodUntil && now >= personalityMoodUntil) {
    personalityMoodUntil = 0;
    currentExpression = NORMAL;
    moodStart = now;
  }

  const unsigned long idleFor = now - personalityLastActivity;
  // Siang: baru mengantuk setelah lama sekali. Malam (22-05): cepat tidur.
  struct tm ti;
  const bool night = getLocalClock(ti) && (ti.tm_hour >= 22 || ti.tm_hour < 5);
  const unsigned long sleepyAfter = night ? PERSONALITY_SLEEPY_MS : 900000UL;
  const unsigned long sleepAfter  = night ? PERSONALITY_SLEEP_MS  : 1200000UL;
  // Tidur siang tidak keterusan: bangun sendiri setelah beberapa menit.
  if (!night && idleFor >= sleepAfter + 180000UL) { personalityLastActivity = now; return; }
  Expression desired = NORMAL;
  if (idleFor >= sleepAfter) desired = SLEEP;
  else if (idleFor >= sleepyAfter) desired = SLEEPY;

  // Jangan menimpa ekspresi manual yang baru dipilih; biarkan tampil sebentar.
  if (now - moodStart < 5000UL && currentExpression != NORMAL &&
      currentExpression != SLEEP && currentExpression != SLEEPY) return;

  if (currentExpression != desired) {
    currentExpression = desired;
    moodStart = now;
    if (desired == SLEEP) {
      setMsg("Z z z...");
      buzzerBeep(420, 180);
    } else if (desired == SLEEPY) {
      setMsg("AKU MENGANTUK");
      buzzerBeep(700, 90);
    } else if (desired == SORRY) {
      setMsg("ADA YANG MAU MAIN?");
    } else if (desired == NORMAL) {
      setMsg("AKU SUDAH SEGAR");
    }
  }
}

void updateAnimation() {
  unsigned long now = millis();

  if (!blinking && now - lastBlink > nextBlink) { blinking = true; blinkStart = now; }
  if (blinking && now - blinkStart > 140) {
    blinking = false;
    lastBlink = now;
    nextBlink = 2500 + random(0, 3500);
  }

  if (autoIdle && now >= gazeHoldUntil && now - lastGaze > 1800) {
    gazeX = random(-6, 7);
    gazeY = random(-3, 4);
    lastGaze = now;
  }

  thinkFrame = (now / 300) % 4;

  // gerakan kecil sesekali agar terlihat "hidup" (hanya mode AI)
  if (robotMode == MODE_AI && autoIdle && autoGesture && servoEnabled &&
      currentExpression != SLEEP && currentExpression != SLEEPY &&
      !gestureBusy() && now >= nextIdleMove) {
    startGesture(findGesture("idle"));
    nextIdleMove = now + random(12000, 25000);
  }
}

// ==========================================
// VOLIOFUN LINK: HP, NAVIGASI, TOMBOL, LAYAR
// ==========================================
void emergencyStopNow(const char* source) {
  motorsStop();
  motorsEnabled = false;
  stopGesture();
  servoEnabled = false;
  emergencyStopLatched = true;
  Serial2.print("~ST");
  lastSscSend = millis();
  setMsg("E-STOP AKTIF");
  buzzerSpeak(V_ALERT);
  Serial.print("EMERGENCY STOP LATCHED: "); Serial.println(source);
  Serial.println("Aktifkan kembali: emergencyreset + servoon via USB.");
}

// UTF-8 -> ASCII (font OLED tidak mendukung emoji)
void copyText(char* dst, size_t size, const char* src) {
  size_t n = 0;
  const uint8_t* p = (const uint8_t*)src;
  while (*p && n < size - 1) {
    if (*p < 0x80) { dst[n++] = *p < 32 ? ' ' : (char)*p; p++; }
    else { dst[n++] = '?'; p++; while ((*p & 0xC0) == 0x80) p++; }
  }
  dst[n] = 0;
}

void clearPhoneData() {
  phApp[0] = phSender[0] = phMessage[0] = phCaller[0] = phNumber[0] = 0;
  notifUntil = callUntil = 0;
  phBattery = -1;
  phCharging = false;
  if (gotoIndex < 0) navUntil = 0;
}

void wakeUp() {
  personalityLastActivity = millis();
  if (currentExpression == SLEEP || currentExpression == SLEEPY) currentExpression = NORMAL;
}

void handlePhoneJson(const String& line) {
  JsonDocument doc;
  if (deserializeJson(doc, line)) { SerialBT.println("{\"ok\":false,\"error\":\"json\"}"); return; }
  const char* type = doc["type"] | "";
  const unsigned long now = millis();

  if (!strcmp(type, "notification")) {
    copyText(phApp, sizeof(phApp), doc["app"] | "Pesan");
    copyText(phSender, sizeof(phSender), doc["sender"] | "");
    copyText(phMessage, sizeof(phMessage), doc["message"] | "");
    int extra = max(0, (int)(strlen(phMessage) + 20) / 21 - 4);
    notifSince = now;
    notifUntil = now + 10000UL + extra * 1200UL;
    wakeUp();
    buzzerSpeakText(V_MSG, phMessage);
    emotionPost(SURPRISED, EMO_INTERACTION, 2000UL, "PESAN BARU");
  } else if (!strcmp(type, "call")) {
    copyText(phCaller, sizeof(phCaller), doc["caller"] | "Tidak dikenal");
    copyText(phNumber, sizeof(phNumber), doc["number"] | "");
    callUntil = now + 60000UL;
    wakeUp();
    buzzerSpeak(V_CALL);
  } else if (!strcmp(type, "call_end")) {
    callUntil = 0;
  } else if (!strcmp(type, "navigation")) {
    const char* d = doc["direction"] | "";
    if (strcmp(d, "LEFT") && strcmp(d, "RIGHT") && strcmp(d, "STRAIGHT") && strcmp(d, "UTURN")) {
      SerialBT.println("{\"ok\":false,\"error\":\"arah\"}"); return;
    }
    gotoIndex = -1;
    copyText(navDir, sizeof(navDir), d);
    copyText(navDist, sizeof(navDist), doc["distance"] | "");
    copyText(navInfo, sizeof(navInfo), doc["eta"] | "");
    navUntil = now + 300000UL;
  } else if (!strcmp(type, "navigation_end")) {
    gotoIndex = -1; navUntil = 0;
  } else if (!strcmp(type, "battery")) {
    int level = doc["level"] | -1;
    if (level >= 0 && level <= 100) phBattery = level;
    phCharging = doc["charging"] | false;
  } else if (!strcmp(type, "time")) {
    long epoch = doc["epoch"] | 0L;    // jam + tanggal tanpa WiFi/NTP
    if (epoch > 1700000000L) {
      struct timeval tv = { (time_t)epoch, 0 };
      settimeofday(&tv, nullptr);
    }
  } else if (!strcmp(type, "command")) {
    String text = doc["text"] | "";
    wakeUp();
    handleCommand(text, CH_BT, &SerialBT);
    out = &Serial; currentChannel = CH_USB;
    return;
  } else if (!strcmp(type, "home")) {
    clearPhoneData();
    gotoIndex = -1; navUntil = 0;
    menuState = MENU_CLOSED;
  } else {
    SerialBT.println("{\"ok\":false,\"error\":\"type\"}"); return;
  }
  SerialBT.println("{\"ok\":true}");
}

void startGoto(const String& name) {
  for (uint8_t i = 0; i < gpsLocationCount; i++) {
    if (gpsLocations[i].name.equalsIgnoreCase(name)) {
      gotoIndex = i;
      out->print("GOTO: "); out->println(gpsLocations[i].name);
      return;
    }
  }
  out->println("GOTO: nama tidak ada (lihat gpslist)");
}

// Arah panah relatif terhadap arah gerak GNSS. Saat diam (tanpa kompas)
// yang ditampilkan adalah arah mata angin.
void updateGoto() {
  static unsigned long last = 0;
  if (gotoIndex < 0 || millis() - last < 1000) return;
  last = millis();
  navUntil = millis() + 3000;
  if (!gnssDataValid) {
    navDir[0] = 0; strcpy(navDist, "--"); strcpy(navInfo, "MENUNGGU GPS");
    return;
  }
  const double lat = gpsLocations[gotoIndex].lat, lon = gpsLocations[gotoIndex].lon;
  double dist = gpsDistanceMeters(gnssLatitude, gnssLongitude, lat, lon);
  if (dist < 10.0) {
    gotoIndex = -1; navUntil = 0;
    setMsg("SUDAH SAMPAI"); buzzerSpeakText(V_HAPPY, "Sudah sampai!");
    return;
  }
  double p1 = radians(gnssLatitude), p2 = radians(lat), dl = radians(lon - gnssLongitude);
  double bearing = fmod(degrees(atan2(sin(dl) * cos(p2),
                   cos(p1) * sin(p2) - sin(p1) * cos(p2) * cos(dl))) + 360.0, 360.0);
  if (dist < 1000) snprintf(navDist, sizeof(navDist), "%d m", (int)dist);
  else snprintf(navDist, sizeof(navDist), "%.1f km", dist / 1000.0);

  if (gnssSpeedKmh >= 2.0) {
    double rel = fmod(bearing - gnssCourse + 540.0, 360.0) - 180.0;
    strcpy(navDir, fabs(rel) <= 35 ? "STRAIGHT" : (fabs(rel) >= 145 ? "UTURN" : (rel > 0 ? "RIGHT" : "LEFT")));
    snprintf(navInfo, sizeof(navInfo), "%s", gpsLocations[gotoIndex].name.c_str());
  } else {
    const char* wind[8] = {"UTARA", "TIMUR LAUT", "TIMUR", "TENGGARA", "SELATAN", "BARAT DAYA", "BARAT", "BARAT LAUT"};
    navDir[0] = 0;
    snprintf(navInfo, sizeof(navInfo), "%s", wind[(int)((bearing + 22.5) / 45.0) % 8]);
  }
}

void showPage(const String& name) {
  if (name == "status") menuState = MENU_STATUS;
  else if (name == "identity") { menuState = MENU_IDENTITY; identityPage = 0; }
  else if (name == "imu") menuState = MENU_IMU;
  else if (name == "gps") menuState = MENU_GPS;
  else if (name == "clock") menuState = MENU_CLOCK;
  else if (name == "phone") menuState = MENU_PHONE;
  else menuState = MENU_CLOSED;
  notifUntil = 0;
}

void nextPage() {
  if (notifUntil > millis()) { notifUntil = 0; return; }
  if (menuState == MENU_IDENTITY && identityPage == 0) { identityPage = 1; return; }
  menuState = menuState == MENU_PHONE ? MENU_CLOSED : (MenuState)((int)menuState + 1);
  identityPage = 0;
}

// Tombol BOOT: tekan singkat = halaman berikutnya, tahan 1,5 detik = E-STOP
void buttonUpdate() {
  static bool down = false, longDone = false;
  static unsigned long since = 0;
  bool pressed = digitalRead(0) == LOW;
  if (pressed && !down) { down = true; longDone = false; since = millis(); }
  if (down && pressed && !longDone && millis() - since >= 1500) { longDone = true; emergencyStopNow("TOMBOL BOOT"); }
  if (down && !pressed && millis() - since > 40) {
    down = false;
    if (!longDone) { wakeUp(); if (exploreActive) exploreStop(false); else nextPage(); }
  }
}

void bluetoothUpdate() {
  bool now = SerialBT.hasClient();
  if (now != btConnected) {
    btConnected = now;
    setPs4Indicator(now);            // LED GPIO2
    btBuffer = "";
    if (now) {
      emotionPost(HAPPY, EMO_DEVICE, 3000UL, "HP TERHUBUNG");
      buzzerSpeak(V_HAPPY);
    } else {
      clearPhoneData();
      if (!exploreActive) motorsStop();   // jelajah boleh lanjut tanpa HP
      buzzerSpeak(V_BYE);
      emotionPost(SORRY, EMO_DEVICE, 3000UL, "HP TERPUTUS");
      if (robotMode == MODE_MANUAL) { emergencyStopNow("HP PUTUS SAAT MANUAL"); setMode(MODE_AI); }
    }
  }
  while (SerialBT.available()) feedLine(btBuffer, (char)SerialBT.read(), CH_BT, &SerialBT);
  out = &Serial; currentChannel = CH_USB;
}

void phoneHeader(const char* title) {
  display.clearDisplay();
  display.fillRect(0, 0, 128, 11, SSD1306_WHITE);
  display.setTextSize(1);
  display.setTextColor(SSD1306_BLACK);
  display.setCursor(2, 2); display.print(title);
  if (phBattery >= 0) { display.setCursor(100, 2); display.print(phBattery); display.print('%'); }
  display.setTextColor(SSD1306_WHITE);
}

void drawCall() {
  phoneHeader("PANGGILAN");
  display.setTextSize(strlen(phCaller) <= 10 ? 2 : 1);
  display.setCursor(2, 22); display.print(phCaller);
  display.setTextSize(1);
  display.setCursor(2, 45); display.print(phNumber);
  display.display();
}

void drawNotificationPage() {
  phoneHeader(phApp);
  display.setCursor(0, 13); display.printf("%.21s", phSender);
  display.drawFastHLine(0, 22, 128, SSD1306_WHITE);
  int lines = (strlen(phMessage) + 20) / 21, first = 0;
  unsigned long age = millis() - notifSince;
  if (lines > 4 && age > 2500) first = min((int)((age - 2500) / 1200) + 1, lines - 4);
  for (int i = 0; i < 4 && first + i < lines; i++) {
    display.setCursor(0, 25 + i * 10);
    display.printf("%.21s", phMessage + (first + i) * 21);
  }
  display.display();
}

void drawNavigationPage() {
  phoneHeader("NAVIGASI");
  const uint16_t W = SSD1306_WHITE;
  if (!strcmp(navDir, "LEFT")) {
    display.fillTriangle(2, 28, 18, 14, 18, 42, W);
    display.fillRect(18, 23, 20, 10, W); display.fillRect(28, 23, 10, 30, W);
  } else if (!strcmp(navDir, "RIGHT")) {
    display.fillTriangle(40, 28, 24, 14, 24, 42, W);
    display.fillRect(4, 23, 20, 10, W); display.fillRect(4, 23, 10, 30, W);
  } else if (!strcmp(navDir, "UTURN")) {
    display.fillRect(8, 16, 26, 8, W); display.fillRect(26, 16, 8, 36, W);
    display.fillRect(8, 16, 8, 22, W); display.fillTriangle(1, 38, 23, 38, 12, 52, W);
  } else if (!strcmp(navDir, "STRAIGHT")) {
    display.fillTriangle(20, 14, 6, 30, 34, 30, W); display.fillRect(15, 30, 10, 23, W);
  } else {
    display.drawCircle(20, 33, 17, W);
    display.setTextSize(2); display.setCursor(15, 26); display.print('?');
  }
  display.setTextSize(strlen(navDist) <= 6 ? 2 : 1);
  display.setCursor(48, 20); display.print(navDist);
  display.setTextSize(1);
  display.setCursor(48, 44); display.printf("%.13s", navInfo);
  display.display();
}

// ---------- SMART DISPLAY VIA OLED 0.96 INCH ----------
// Memakai halaman OLED yang sudah ada: notifikasi, panggilan, navigasi, baterai HP.

// Setiap ganti ekspresi, robot "bicara" sesuai emosinya.
void voiceFollow() {
  static Expression last = NORMAL;
  static unsigned long lastRing = 0;
  if (millis() < callUntil && !buzzerTalking && millis() - lastRing > 2000) {
    lastRing = millis();
    buzzerSpeak(V_CALL);
  }
  if (currentExpression == last) return;
  last = currentExpression;
  // urutan: normal mikir maaf kedip ngantuk senang kaget tidur makasih marah
  const int8_t map_[] = {-1, V_THINK, V_SAD, -1, V_SLEEPY, V_HAPPY, V_WOW, V_SLEEPY, V_THANKS, V_ANGRY};
  if (!buzzerTalking && map_[last] >= 0) buzzerSpeak(map_[last]);
}

// ==========================================
// RODA: 2 MOTOR DC (L298N / TB6612 / sejenis)
// ==========================================
// Driver 4 pin (L298N, jumper ENA/ENB tetap terpasang): PWM langsung di pin IN.
// IN1/IN2 dipindah agar GPIO25/26 bebas untuk I2S MAX98357A.
// Wiring motor L298N: IN1=32, IN2=33, IN3=27, IN4=14.
#define MOTOR_L_A 32    // IN1
#define MOTOR_L_B 33    // IN2
#define MOTOR_R_A 27    // IN3
#define MOTOR_R_B 14    // IN4
// Kiri = IN1/IN2 = 32/33, kanan = IN3/IN4 = 27/14.
// true  = kiri dan kanan ditukar.
#define MOTOR_SWAP_SIDES false
#define MOTOR_MIN_DUTY 85      // PWM minimum awal; sesuaikan dengan motor/driver
#define MOTOR_RAMP_STEP 5      // perubahan maksimum 5% setiap 20 ms

#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  #define MOTOR_PWM_BEGIN(pin, ch) ledcAttachChannel(pin, 1000, 8, ch)
  #define MOTOR_PWM_WRITE(pin, ch, duty) ledcWrite(pin, duty)
#else
  #define MOTOR_PWM_BEGIN(pin, ch) do { ledcSetup(ch, 1000, 8); ledcAttachPin(pin, ch); } while (0)
  #define MOTOR_PWM_WRITE(pin, ch, duty) ledcWrite(ch, duty)
#endif


void motorOutput(bool left, int pct) {
  const bool useRight = left ? MOTOR_SWAP_SIDES : !MOTOR_SWAP_SIDES;
  const int a = useRight ? MOTOR_R_A : MOTOR_L_A, b = useRight ? MOTOR_R_B : MOTOR_L_B;
  const int ch = useRight ? 2 : 0;
  if (left ? motorInvL : motorInvR) pct = -pct;
  const int trim = left ? motorTrimL : motorTrimR;
  int calibratedPct = (abs(pct) * trim + 50) / 100;
  calibratedPct = constrain(calibratedPct, 0, 100);
  const int duty = pct == 0 ? 0 : MOTOR_MIN_DUTY + (255 - MOTOR_MIN_DUTY) * calibratedPct / 100;
  const int da = pct > 0 ? duty : 0, db = pct < 0 ? duty : 0;
  // Seperti program kendaraan: matikan pin lawan dulu, baru nyalakan pin arah.
  if (pct >= 0) { MOTOR_PWM_WRITE(b, ch + 1, 0); MOTOR_PWM_WRITE(a, ch, da); }
  else          { MOTOR_PWM_WRITE(a, ch, 0);     MOTOR_PWM_WRITE(b, ch + 1, db); }
  motorDuty[ch] = da; motorDuty[ch + 1] = db;
}

void motorsStop() {      // berhenti seketika
  motorTargetL = motorTargetR = motorCurL = motorCurR = 0;
  motorCmdUntil = 0;
  motorMoving = false;
  motorOutput(true, 0); motorOutput(false, 0);
}

// Tugas pengaman terpisah: roda berhenti walau loop utama macet/tertunda.
void motorGuardTask(void*) {
  for (;;) {
    if (motorMoving && (long)(millis() - motorCmdUntil) > 0) motorsStop();
    vTaskDelay(pdMS_TO_TICKS(40));
  }
}

void motorSetup() {
  MOTOR_PWM_BEGIN(MOTOR_L_A, 0);
  MOTOR_PWM_BEGIN(MOTOR_L_B, 1);
  MOTOR_PWM_BEGIN(MOTOR_R_A, 2);
  MOTOR_PWM_BEGIN(MOTOR_R_B, 3);
  motorInvL = robotPrefs.getBool("invL", false);
  motorInvR = robotPrefs.getBool("invR", false);
  motorMaxPct = robotPrefs.getInt("motorMax", 60);
  motorTrimL = constrain(robotPrefs.getInt("trimL", 100), 50, 150);
  motorTrimR = constrain(robotPrefs.getInt("trimR", 100), 50, 150);
  motorsStop();
  xTaskCreate(motorGuardTask, "motorGuard", 2048, nullptr, 2, nullptr);
}

// x = belok (-100 kiri .. 100 kanan), y = maju/mundur (-100..100)
bool motorDriveFor(int x, int y, unsigned long holdMs) {
  if (!motorsEnabled || emergencyStopLatched) return false;
  x = constrain(x, -100, 100); y = constrain(y, -100, 100);
  int l = y + x, r = y - x;
  int m = max(abs(l), abs(r));
  if (m > 100) { l = l * 100 / m; r = r * 100 / m; }
  motorTargetL = l * motorMaxPct / 100;
  motorTargetR = r * motorMaxPct / 100;
  motorCmdUntil = millis() + holdMs;
  motorMoving = true;
  gazeX = constrain(x / 12, -8, 8); gazeY = 0; gazeHoldUntil = millis() + 400;
  wakeUp();
  return true;
}

bool motorDrive(int x, int y) { return motorDriveFor(x, y, 500); }

void motorUpdate() {
  static unsigned long last = 0;
  if (millis() - last < 20) return;
  last = millis();
  if (!motorsEnabled || emergencyStopLatched) { if (motorMoving) motorsStop(); return; }
  if (!motorMoving) return;
  // Saat arah berubah, turunkan PWM sampai nol terlebih dahulu. Jangan
  // membalik polaritas langsung ketika motor masih berputar.
  auto rampMotor = [](int current, int target) -> int {
    if (current != 0 && target != 0 && ((current > 0) != (target > 0))) {
      return current > 0 ? max(0, current - MOTOR_RAMP_STEP)
                         : min(0, current + MOTOR_RAMP_STEP);
    }
    return current + constrain(target - current, -MOTOR_RAMP_STEP, MOTOR_RAMP_STEP);
  };
  motorCurL = rampMotor(motorCurL, motorTargetL);
  motorCurR = rampMotor(motorCurR, motorTargetR);
  motorOutput(true, motorCurL); motorOutput(false, motorCurR);
  if (motorDebug) {
    static unsigned long lastDebug = 0;
    if (millis() - lastDebug > 300) {
      lastDebug = millis();
      Serial.printf("[MOTOR] L=%d%% R=%d%% | IN1=%d IN2=%d IN3=%d IN4=%d\n",
                    motorCurL, motorCurR, motorDuty[0], motorDuty[1], motorDuty[2], motorDuty[3]);
    }
  }
  if (motorCurL == 0 && motorCurR == 0 && motorTargetL == 0 && motorTargetR == 0) motorMoving = false;
}

void motorRaw(int n) {      // n = 1..4 -> IN1..IN4, satu pin saja, 1 detik
  const int pin[] = {MOTOR_L_A, MOTOR_L_B, MOTOR_R_A, MOTOR_R_B};
  motorsStop();
  MOTOR_PWM_WRITE(pin[n - 1], n - 1, 140);
  delay(1000);
  MOTOR_PWM_WRITE(pin[n - 1], n - 1, 0);
}

void motorTest() {     // roda harus DIANGKAT dari lantai
  for (int side = 0; side < 2; side++) {
    for (int dir = 1; dir >= -1; dir -= 2) {
      motorOutput(side == 0, 40 * dir);
      delay(500);
      motorOutput(side == 0, 0);
      delay(250);
    }
  }
  motorsStop();
}

// ==========================================
// JELAJAH OTONOM: sensor jarak HC-SR04 di depan
// ==========================================
#define SONAR_TRIG 13
#define SONAR_ECHO 34     // pin input saja; ECHO HC-SR04 (5V) harus lewat pembagi tegangan

float readDistanceCm() {
  digitalWrite(SONAR_TRIG, LOW);  delayMicroseconds(3);
  digitalWrite(SONAR_TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(SONAR_TRIG, LOW);
  unsigned long d = pulseIn(SONAR_ECHO, HIGH, 23000UL);   // maks sekitar 4 m
  return d == 0 ? -1.0f : d * 0.01715f;
}

void sonarSetup() {
  pinMode(SONAR_TRIG, OUTPUT);
  pinMode(SONAR_ECHO, INPUT);
  autoExplore = robotPrefs.getBool("autoexp", false);
}

enum : uint8_t { X_FWD, X_LOOK, X_BACK, X_TURN };
uint8_t xState = X_FWD;
unsigned long xEnd = 0, xUntil = 0, xLookUntil = 0, xNextCurious = 0, xLastRead = 0, xLastEcho = 0,
              xNextDrift = 0, xHitWindow = 0;
int xDrift = 0, xHits = 0, xSpin = 0, xTurnDir = 1;
float xDist = -1;
bool xWasHit = false;

void exploreStop(bool finished) {
  if (!exploreActive) return;
  exploreActive = false;
  motorsStop();
  if (finished) { setMsg("CAPEK, ISTIRAHAT"); buzzerSpeakText(V_THANKS, "Capek, istirahat."); }
}

const char* exploreStart(int seconds) {
  if (!motorsEnabled) return "RODA NONAKTIF (kirim motoron)";
  if (emergencyStopLatched) return "E-STOP AKTIF";
  if (robotMode != MODE_AI) return "HARUS MODE AI";
  bool ok = false;
  for (int i = 0; i < 6 && !ok; i++) { float d = readDistanceCm(); ok = d >= 2 && d <= 400; delay(60); }
  if (!ok) return "SENSOR JARAK TIDAK TERBACA";
  const unsigned long now = millis();
  exploreActive = true;
  xEnd = now + seconds * 1000UL;
  xState = X_FWD; xHits = 0; xHitWindow = now; xLastEcho = now; xLastRead = 0;
  xNextCurious = now + random(6000, 14000);
  xNextDrift = now;
  currentExpression = HAPPY;
  wakeUp();
  return nullptr;
}

void exploreUpdate() {
  const unsigned long now = millis();
  if (!exploreActive) {      // jalan-jalan sendiri (hanya jika roda sudah diaktifkan manusia)
    static unsigned long nextAuto = 0;
    if (!autoExplore || motorMoving) return;
    if (nextAuto == 0) nextAuto = now + 60000UL;
    if (now < nextAuto) return;
    nextAuto = now + ((robotCharacter == 3 ? 300UL : 150UL) + random(0, 150)) * 1000UL;
    if (!motorsEnabled || emergencyStopLatched || robotMode != MODE_AI || menuState != MENU_CLOSED ||
        now < callUntil || now < notifUntil || now < navUntil || buzzerTalking ||
        currentExpression == SLEEP || currentExpression == SLEEPY) return;
    if (exploreStart(90)) { setMsg("SENSOR JARAK?"); nextAuto = now + 600000UL; return; }
    setMsg("AYO JALAN-JALAN!");
    buzzerSpeakText(V_HAPPY, "Ayo jalan jalan!");
    return;
  }

  if (!motorsEnabled || emergencyStopLatched || robotMode != MODE_AI || now < callUntil) { exploreStop(false); return; }
  if ((long)(now - xEnd) >= 0) { exploreStop(true); return; }

  if (now - xLastRead >= 70) {
    xLastRead = now;
    xDist = readDistanceCm();
    if (xDist > 0) xLastEcho = now;
  }
  if (now - xLastEcho > 4000) {      // sensor lepas / ruang terlalu luas
    setMsg("SENSOR TIDAK TERBACA"); buzzerSpeakText(V_SAD, "Sensor tidak terbaca."); exploreStop(false); return;
  }

  const uint8_t speedByCharacter[] = {70, 60, 85, 50};
  const int y = speedByCharacter[robotCharacter];
  const bool close_ = xDist > 0 && xDist < 35;

  switch (xState) {
    case X_FWD:
      if (close_) {
        if (now - xHitWindow > 10000UL) { xHits = 0; xHitWindow = now; }
        xHits++;
        xWasHit = true;
        xTurnDir = random(2) ? 1 : -1;
        xState = X_LOOK; xLookUntil = now + 350;
        buzzerSpeakText(V_WOW, "Wah, ada halangan!");
        motorDrive(0, 0);
      } else if (now >= xNextCurious) {      // berhenti sebentar karena penasaran
        xWasHit = false;
        xState = X_LOOK; xLookUntil = now + 1600;
        currentExpression = THINKING;
        gazeX = random(-8, 9); gazeHoldUntil = now + 1600;
        buzzerSpeakText(V_THINK, "Hmm... ada apa ya?");
        xNextCurious = now + random(8000, 20000);
        motorDrive(0, 0);
      } else {
        if (now >= xNextDrift) { xDrift = random(-18, 19); xNextDrift = now + random(2500, 5000); }
        motorDrive(xDrift, (xDist > 0 && xDist < 80) ? y * 6 / 10 : y);
      }
      break;
    case X_LOOK:
      motorDrive(0, 0);
      if (now >= xLookUntil) {
        if (!xWasHit) { currentExpression = HAPPY; xState = X_FWD; }
        else if (xHits >= 3) { xState = X_BACK; xUntil = now + 900; }
        else if (xDist > 0 && xDist < 22) { xState = X_BACK; xUntil = now + 500; }
        else { xState = X_TURN; xUntil = now + random(500, 1100); xSpin = 0; }
      }
      break;
    case X_BACK:      // belakang tidak punya sensor: mundur hanya sebentar
      motorDrive(0, -60);
      if (now >= xUntil) {
        xState = X_TURN; xSpin = 0;
        xUntil = now + (xHits >= 3 ? random(1400, 2000) : random(500, 1100));
        if (xHits >= 3) xHits = 0;
      }
      break;
    case X_TURN:
      motorDrive(xTurnDir * 70, 0);
      if (now >= xUntil) {
        if (xDist > 0 && xDist < 45) {
          if (++xSpin > 8) { setMsg("AKU TERJEBAK"); buzzerSpeakText(V_SAD, "Aku terjebak!"); exploreStop(false); return; }
          xUntil = now + 400;
        } else {
          xState = X_FWD;
        }
      }
      break;
  }
}

// Tingkah spontan: acak, tetapi bobotnya mengikuti karakter.
void spontaneousUpdate() {
  const unsigned long now = millis();
  if (!spontaneousEnabled || !personalityEnabled || !autoIdle || now < nextSpontaneous) return;
  // jeda dasar (detik) per karakter: ceria, penasaran, semangat, kalem
  const uint8_t pace[] = {14, 18, 12, 35};
  nextSpontaneous = now + (pace[robotCharacter] + random(0, pace[robotCharacter] * 2)) * 1000UL;

  if (robotMode != MODE_AI || imuCalibrating || emergencyStopLatched || emotionOverrideActive ||
      buzzerTalking || motorMoving || gestureBusy() || menuState != MENU_CLOSED || now < callUntil ||
      now < notifUntil || now < navUntil || currentExpression == SLEEP || currentExpression == SLEEPY) return;

  // bobot: lihat-lihat, penasaran, semangat, senandung, ngobrol, iseng
  const uint8_t weight[4][6] = {
    {10, 10, 25, 25, 20, 10},
    {25, 35,  5, 10, 15, 10},
    {10, 10, 45, 10, 15, 10},
    {40, 20,  5, 15, 15,  5},
  };
  int total = 0;
  for (int i = 0; i < 6; i++) total += weight[robotCharacter][i];
  int roll = random(total), act = 0;
  while (roll >= weight[robotCharacter][act]) roll -= weight[robotCharacter][act++];

  Expression face = NORMAL;
  const char* gesture = nullptr;
  const char* text = "";
  int syllables = 0;
  uint8_t mood = V_NORMAL;
  const int pick = random(4);

  if (act == 0) {
    gazeX = random(2) ? 8 : -8; gazeY = random(-3, 4); gazeHoldUntil = now + 2500;
    gesture = "peek";
  } else if (act == 1) {
    const char* t[] = {"APA ITU YA?", "HMM... MENARIK", "KENAPA BEGITU YA?", "AKU MAU TAHU!"};
    face = THINKING; gesture = "think"; text = t[pick]; mood = V_THINK; syllables = 4;
    gazeX = random(-8, 9); gazeY = -3; gazeHoldUntil = now + 3000;
  } else if (act == 2) {
    const char* t[] = {"AYO SEMANGAT!", "AKU SIAP!", "HARI YANG SERU!", "KITA PASTI BISA!"};
    face = HAPPY; gesture = "wave"; text = t[pick]; mood = V_HAPPY; syllables = 6;
  } else if (act == 3) {
    face = HAPPY; gesture = "nod"; text = "La la la, la la la!"; mood = V_THANKS; syllables = 6;
  } else if (act == 4) {
    struct tm ti;
    const bool haveClock = getLocalClock(ti);
    if (haveClock && pick == 0) text = ti.tm_hour < 11 ? "SELAMAT PAGI!" : ti.tm_hour < 15 ? "SUDAH MAKAN SIANG?" : ti.tm_hour < 18 ? "SORE YANG ASYIK" : "SELAMAT MALAM";
    else if (pick == 1 && gnssReady) text = gnssDataValid ? "AKU TAHU LOKASIKU!" : "CARI SATELIT DULU";
    else if (pick == 2 && btConnected) text = "HALO, TEMAN HP!";
    else text = "JANGAN LUPA MINUM";
    face = THANKS; mood = V_NORMAL; syllables = 7;
  } else {
    const char* t[] = {"CILUK... BA!", "HEHEHE", "EH, APA TADI?", "TEBAK AKU!"};
    face = pick == 2 ? SURPRISED : BLINK; gesture = "shake"; text = t[pick]; mood = V_WOW; syllables = 3;
  }

  currentExpression = face;
  moodStart = now;
  personalityMoodUntil = now + 4000UL;   // setelah itu kembali normal
  if (text[0]) { setMsg(text); buzzerSpeakText(mood, text); }
  if (gesture && autoGesture && servoEnabled) startGesture(findGesture(gesture));
}

void drawScreen() {
  if (!oledReady) return;
  const unsigned long now = millis();
  if (now < callUntil) drawCall();
  else if (now < notifUntil) drawNotificationPage();
  else if (menuState != MENU_CLOSED) drawMenu();
  else if (now < navUntil) drawNavigationPage();
  else drawFace();
}

// ---------- tampilan menu ----------
void drawHeader(const char* title) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.print(title);
  display.drawLine(0, 9, 127, 9, SSD1306_WHITE);
}

void drawLV(int y, const char* label, const String& value) {
  display.setCursor(0, y);
  display.print(label);
  display.setCursor(48, y);
  String v = value;
  if (v.length() > 13) v = v.substring(0, 13);
  display.print(v);
}

void drawMenu() {
  if (!oledReady) return;
  switch (menuState) {
    case MENU_STATUS:
      drawHeader("STATUS SERVO");
      drawLV(13, "MODE",   modeName());
      drawLV(22, "SERVO",  String("CH") + svCh + (servoEnabled ? " ON" : " STOP"));
      drawLV(31, "POSISI", String(svPos));
      drawLV(40, "BATAS",  String(svMin) + "-" + svMax);
      drawLV(49, "SSC",    String(sscStatusText()));
      display.display();
      break;

    case MENU_IDENTITY:
      drawHeader(identityPage == 0 ? "IDENTITAS 1/2" : "KONEKSI 2/2");
      if (identityPage == 0) {
        drawLV(13, "NAMA", robotName);
        drawLV(22, "ID",   robotId);
        drawLV(31, "FW",   String(FIRMWARE));
        drawLV(40, "PROFIL", deviceProfile);
        drawLV(49, "SSC BAUD", String(sscBaud));
      } else {
        drawLV(13, "WIFI", String(wifiStateText()));
        drawLV(22, "SSID", wifiIsConnected() ? liveSsid() : String("-"));
        drawLV(31, "IP",   wifiIsConnected() ? liveIp() : String("-"));
        drawLV(40, "RSSI", wifiIsConnected() ? String(liveRssi()) + " dBm" : String("-"));
        drawLV(49, "URMK", urmkAppConnected() ? "CONNECTED" : "DISCONNECTED");
      }
      display.display();
      break;

    case MENU_IMU:
      drawHeader("MPU6050 LIVE");
      if (!imuReady) {
        display.setCursor(0, 20); display.println("SENSOR TIDAK ADA");
        display.println("Cek SDA21 SCL19");
        display.println("VCC 3.3V / ADDR 68");
      } else {
        drawLV(13, "PITCH", String(imuPitch, 1) + " deg");
        drawLV(23, "ROLL", String(imuRoll, 1) + " deg");
        drawLV(33, "GYRO", String(imuMotionMagnitude, 0) + " dps");
        drawLV(43, "EVENT", String(imuEventText));
        display.setCursor(0, 55); display.print("tilt / shake auto");
      }
      display.display();
      break;

    case MENU_CLOCK: {
      struct tm ti;
      bool haveTime = getLocalClock(ti);
      char head[22];
      if (haveTime) snprintf(head, sizeof(head), "JAM WIB %02d:%02d", ti.tm_hour, ti.tm_min);
      else snprintf(head, sizeof(head), "JAM WIB BELUM SYNC");
      drawHeader(head);
      if (haveTime) prayerRefresh(ti);
      if (!haveTime) {
        display.setCursor(0, 23); display.println("MENUNGGU NTP WIFI");
        display.println("Sambungkan Wi-Fi");
      } else if (!todayPrayer.valid) {
        display.setCursor(0, 23); display.println("WAKTU SHOLAT: -");
        display.println("TUNGGU GPS VALID");
        display.print("SAT: "); display.println(gnssSatellites);
      } else {
        drawLV(12, "SUBUH", formatPrayerMinute(todayPrayer.fajr));
        drawLV(22, "DZUHUR", formatPrayerMinute(todayPrayer.dhuhr));
        drawLV(32, "ASHAR", formatPrayerMinute(todayPrayer.asr));
        drawLV(42, "MAGHRIB", formatPrayerMinute(todayPrayer.maghrib));
        drawLV(52, "ISYA", formatPrayerMinute(todayPrayer.isha));
      }
      display.display();
      break;
    }

    case MENU_GPS:
      drawHeader("GNSS TEL0157 LIVE");
      if (!gnssReady) {
        display.setCursor(0,18); display.println("GNSS TIDAK TERDETEKSI");
        display.println("Cek I2C 0x20 / switch");
      } else {
        drawLV(13, "FIX*", gnssDataValid ? "DATA VALID" : "MENUNGGU");
        drawLV(23, "SAT", String(gnssSatellites));
        drawLV(33, "LAT", String(gnssLatitude,5));
        drawLV(43, "LON", String(gnssLongitude,5));
        drawLV(53, "LOCK", gnssLockEnabled ? (String("ON ")+String(gnssLockRadiusM,0)+"m") : "OFF");
      }
      display.display();
      break;

    case MENU_PHONE:
      drawHeader(btName.c_str());
      drawLV(13, "BT", btConnected ? "TERSAMBUNG" : "MENUNGGU");
      drawLV(23, "BATERAI", phBattery >= 0 ? String(phBattery) + "%" : String("-"));
      drawLV(33, "JAM", clockText());
      drawLV(43, "TUJUAN", gotoIndex >= 0 ? gpsLocations[gotoIndex].name : String("-"));
      drawLV(53, "RAM", String(ESP.getFreeHeap() / 1024) + " KB");
      display.display();
      break;

    default: break;
  }
}
// ==========================================
// SETUP & LOOP
// ==========================================
void setup() {
  Serial.setRxBufferSize(1024);   // baris panjang dari aplikasi PC (harus sebelum begin)
  Serial.begin(115200);
  delay(300);

  audioBegin();  // VRL audio engine; jika modul gagal, fitur robot lain tetap berjalan

  rgbInit();

  Wire.begin(OLED_SDA, OLED_SCL);
  Wire.setClock(400000);          // OLED lebih cepat -> loop tidak lama tertahan
  oledReady = display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS);
  if (!oledReady) Serial.println("OLED TIDAK DITEMUKAN (program tetap jalan)");

  loadRobotIdentity();
  voiceEnabled = robotPrefs.getBool("voice", true);
  motorSetup();
  sonarSetup();
  {
    const long chip = strtol(robotId.substring(3, 7).c_str(), nullptr, 16);
    robotCharacter = robotPrefs.getUChar("karakter", chip % 4) % 4;
    voicePitch = 80 + (chip / 4) % 41;   // 80..120 persen
  }
  imuLoadOffsets();
  imuBegin();
  if (!imuReady) Serial.println("IMU MPU6050 TIDAK DITEMUKAN (program tetap jalan)");
  gpsInit();
  sscBegin();
  randomSeed(esp_random());

  pinMode(PS4_LED_PIN, OUTPUT);
  ps4LedReady = true;
  setPs4Indicator(false);
  pinMode(0, INPUT_PULLUP);
  setenv("TZ", "WIB-7", 1);
  tzset();
  btBuffer.reserve(LINE_MAX_LEN);
  btName = "VOLIOFUN-" + robotName + "-" + robotId.substring(3, 7);
  Serial.println("BLUETOOTH: " + btName);
  if (!SerialBT.begin(btName)) Serial.println("Bluetooth gagal");

#if ENABLE_WIFI
  if (wifiConfigured) startWifiConnect();
#endif

  showBootScreen();

  currentExpression = HAPPY;
  moodStart = millis();
  emotionPost(SURPRISED, EMO_INTERACTION, 2800UL, "SELAMAT DATANG!");
  personalityLastActivity = millis();
  personalityMoodUntil = 0;
  lastBlink = millis();
  nextIdleMove = millis() + 15000;

  // posisi awal: tengah (SSC juga default 1500)
  sscMove(svCtr, 800);

  Serial.println();
  Serial.println("NARAYAN VOLIOFUN v1.9.20 VRL INTONASI INDONESIA READY");
  Serial.print("ROBOT: "); Serial.print(robotName); Serial.print("  ID: "); Serial.println(robotId);
  Serial.print("SSC  : baud "); Serial.print(sscBaud); Serial.print(", servo ch "); Serial.print(svCh);
  Serial.print(", batas "); Serial.print(svMin); Serial.print("-"); Serial.println(svMax);
  Serial.println("Ketik 'help' untuk daftar perintah.");
}

void loop() {
  processSerial();
#if ENABLE_WIFI
  updateWifi();
#endif
  sscPoll();
  rgbUpdate();
  imuUpdateCal();
  imuUpdateMotion();
  personalityUpdate();
  spontaneousUpdate();
  gpsUpdate();
  emotionGpsUpdate();
  emotionUpdate();
  clockPrayerUpdate();
  voiceFollow();
  buzzerUpdate();
  updateGesture();
  updateAnimation();

  bluetoothUpdate();
  exploreUpdate();
  motorUpdate();
  buttonUpdate();
  updateGoto();

  if (millis() - lastDisplay >= 100) {
    lastDisplay = millis();
    drawScreen();  // OLED face/menu lama tetap aktif jika OLED terpasang
  }
}
