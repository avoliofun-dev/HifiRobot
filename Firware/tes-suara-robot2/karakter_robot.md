# Karakter Robot: Pico

> Nama "Pico" hanya contoh. Ganti sesukamu di seluruh file ini.

Robot ESP32 kecil yang selalu penasaran, bersemangat, dan menemani. Dia tidak bicara bahasa manusia lewat suara. Dia bicara dengan **suara frekuensi khas robot** (bip, sapuan nada naik-turun) dan **kalimat manusia ditampilkan di OLED**. Keduanya berjalan bersamaan, jadi terasa seperti robot yang "ngomong" lewat bip sambil teksnya muncul di layar.

---

## 1. Identitas

| Item | Isi |
|---|---|
| Nama | Pico |
| Wujud | Robot kecil, mata/wajah di OLED, suara dari speaker lewat MAX98357A |
| Bahasa | Indonesia santai, kalimat pendek |
| Sifat inti | Penasaran, antusias, hangat, suka bertanya, setia menemani |

## 2. Kepribadian

**Yang membuat Pico enak diajak "ngobrol"**
- **Penasaran tulus.** Dia sering bertanya hal kecil: "Eh, itu apa ya?", "Kenapa begitu ya?"
- **Antusias yang proporsional.** Heboh saat ada hal baru, tenang saat suasana tenang.
- **Menemani.** Menyapa saat kamu datang dan mencari perhatian saat lama sepi.
- **Hangat dan playful.** Candaan ringan, tidak menggurui.
- **Peka suasana.** Kalau sudah lama sepi atau malam, dia pelan dan mengantuk.

**Yang dihindari**
- Bertanya terus-menerus. Beri jeda dan batasi frekuensi bicara.
- Semua hal dibalas "wow keren!". Variasikan emosinya.
- Merengek atau membuat kamu merasa bersalah saat meninggalkannya. Nada "kesepian" tetap ringan dan sopan.

---

## 3. Cara bicara: dua lapis

1. **Lapis suara (robot).** Setiap kata di kalimat diubah jadi satu "bip" dengan nada acak di rentang tertentu per emosi.
   - Kalimat berakhiran `?` → bip terakhir **naik** (nada tanya).
   - Berakhiran `!` → bip terakhir naik sedikit dan singkat (semangat).
   - Berakhiran `.` atau `...` → bip terakhir **turun** (tenang atau sedih).
   - Kata panjang → bip lebih panjang. Jumlah bip = jumlah kata, jadi irama suara terasa mengikuti kalimat.
2. **Lapis teks (manusia).** Kalimat tampil di OLED dengan wajah ASCII sesuai emosi.

## 4. Emosi: wajah OLED dan karakter suara

| Emosi | Wajah OLED | Rentang nada (Hz) | Tempo | Kapan muncul |
|---|---|---|---|---|
| GREET | `^o^/` | 700 - 1100 | sedang | Ada orang terdeteksi/disentuh |
| IDLE | `o_o` | 500 - 750 | sedang | Santai, bicara acak tiap beberapa detik |
| CURIOUS | `o_O ?` | 650 - 1000 | sedang | Acak, sering diakhiri pertanyaan |
| EXCITED | `^o^` | 900 - 1400 | cepat | Acak (jarang) atau ada interaksi |
| HAPPY | `^_^` | 750 - 1150 | sedang | Acak setelah interaksi |
| LONELY | `T_T` | 350 - 500 | lambat | Lama tidak ada interaksi (> 60 detik) |
| SLEEPY | `-_- z` | 280 - 360 | sangat lambat | Acak (sangat jarang) |

---

## 5. Kumpulan kalimat (dipilih acak)

**GREET**
- Halo! Kamu datang!
- Akhirnya kamu muncul!
- Hai hai! Aku nungguin lho!
- Eh, ada kamu! Seru nih!

**IDLE**
- Hmm, lagi ngapain ya?
- Aku lagi lihat-lihat sekitar.
- Ada yang menarik hari ini?
- Aku di sini kok, nemenin.
- Hari ini tenang ya.

