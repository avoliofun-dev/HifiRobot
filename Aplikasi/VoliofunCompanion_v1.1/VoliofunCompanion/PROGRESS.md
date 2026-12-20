# Catatan Progres — VoliofunCompanion

**Terakhir diperbarui:** 20 Desember 2026

## Info Proyek
- **Nama Aplikasi:** Voliofun Companion v1.1 (`com.voliofun.companion.v11`)
- **Versi:** `1.1` (`versionCode = 2`)
- **Platform:** Android (Kotlin + Jetpack Compose, Material 3)
- **SDK:** `minSdk = 26`, `targetSdk = 34`, `compileSdk = 35` (Java 17)

---

## Status Fitur Saat Ini

### 1. Koneksi Bluetooth & Protokol
- [x] Manajemen izin Bluetooth (Android 12+ `BLUETOOTH_CONNECT`/`BLUETOOTH_SCAN` & legacy `ACCESS_FINE_LOCATION`) — `MainActivity.kt`
- [x] Discovery perangkat Bluetooth & device picker — `MainActivity.kt`, `BluetoothManager.kt`
- [x] Penyimpanan perangkat tersimpan (MAC/nama) & auto-reconnect — `RobotPreferences.kt`, `RobotState.kt`
- [x] Protokol komunikasi & parser respons (JSON ACK, batas servo, daftar GPS, log TX/RX/INFO) — `MessageProtocol.kt`, `RobotState.kt`

### 2. Kontrol & Layar Utama (5 Tab Navigasi)
- [x] **Beranda (`HomeScreen.kt`)** — Ringkasan status koneksi, mode robot (`AI` / `MANUAL`), dan respons terbaru
- [x] **Gerak (`MotionScreen.kt`)** — Kontrol gerak, motor, dan servo (posisi, batas min/max, enable/disable)
- [x] **Wajah (`FaceScreen.kt`)** — Pengaturan karakter/ekspresi wajah, suara, dan mode spontan
- [x] **GPS (`GpsScreen.kt`)** — Daftar lokasi GPS dan pengaturan radius geofence
- [x] **Lainnya (`MoreScreen.kt`)** — Pengaturan tambahan, log komunikasi, dan opsi lanjutan
- [x] **Komponen Bersama & Tema** — `CommonComponents.kt`, `Theme.kt`, serta dialog E-Stop & peringatan putus koneksi

---

## Riwayat & Log Progres

### 2026-12-15
- Inisialisasi struktur proyek Gradle & `AndroidManifest.xml`.
- Implementasi dasar tema (`Theme.kt`), komponen UI bersama (`CommonComponents.kt`), protokol (`MessageProtocol.kt`), preferensi (`RobotPreferences.kt`), dan `BluetoothManager.kt`.
- Pembuatan layar awal: `HomeScreen.kt`, `FaceScreen.kt`, dan `GpsScreen.kt`.

### 2026-12-16
- Pembaruan pada `RobotState.kt`, `RobotViewModel.kt`, `MotionScreen.kt`, `MoreScreen.kt`, dan `MainActivity.kt` (10:20–10:21).
- Build APK debug berhasil dibuat di `app/build/outputs/apk/debug/app-debug.apk` (10:47).

### 2026-12-18
- Pembuatan file `PROGRESS.md` untuk dokumentasi dan pelacakan progres pengembangan.

---

## Rencana / Tugas Selanjutnya
- [ ] *(Tambahkan target fitur, perbaikan bug, atau pengujian berikutnya di sini)*
