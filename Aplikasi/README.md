 # VOLIOFUN Smart Display V1.0 (Fase 1-2)

## Wiring
```
ESP32 DevKit V1        OLED SSD1306
  3V3  --------------- VCC
  GND  --------------- GND
  GPIO22 ------------- SCL
  GPIO21 ------------- SDA
```

## Arsitektur dan alur data
```mermaid
flowchart LR
  A[HP Android] -- "SPP: JSON + newline" --> B[BluetoothManager]
  B --> C[MessageParser] --> D[AppState] --> E[DisplayManager] --> F[OLED]
  B -- "ok / error" --> A
```

## Instalasi dan upload
1. Pasang Arduino IDE 2.
2. Boards Manager: pasang **esp32 by Espressif Systems**.
3. Library Manager: pasang **Adafruit SSD1306**, **Adafruit GFX Library** (setujui dependensinya), **ArduinoJson** versi 7. Wire dan BluetoothSerial sudah termasuk.
4. Buka `VoliofunSmartDisplay.ino`. Board: **DOIT ESP32 DEVKIT V1** atau **ESP32 Dev Module**.
5. Jika muncul "Sketch too big", pilih Partition Scheme **Huge APP**.
6. Pilih port, klik Upload. Jika tertahan di "Connecting...", tahan tombol BOOT.

## Uji Fase 1 (OLED, tanpa HP)
Buka Serial Monitor 115200, line ending **Newline**, lalu kirim contoh di bawah.

## Uji Fase 2 (Bluetooth)
1. Di Pengaturan Bluetooth HP, pairing dengan `VOLIOFUN_DISPLAY`.
2. Pasang aplikasi **Serial Bluetooth Terminal**, pilih perangkat di tab Bluetooth Classic, set newline kirim ke LF.
3. Kirim contoh berikut satu per satu.

| Kirim | Hasil |
|---|---|
| `{"type":"time","hour":14,"minute":30}` | Jam di Home |
| `{"type":"battery","level":85}` | Baterai 85% |
| `{"type":"notification","app":"WhatsApp","sender":"Budi","message":"Halo Voliofun, ini pesan panjang untuk menguji gulir otomatis pada layar OLED kecil. Semoga terbaca dengan baik."}` | Notifikasi bergulir |
| `{"type":"navigation","direction":"LEFT","distance":"200 m","eta":"5 mnt"}` | Panah kiri (coba juga RIGHT, STRAIGHT, UTURN) |
| `{"type":"navigation_end"}` | Navigasi selesai |
| `{"type":"call","caller":"Andi"}` | Layar panggilan |
| `{"type":"call_end"}` | Panggilan selesai |
| `{"type":"status"}` | Status sistem (atau tekan BOOT) |
| `{"type":"home"}` | Kembali ke Home |
| `halo` | Balasan error `json` |

Uji timeout: diamkan 90 detik, Home menampilkan `BT ??`. Putuskan koneksi: `BT --` dan isi pesan terhapus.

## Troubleshooting
| Masalah | Solusi |
|---|---|
| Layar gelap / "OLED gagal" | Cek SDA/SCL; jika alamat modul 0x3D, ubah di `DisplayManager.cpp` |
| Gambar bergeser atau bergaris | Modul mungkin SH1106, bukan SSD1306 |
| Perangkat tidak muncul | Harus ESP32 klasik (bukan S2/S3/C3); restart board |
| Kirim tidak ada reaksi | Pastikan newline LF aktif |
| Emoji jadi `?` | Normal, font OLED hanya ASCII |
| Reset berulang | Ganti kabel atau sumber USB |

## Fase berikutnya
3: aplikasi Voliofun Companion + pairing. 4: notifikasi WhatsApp. 5: panggilan + baterai. 6: navigasi. 7: uji keseluruhan.
