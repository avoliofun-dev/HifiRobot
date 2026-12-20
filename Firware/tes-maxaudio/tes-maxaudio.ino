
#include <Arduino.h>
#include "driver/i2s.h"
#include <math.h>

// =====================================
// VOLIOFUN LAB - ROBOT VOICE GENERATOR
// ESP32 + MAX98357A
// =====================================

#define I2S_PORT I2S_NUM_0

#define PIN_BCLK 26
#define PIN_LRC  25
#define PIN_DIN  22

#define SAMPLE_RATE 44100
#define BUFFER_SIZE 256

int16_t bufferAudio[BUFFER_SIZE * 2];

float phase = 0;
float modPhase = 0;

// =====================================
// I2S SETUP
// =====================================

void setupAudio() {

  i2s_config_t config = {
    .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX),
    .sample_rate = SAMPLE_RATE,
    .bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT,
    .channel_format = I2S_CHANNEL_FMT_RIGHT_LEFT,
    .communication_format = I2S_COMM_FORMAT_I2S,
    .intr_alloc_flags = 0,
    .dma_buf_count = 8,
    .dma_buf_len = BUFFER_SIZE,
    .use_apll = false,
    .tx_desc_auto_clear = true,
    .fixed_mclk = 0
  };

  i2s_pin_config_t pins = {
    .mck_io_num = I2S_PIN_NO_CHANGE,
    .bck_io_num = PIN_BCLK,
    .ws_io_num = PIN_LRC,
    .data_out_num = PIN_DIN,
    .data_in_num = I2S_PIN_NO_CHANGE
  };

  i2s_driver_install(I2S_PORT, &config, 0, NULL);
  i2s_set_pin(I2S_PORT, &pins);
  i2s_zero_dma_buffer(I2S_PORT);
}

// =====================================
// ROBOT TONE ENGINE
// =====================================

void robotTone(float frequency,
               int duration,
               float modulation,
               float depth,
               float volume) {

  int total = SAMPLE_RATE * duration / 1000;

  int generated = 0;

  float localPhase = 0;
  float localMod = 0;

  while (generated < total) {

    int count = min(BUFFER_SIZE, total - generated);

    for (int i = 0; i < count; i++) {

      float mod = sin(localMod) * depth;

      float freq = frequency + mod;

      localPhase += 2.0 * PI * freq / SAMPLE_RATE;
      localMod += 2.0 * PI * modulation / SAMPLE_RATE;

      float wave =
        sin(localPhase) * 0.65 +
        sin(localPhase * 2.0) * 0.20 +
        sin(localPhase * 3.0) * 0.10;

      // Envelope sederhana
      float envelope = 1.0;

      int position = generated + i;

      if (position < 500)
        envelope = (float)position / 500.0;

      int remaining = total - position;

      if (remaining < 1000)
        envelope *= (float)remaining / 1000.0;

      int16_t sample =
        (int16_t)(wave * volume * envelope * 11000);

      bufferAudio[i * 2] = sample;
      bufferAudio[i * 2 + 1] = sample;
    }

    size_t written = 0;

    i2s_write(
      I2S_PORT,
      bufferAudio,
      count * 2 * sizeof(int16_t),
      &written,
      portMAX_DELAY
    );

    generated += count;
  }
}

// =====================================
// SILENCE
// =====================================

void robotSilence(int duration) {

  memset(bufferAudio, 0, sizeof(bufferAudio));

  int total = SAMPLE_RATE * duration / 1000;

  while (total > 0) {

    int count = min(BUFFER_SIZE, total);

    size_t written = 0;

    i2s_write(
      I2S_PORT,
      bufferAudio,
      count * 2 * sizeof(int16_t),
      &written,
      portMAX_DELAY
    );

    total -= count;
  }
}

// =====================================
// ROBOT SOUND EFFECTS
// =====================================

void startupSound() {

  Serial.println("ROBOT STARTUP");

  robotTone(350, 150, 8, 70, 0.5);
  robotTone(500, 150, 12, 100, 0.5);
  robotTone(700, 250, 18, 150, 0.5);

  robotSilence(100);

  robotTone(900, 350, 20, 180, 0.5);
}

void confirmationSound() {

  Serial.println("SYSTEM OK");

  robotTone(650, 120, 15, 60, 0.5);
  robotTone(900, 180, 20, 80, 0.5);
}

void errorSound() {

  Serial.println("SYSTEM ERROR");

  robotTone(400, 250, 8, 100, 0.5);
  robotSilence(100);
  robotTone(280, 400, 10, 100, 0.5);
}

void scanningSound() {

  Serial.println("SCANNING");

  for (int i = 0; i < 4; i++) {

    robotTone(500 + i * 120, 100, 25, 120, 0.4);

    robotSilence(60);
  }
}

void shutdownSound() {

  Serial.println("ROBOT SHUTDOWN");

  robotTone(900, 180, 15, 80, 0.5);
  robotTone(650, 180, 12, 80, 0.5);
  robotTone(400, 350, 8, 60, 0.5);
}

// =====================================
// ROBOT SPEECH-LIKE SOUND
// =====================================

void robotSpeak(String message) {

  Serial.println("ROBOT: " + message);

  for (int i = 0; i < message.length(); i++) {

    char c = message[i];

    if (c == ' ') {

      robotSilence(150);
      continue;
    }

    int freq = 350 + (c % 30) * 18;

    robotTone(freq, 90, 25, 150, 0.35);

    robotSilence(25);
  }
}

// =====================================
// SETUP
// =====================================

void setup() {

  Serial.begin(115200);

  delay(1000);

  setupAudio();

  Serial.println();
  Serial.println("==========================");
  Serial.println(" VOLIOFUN ROBOT VOICE");
  Serial.println("==========================");

  startupSound();

  robotSilence(300);

  robotSpeak("HELLO HUMAN");

  confirmationSound();
}

// =====================================
// LOOP
// =====================================

void loop() {

  if (Serial.available()) {

    char command = Serial.read();

    switch (command) {

      case '1':
        startupSound();
        break;

      case '2':
        confirmationSound();
        break;

      case '3':
        errorSound();
        break;

      case '4':
        scanningSound();
        break;

      case '5':
        shutdownSound();
        break;

      case '6':
        robotSpeak("HELLO HUMAN");
        break;

      case '7':
        robotSpeak("SYSTEM READY");
        break;
    }
  }
}