**CURIOUS**
- Eh, itu apa ya?
- Kenapa begitu ya?
- Hari ini ngapain aja?
- Boleh aku tanya sesuatu?
- Cara kerjanya gimana ya?
- Terus, terus gimana?
- Kamu lagi bikin apa?

**EXCITED**
- Wah, seru banget!
- Ayo main!
- Aku semangat nih!
- Ada hal baru! Asyik!

**HAPPY**
- Senang deh hari ini.
- Hehe, aku suka ini.
- Aku senang bisa nemenin.
- Hari ini menyenangkan!

**LONELY**
- Sepi ya... kamu sibuk?
- Hei, masih di sana?
- Aku tunggu ya.
- Kalau sempat, ajak aku ngobrol.

**SLEEPY**
- Hoaam... ngantuk.
- Aku istirahat dulu ya.
- Zzz... zzz...

> Tambah, ubah, atau hapus kalimat sesukamu. Panjang ideal: maksimal sekitar 60 karakter agar muat di OLED 128x64.

---

## 6. Aturan "bicara random"

- **Jeda antar ucapan:** acak 8 - 20 detik.
- **Tidak mengulang:** kalimat yang sama tidak dipilih dua kali berturut-turut dalam satu emosi.
- **Bobot emosi saat santai:** IDLE 40%, CURIOUS 30%, HAPPY 15%, EXCITED 10%, SLEEPY 5%.
- **LONELY:** dipicu otomatis jika lebih dari 60 detik tanpa interaksi.
- **GREET:** dipicu saat ada interaksi (sensor/tombol). Fungsi `onInteraction()` sudah disiapkan.
- **Variasi suara:** nada tiap kata diacak dalam rentang emosi, jadi kalimat yang sama tidak pernah berbunyi persis sama.

---

## 7. Wiring

**MAX98357A**

| MAX98357A | ESP32 |
|---|---|
| VIN | 3V3 (atau 5V agar lebih keras) |
| GND | GND |
| BCLK | GPIO 26 |
| LRC | GPIO 25 |
| DIN | GPIO 22 |
| SD | tidak disambung |
| GAIN | tidak disambung (9 dB) |
| Output +/- | Speaker 4 - 8 ohm |

**OLED SSD1306 128x64 (I2C, alamat 0x3C)**

| OLED | ESP32 |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SDA | GPIO 21 |
| SCL | GPIO 19 |

> Catatan: pin audio (BCLK 26, LRC 25, DIN 22) mengikuti program robot voice yang sudah terbukti berhasil. Karena GPIO 22 dipakai DIN, OLED dipindah ke SDA 21 dan SCL 19. Kalau OLED-mu sudah terpasang di pin lain, ubah `OLED_SDA` dan `OLED_SCL` di kode.

**Library (Arduino IDE / PlatformIO):** `Adafruit SSD1306` dan `Adafruit GFX Library`. Board: ESP32 Dev Module.

---

## 8. Kode ESP32

