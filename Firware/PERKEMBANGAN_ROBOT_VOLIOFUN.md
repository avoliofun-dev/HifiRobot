# Perkembangan Robot VOLIOFUN (Narayan Humanoid Core)

Dokumen ini merangkum riwayat versi firmware dari file `VOLIOFUN_v1_9_20_1_BOOT_OPENING.ino`.
Robot default bernama **Jaka**, berbasis ESP32 + RTRobot SSC, dengan OLED, IMU, GNSS, audio I2S, dan roda.

## Asal-usul

Firmware ini diturunkan dari **NARAYAN VOLIOFUN INTEGRATED** (versi robot beroda). Bagian roda/relay/navigasi RSSI lama dihapus dan diganti driver servo humanoid, lalu roda DC ditambahkan kembali pada versi akhir.

## Garis waktu versi

| Versi | Fokus | Isi utama |
|---|---|---|
| v1.0 | Dasar humanoid | Wajah OLED 10 ekspresi, identitas permanen di NVS, protokol @URMK (USB, WiFi TCP 7788, UDP 7789), driver RTRobot SSC via UART2, 1 servo interaksi dengan batas aman dan gerakan, PS4 mode AI/MANUAL |
| v1.1 | Banyak servo | Perintah `ssc` diperpanjang (440 karakter) untuk panel 32 channel, buffer RX serial dan I2C OLED dipercepat |
| v1.2 | IMU | MPU6050 (0x68) dan kalibrasi gyro non-blocking, offset disimpan di NVS (`imu`, `imucal`, `imuclear`) |
| v1.3 | Keamanan | SSC dibatasi throttle, perintah raw divalidasi, E-STOP menjadi latch (reset hanya via USB), PS4 disconnect menghentikan output |
| v1.3.1 | Indikator koneksi | LED biru GPIO2 untuk status stik/koneksi, notifikasi singkat di OLED |
| v1.3.3 | Sensor dan suara | 10 ekspresi, deteksi miring/guncangan, menu sensor, buzzer pasif |
| v1.4.0 | GNSS | DFRobot TEL0157 (Quectel L76K) via I2C, 8 waypoint di NVS, GPS lock/geofence |
| v1.5.0 | Personality | Bosan, mengantuk, tidur, bangun, marah saat diguncang |
| v1.6.0 | Jam dan sholat | Jam WIB via NTP, waktu sholat dihitung dari koordinat GNSS, notifikasi jam 09/12/15/18/21 |
| v1.7.0 | Health monitor | Perintah `health` (read-only): uptime, heap, OLED, IMU, GNSS, NTP, WiFi, SSC, E-STOP |
| v1.8.0 | Sensor intelligence | Klasifikasi orientasi (pitch/roll), aktivitas diam/bergerak/diguncang, indikasi jatuh (free-fall lalu benturan), perintah `imustatus` |
| v1.8.1 | Emotion engine | Respons ekspresi otomatis untuk event GPS, WiFi, PS4, startup, dan perintah jaringan, dengan sistem prioritas |
| v1.8.1b | Chat bridge | Perintah `chat` dan `say` lewat USB/WiFi, balasan JSON `@NARAYAN`, pesan tidak pernah dieksekusi sebagai perintah servo |
| v1.8.2 | LED RGB | Biru = WiFi, hijau = koneksi (PS4/HP), merah = link SSC, pembaruan non-blocking |
| v1.9.0 | VOLIOFUN LINK | Bluepad32/PS4 dihapus, diganti Bluetooth Classic ke HP: notifikasi, panggilan, navigasi, baterai, jam. Navigasi GNSS `goto <nama>`. Tombol BOOT: tekan = ganti halaman, tahan 1,5 detik = E-STOP |
| v1.9.13 | Kalibrasi roda | Trim PWM kiri/kanan, ramp arah aman, kompensasi motor |
| v1.9.16 | Audio MAX98357A | Memakai pin audio yang terbukti (26/25/22), I2C dan motor dipetakan ulang, sintesis di task audio terpisah |
| v1.9.17 | VRL Syllable Engine | Teks dihitung per inti suku kata, kontur nada mengikuti emosi dan tanda baca |
| v1.9.20 | VRL intonasi Indonesia | Intonasi dan tempo bahasa Indonesia, jeda alami antar kata/kalimat |
| v1.9.20.1 | Boot opening | Animasi pembuka OLED 4 halaman (brand, identitas, status sistem dengan progress bar, kredit pengembang) |

Catatan: komentar riwayat di file tidak mencantumkan v1.9.18 sampai v1.9.20.1. Baris v1.9.20 dan v1.9.20.1 di atas disimpulkan dari isi kode (pesan `setup()`, konstanta `FIRMWARE`, dan fungsi `showBootScreen()`).

## Kemampuan saat ini (v1.9.20.1)

- **Tubuh**: servo humanoid via SSC (wave, nod, shake, sweep, peek, droop, think), dua motor DC dengan ramp dan deadman, jelajah otonom dengan sonar HC-SR04.
- **Wajah**: 10 ekspresi OLED, animasi mulut saat bicara, menu status/identitas/IMU/GPS/jam/HP.
- **Suara (VRL)**: bahasa robot berbasis suku kata, 12 gaya emosi, jalan di task FreeRTOS terpisah.
- **Kepribadian**: 4 karakter (ceria, penasaran, semangat, kalem), tingkah spontan, mengantuk malam hari.
- **Sensor**: IMU (miring, guncangan, benturan, indikasi jatuh), GNSS (lokasi, geofence, goto), jam WIB, waktu sholat.
- **Konektivitas**: Bluetooth Classic ke HP, WiFi TCP/UDP, protokol @URMK dengan HMAC-SHA256.
- **Keamanan**: E-STOP latch, roda mati saat boot, servo/konfigurasi hanya via USB atau HP, WiFi hanya info/identitas/wajah.

## Hal yang masih perlu dirapikan

1. Komentar header masih menyebut Bluepad32/PS4 dan "ESP32 + RTRobot SSC v1.8.2".
2. Versi tidak konsisten: `FIRMWARE` dan boot screen v1.9.20.1, pesan `setup()` v1.9.20.
3. Teks `help` dan `motorraw` menyebut pin motor IN1=25/IN2=26, padahal kode memakai 32/33/27/14.
4. Nama variabel/fungsi lama (`PS4_LED_PIN`, `setPs4Indicator`) sekarang berarti "HP tersambung".
5. Ambang deteksi jatuh/benturan masih awal dan perlu diuji pada rangka robot.
6. Arah fisik DEPAN/BELAKANG/KIRI/KANAN IMU perlu diverifikasi sesuai pemasangan.

## Persyaratan build

- Board package: **esp32 by Espressif** (bukan esp32_bluepad32)
- Library: Adafruit GFX, Adafruit SSD1306, DFRobot_GNSS, ArduinoJson 7
- Partisi: **Huge APP (3MB No OTA/1MB SPIFFS)**