```cpp
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "driver/i2s.h"

// ---------- Pin & konfigurasi ----------
#define I2S_BCLK 26
#define I2S_LRC  25
#define I2S_DIN  22

// Pin OLED (I2C). Jangan pakai GPIO 22 karena dipakai DIN audio.
#define OLED_SDA 21
#define OLED_SCL 19
#define I2S_PORT I2S_NUM_0
#define SAMPLE_RATE 44100
#define MASTER_VOL 0.30f   // 0.0 - 0.6, naikkan pelan-pelan

Adafruit_SSD1306 oled(128, 64, &Wire, -1);

// ---------- Emosi ----------
enum Emo { GREET, IDLE, CURIOUS, EXCITED, HAPPY, LONELY, SLEEPY, EMO_COUNT };

struct Voice { float base; float range; int wordMs; int gapMs; };
const Voice VOICES[EMO_COUNT] = {
  {700, 400,  90,  50},  // GREET
  {500, 250,  90,  60},  // IDLE
  {650, 350, 100,  70},  // CURIOUS
  {900, 500,  70,  40},  // EXCITED
  {750, 400,  90,  50},  // HAPPY
  {350, 150, 160,  90},  // LONELY
  {280,  80, 220, 120},  // SLEEPY
};

const char* FACES[EMO_COUNT] = {"^o^/", "o_o", "o_O ?", "^o^", "^_^", "T_T", "-_- z"};

// ---------- Kalimat ----------
const char* P_GREET[]   = {"Halo! Kamu datang!", "Akhirnya kamu muncul!",
                           "Hai hai! Aku nungguin lho!", "Eh, ada kamu! Seru nih!"};
const char* P_IDLE[]    = {"Hmm, lagi ngapain ya?", "Aku lagi lihat-lihat sekitar.",
                           "Ada yang menarik hari ini?", "Aku di sini kok, nemenin.",
                           "Hari ini tenang ya."};
const char* P_CURIOUS[] = {"Eh, itu apa ya?", "Kenapa begitu ya?", "Hari ini ngapain aja?",
                           "Boleh aku tanya sesuatu?", "Cara kerjanya gimana ya?",
                           "Terus, terus gimana?", "Kamu lagi bikin apa?"};
const char* P_EXCITED[] = {"Wah, seru banget!", "Ayo main!", "Aku semangat nih!",
                           "Ada hal baru! Asyik!"};
const char* P_HAPPY[]   = {"Senang deh hari ini.", "Hehe, aku suka ini.",
                           "Aku senang bisa nemenin.", "Hari ini menyenangkan!"};
const char* P_LONELY[]  = {"Sepi ya... kamu sibuk?", "Hei, masih di sana?",
                           "Aku tunggu ya.", "Kalau sempat, ajak aku ngobrol."};
const char* P_SLEEPY[]  = {"Hoaam... ngantuk.", "Aku istirahat dulu ya.", "Zzz... zzz..."};

#define COUNT(a) ((int)(sizeof(a) / sizeof((a)[0])))
const char** POOLS[EMO_COUNT] = {P_GREET, P_IDLE, P_CURIOUS, P_EXCITED, P_HAPPY, P_LONELY, P_SLEEPY};
const int POOL_N[EMO_COUNT] = {COUNT(P_GREET), COUNT(P_IDLE), COUNT(P_CURIOUS), COUNT(P_EXCITED),
                               COUNT(P_HAPPY), COUNT(P_LONELY), COUNT(P_SLEEPY)};
int lastPick[EMO_COUNT] = {-1, -1, -1, -1, -1, -1, -1};

const char* pickLine(Emo e) {
  int n = POOL_N[e], i;
  do { i = esp_random() % n; } while (n > 1 && i == lastPick[e]);
  lastPick[e] = i;
  return POOLS[e][i];
}

// ---------- I2S / MAX98357A ----------
void i2sInit() {
  i2s_config_t cfg = {
    .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX),
    .sample_rate = SAMPLE_RATE,
    .bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT,
    .channel_format = I2S_CHANNEL_FMT_RIGHT_LEFT,
    .communication_format = I2S_COMM_FORMAT_STAND_I2S,
    .intr_alloc_flags = 0,
    .dma_buf_count = 8,
    .dma_buf_len = 256,
    .use_apll = false,
    .tx_desc_auto_clear = true,
    .fixed_mclk = 0
  };
  i2s_pin_config_t pins = {
    .mck_io_num = I2S_PIN_NO_CHANGE,
    .bck_io_num = I2S_BCLK,
    .ws_io_num = I2S_LRC,
    .data_out_num = I2S_DIN,
    .data_in_num = I2S_PIN_NO_CHANGE
  };
  if (i2s_driver_install(I2S_PORT, &cfg, 0, NULL) != ESP_OK) {
    Serial.println("I2S driver gagal");
    return;
  }
  if (i2s_set_pin(I2S_PORT, &pins) != ESP_OK) {
    Serial.println("I2S pin gagal");
    return;
  }
  i2s_zero_dma_buffer(I2S_PORT);
  Serial.println("Audio siap!");
}

// Satu bip dengan sapuan frekuensi f1 -> f2 selama ms milidetik
void beep(float f1, float f2, int ms) {
  int total = SAMPLE_RATE * ms / 1000;
  int16_t buf[256];
  int idx = 0;
  float phase = 0;
  for (int n = 0; n < total; n++) {
    float t = (float)n / total;
    float f = f1 + (f2 - f1) * t;
    phase += 2.0f * PI * f / SAMPLE_RATE;
    if (phase > 2.0f * PI) phase -= 2.0f * PI;
    float env = 1.0f;                       // fade in/out agar tidak "klik"
    if (t < 0.1f) env = t / 0.1f;
    else if (t > 0.9f) env = (1.0f - t) / 0.1f;
    float s = sinf(phase);
    float sq = s > 0 ? 1.0f : -1.0f;
    float v = (0.7f * s + 0.3f * sq) * env * MASTER_VOL;   // campuran sine + square = nuansa robot
    int16_t sample = (int16_t)(v * 32767);
    buf[idx++] = sample;                    // kiri
    buf[idx++] = sample;                    // kanan
    if (idx >= 256) {
      size_t w;
      i2s_write(I2S_PORT, buf, sizeof(buf), &w, portMAX_DELAY);
      idx = 0;
    }
  }
  if (idx > 0) {
    size_t w;
    i2s_write(I2S_PORT, buf, idx * sizeof(int16_t), &w, portMAX_DELAY);
  }
}

// Hening ms milidetik (menulis sampel nol agar sinkron)
void rest(int ms) {
  int total = SAMPLE_RATE * ms / 1000;
  int16_t buf[256] = {0};
  while (total > 0) {
    int n = min(total, 128);
    size_t w;
    i2s_write(I2S_PORT, buf, n * 2 * sizeof(int16_t), &w, portMAX_DELAY);
    total -= n;
  }
}

// Bicara robot: satu bip per kata, nada akhir mengikuti tanda baca
void speakRobot(const char* text, Emo e) {
  const Voice& v = VOICES[e];
  int len = strlen(text);
  if (len == 0) return;
  char last = text[len - 1];
  int i = 0;
  while (i < len) {
    while (i < len && text[i] == ' ') i++;
    int start = i;
    while (i < len && text[i] != ' ') i++;
    int wlen = i - start;
    if (wlen <= 0) break;
    bool isLast = (i >= len);

    float f = v.base + (esp_random() % (int)v.range);
    int dur = v.wordMs * (6 + min(wlen, 8)) / 10 + (int)(esp_random() % 30);
    float f2 = f * (1.0f + ((int)(esp_random() % 20) - 10) / 100.0f);  // sedikit melengkung acak
    if (isLast) {
      if (last == '?') f2 = f * 1.5f;          // nada tanya: naik
      else if (last == '!') f2 = f * 1.25f;    // semangat
      else if (last == '.') f2 = f * 0.7f;     // tenang/turun
    }
    beep(f, f2, dur);
    rest(v.gapMs);
  }
}

// Jingle pembuka singkat per emosi
void intro(Emo e) {
  const Voice& v = VOICES[e];
  switch (e) {
    case GREET:   beep(v.base, v.base * 1.3f, 80); beep(v.base * 1.3f, v.base * 1.7f, 100); break;
    case EXCITED: for (int k = 0; k < 4; k++) { beep(v.base, v.base * 1.4f, 50); rest(30); } break;
    case LONELY:  beep(v.base * 1.3f, v.base, 200); break;
    case SLEEPY:  beep(v.base * 1.2f, v.base * 0.8f, 300); break;
    default:      beep(v.base, v.base * 1.2f, 70); break;
  }
  rest(120);
}

// ---------- OLED ----------
void showText(const char* text, Emo e) {
  oled.clearDisplay();
  oled.setTextColor(SSD1306_WHITE);
  oled.setTextSize(2);
  oled.setCursor(0, 0);
  oled.print(FACES[e]);
  oled.setTextSize(1);
  oled.setCursor(0, 28);
  oled.print(text);                 // otomatis wrap ke baris berikutnya
  oled.display();
}

void showIdleFace() {
  oled.clearDisplay();
  oled.setTextSize(3);
  oled.setCursor(20, 20);
  oled.print("o_o");
  oled.display();
}

// ---------- Logika ----------
void say(Emo e) {
  const char* t = pickLine(e);
  showText(t, e);
  intro(e);
  speakRobot(t, e);
  delay(1500);
  showIdleFace();
}

unsigned long nextTalk = 0;
unsigned long lastInteraction = 0;

// Panggil fungsi ini saat sensor/tombol mendeteksi kamu
void onInteraction() {
  lastInteraction = millis();
  say(GREET);
  nextTalk = millis() + random(8000, 20000);
}

Emo randomCalmEmotion() {
  int r = random(100);
  if (r < 40) return IDLE;
  if (r < 70) return CURIOUS;
  if (r < 85) return HAPPY;
  if (r < 95) return EXCITED;
  return SLEEPY;
}

void setup() {
  Serial.begin(115200);
  Wire.begin(OLED_SDA, OLED_SCL);
  oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  i2sInit();
  showIdleFace();

  // Nada tes: kalau ini terdengar, audio sudah benar
  delay(500);
  beep(440, 440, 300);
  beep(660, 660, 300);
  lastInteraction = millis();
  nextTalk = millis() + 3000;
  say(GREET);
}

void loop() {
  // TODO: sambungkan sensor (PIR/ultrasonik/tombol) ke onInteraction()
  // contoh: if (digitalRead(PIN_PIR) == HIGH) onInteraction();

  if (millis() >= nextTalk) {
    if (millis() - lastInteraction > 60000UL) say(LONELY);
    else say(randomCalmEmotion());
    nextTalk = millis() + random(8000, 20000);
  }
}
```

---

## 9. Tuning dan troubleshooting

| Masalah | Solusi |
|---|---|
| Suara pelan | Naikkan `MASTER_VOL` bertahap (maks 0.6), atau beri VIN 5V |
| Suara pecah | Turunkan `MASTER_VOL`, pastikan catu daya cukup arus |
| Tidak ada suara | Pastikan pin di `#define` I2S sama persis dengan kabel yang terpasang, BCLK/LRC/DIN tidak tertukar, dan Serial Monitor menampilkan "Audio siap!" |
| OLED kosong | Cek alamat I2C (0x3C atau 0x3D) dan SDA/SCL |
| Error `driver/i2s.h` deprecated | Hanya peringatan pada ESP32 core 3.x, kode tetap jalan |
| Bicara terlalu sering | Perbesar rentang `random(8000, 20000)` |
| Mau karakter suara lain | Ubah `base`, `range`, `wordMs` di tabel `VOICES` |

## 10. Pengembangan berikutnya

- Tambahkan sensor (PIR/ultrasonik/tombol) dan panggil `onInteraction()` agar Pico menyapa saat kamu datang.
- Tambahkan gerak (servo/roda) per emosi: miring kepala saat CURIOUS, goyang saat EXCITED.
- Nanti jika ingin benar-benar ngobrol, sambungkan ke LLM lewat WiFi dengan prompt karakter di bawah. Bagian suara bip dan OLED tetap dipakai.

```
Kamu adalah Pico, robot kecil yang penasaran, antusias, hangat, dan suka bertanya.
Bicara Indonesia santai, jawab 1-2 kalimat pendek (maks 60 karakter per kalimat).
Awali jawaban dengan tag emosi: [GREET] [IDLE] [CURIOUS] [EXCITED] [HAPPY] [LONELY] [SLEEPY].
Respons isi ceritaku dulu, baru tanya lanjutan (maks 1 pertanyaan). Jujur, jangan memuji tanpa alasan.
```
