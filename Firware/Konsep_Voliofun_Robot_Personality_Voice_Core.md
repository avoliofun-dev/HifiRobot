# Konsep Voliofun Robot Personality & Voice Core

**Dokumen konsep --- Tahap awal berbasis ESP32**

## 1. Gambaran umum

Voliofun dikembangkan sebagai robot yang memiliki karakter komunikasi
khas: polos, ingin tahu, hangat, sedikit jenaka, dan ekspresif.
Inspirasi utamanya adalah **cara WALL·E dan EVE menampilkan kepribadian
melalui suara, intonasi, jeda, serta respons sederhana** --- bukan
meniru desain fisik atau menyalin suara/karakter mereka secara persis.

Tahap pertama berfokus pada **suara robot elektronik yang mudah
dikenali**, ekspresi wajah sederhana pada OLED, dan respons terhadap
sensor. Sistem dimulai dari ESP32 tanpa Raspberry Pi.

## 2. Tujuan tahap pertama

1.  Membentuk identitas suara Voliofun.
2.  Menghasilkan bunyi elektronik dengan variasi nada, ritme, dan jeda.
3.  Menampilkan ekspresi mata pada OLED sesuai keadaan robot.
4.  Membaca gerakan tubuh dari MPU6050.
5.  Membaca data lokasi dari modul GPS/GNSS.
6.  Menyiapkan struktur program agar kelak dapat dikembangkan menjadi
    sistem percakapan dan AI.

**Batasan penting:** versi awal menghasilkan efek suara elektronik,
bukan percakapan atau TTS bahasa Indonesia. Kemampuan berbicara dengan
kata-kata dan memahami ucapan akan menjadi tahap pengembangan
berikutnya.

## 3. Kepribadian Voliofun

  Sifat            Bentuk perilaku
  ---------------- -------------------------------------------------------
  Polos            Respons sederhana, tidak terdengar terlalu formal
  Penasaran        Memberi respons saat mendeteksi gerakan atau hal baru
  Hangat           Nada lembut dan bersahabat
  Ceria            Bunyi lebih ringan dan ritmis saat senang
  Ekspresif        Nada dan ekspresi OLED berubah mengikuti keadaan
  Sedikit jenaka   Sesekali memberi respons lucu tanpa berlebihan

Karakter harus konsisten. Voliofun tidak perlu selalu berbunyi; jeda dan
diam juga merupakan bagian dari ekspresi.

## 4. Arsitektur sistem

``` text
             SENSOR DAN INPUT
       ┌──────────┬──────────┬──────────┐
       │ MPU6050  │ GPS/GNSS │ Perintah │
       │ Gerakan  │ Lokasi   │ Serial   │
       └────┬─────┴────┬─────┴────┬─────┘
            └─────────┼──────────┘
                      ▼
              ┌───────────────┐
              │  ESP32 CORE   │
              │               │
              │ Sensor Reader │
              │ State Manager │
              │ Personality   │
              │ Sound Engine  │
              │ Face Manager  │
              └───────┬───────┘
                      │
             ┌────────┴────────┐
             ▼                 ▼
       ┌───────────┐     ┌────────────┐
       │ OLED      │     │ MAX98357A  │
       │ Ekspresi  │     │ Audio Amp  │
       └───────────┘     └─────┬──────┘
                              ▼
                           Speaker
```

ESP32 menjadi pengendali utama tahap pertama. Sensor mengirimkan data ke
ESP32; program menentukan keadaan robot; kemudian sistem memperbarui
ekspresi OLED dan mengeluarkan efek suara.

## 5. Perangkat keras

  Komponen                 Fungsi
  ------------------------ --------------------------------------------
  ESP32 DevKit V1          Pengendali utama
  OLED 0,96 inci SSD1306   Menampilkan mata dan ekspresi
  MAX98357A                Penguat audio digital I2S
  Speaker                  Mengeluarkan suara robot
  MPU6050                  Mendeteksi kemiringan dan gerakan
  GPS/GNSS DFRobot         Membaca koordinat dan data lokasi
  Modul ADC                Dibaca setelah tipe/model modul dipastikan

### Catatan modul ADC

Jenis modul ADC belum dipastikan. Jika menggunakan ADS1115, modul dapat
berbagi jalur I2C dengan OLED dan MPU6050 selama alamat I2C tidak
bertabrakan. Jika modul menggunakan keluaran analog, rancangan pin dan
pembacaannya akan berbeda. Pastikan tipe modul sebelum membuat wiring
dan kode final.

## 6. Konsep ekspresi dan keadaan robot

  --------------------------------------------------------------------------
  Keadaan           Pemicu contoh        Ekspresi OLED     Respons suara
  ----------------- -------------------- ----------------- -----------------
  NORMAL            Tidak ada kejadian   Mata santai       Diam atau bunyi
                    khusus                                 sangat singkat

  HAPPY             Perintah atau        Mata lebih cerah  Nada naik dan
                    kejadian                               ringan
                    menyenangkan                           

  CURIOUS           Gerakan/kemiringan   Mata membesar     Pola nada
                    terdeteksi           atau melihat ke   bertanya
                                         arah tertentu     

  SURPRISED         Perubahan mendadak   Mata membesar     Bunyi pendek dan
                                                           spontan

  SLEEPY            Tidak aktif dalam    Mata setengah     Nada rendah dan
                    waktu lama           tertutup          lambat

  ERROR             Sensor atau sistem   Ekspresi          Pola bunyi
                    bermasalah           peringatan        peringatan
  --------------------------------------------------------------------------

Pada tahap pertama, keadaan dapat dipicu oleh sensor MPU6050 dan
perintah melalui Serial Monitor. Pemicu otomatis lain ditambahkan
setelah sistem stabil.

## 7. Konsep suara robot

### Tahap suara elektronik

Suara awal dibuat dari pola nada, bukan rekaman kata. Setiap keadaan
memiliki pola tersendiri melalui kombinasi:

-   Frekuensi nada.
-   Durasi bunyi.
-   Jeda antar-nada.
-   Urutan nada naik atau turun.
-   Intensitas suara, jika pengaturan perangkat mendukungnya.

Contoh karakter pola:

-   **Senang:** beberapa nada pendek dengan arah nada naik.
-   **Penasaran:** dua atau tiga nada dengan pola seperti pertanyaan.
-   **Terkejut:** satu bunyi pendek yang tegas.
-   **Mengantuk:** nada rendah dengan durasi lebih panjang.
-   **Peringatan:** pola berulang yang mudah dibedakan.

### Tahap suara berikutnya

Setelah efek suara stabil, pengembangan dapat diarahkan ke:

1.  Fonem dan suku kata bahasa Indonesia.
2.  Pengucapan kata yang lebih jelas.
3.  Intonasi kalimat, tekanan kata, dan jeda alami.
4.  Beberapa mode emosi dengan karakter suara konsisten.
5.  Integrasi sistem TTS atau audio berbasis file jika dibutuhkan.

Target pengucapan bahasa Indonesia harus memperhatikan jumlah suku kata
dan pemenggalan yang wajar. Contoh: *komputer* (kom-pu-ter), *pelajaran*
(pe-la-ja-ran), dan *kapal selam* (ka-pal se-lam).

## 8. Rencana koneksi pin sementara

Pemetaan berikut merupakan **rancangan sementara**, bukan hasil
pengujian final. Pin yang diketahui sudah digunakan harus dipertahankan
atau dihindari.

  Fungsi           Pin ESP32 Catatan
  -------------- ----------- ----------------------------------------
  I2C SDA             GPIO21 OLED dan MPU6050
  I2C SCL             GPIO22 OLED dan MPU6050
  I2S BCLK            GPIO32 MAX98357A
  I2S LRC/WS          GPIO33 MAX98357A
  I2S DIN              GPIO4 MAX98357A; pastikan bebas
  GPS RX ESP32        GPIO34 GPS TX menuju ESP32 RX
  GPS TX ESP32        GPIO13 ESP32 TX menuju GPS RX; pastikan bebas

Jangan menggunakan kembali GPIO25, GPIO26, GPIO27, dan GPIO14 jika masih
dipakai untuk driver motor. GPIO18, GPIO19, dan GPIO23 juga perlu
dihindari berdasarkan pemakaian yang telah disebutkan sebelumnya.
GPIO16/17 berpotensi digunakan oleh komunikasi serial lain.

GPIO34 hanya mendukung input, sehingga cocok untuk RX GPS tetapi tidak
untuk TX. GPIO4 dan GPIO13 harus diperiksa kembali sebelum wiring
dilakukan. Jika salah satunya sudah digunakan, susun ulang pemetaan pin
berdasarkan daftar pin aktual.

### Koneksi dasar modul

**OLED dan MPU6050 (I2C)** - VCC sesuai spesifikasi modul; untuk modul
yang mendukung 3,3 V gunakan 3V3. - GND ke GND ESP32. - SDA ke GPIO21. -
SCL ke GPIO22.

**MAX98357A (I2S)** - VIN ke catu daya sesuai spesifikasi breakout;
banyak modul mendukung 5 V. - GND ke GND bersama. - BCLK ke GPIO32. -
LRC/WS ke GPIO33. - DIN ke GPIO4. - Speaker ke terminal keluaran speaker
MAX98357A, bukan langsung ke pin ESP32.

**GPS/GNSS** - TX modul ke GPIO34 (RX ESP32). - RX modul ke GPIO13 (TX
ESP32), bila diperlukan. - VCC mengikuti spesifikasi modul DFRobot yang
digunakan. - GND disatukan dengan GND ESP32.

Periksa tegangan logika dan kebutuhan daya modul berdasarkan nomor
model. Jangan menganggap semua modul GPS DFRobot memiliki tegangan catu
dan konfigurasi UART yang sama.

## 9. Perangkat lunak dan pembagian modul

Program ESP32 sebaiknya dipisahkan menjadi bagian-bagian berikut:

-   `SensorManager`: membaca MPU6050, GPS, dan ADC setelah model ADC
    diketahui.
-   `StateManager`: mengelola keadaan robot.
-   `PersonalityEngine`: memilih respons sesuai karakter Voliofun.
-   `SoundEngine`: memainkan pola suara melalui I2S.
-   `FaceEngine`: menggambar ekspresi pada OLED.
-   `CommandHandler`: menerima perintah uji melalui Serial Monitor.

Pemisahan ini membuat penambahan sensor atau perubahan karakter suara
tidak mengharuskan seluruh program ditulis ulang.

## 10. Tahapan implementasi

### V1 --- Robot Core

-   ESP32 membaca sensor yang sudah terpasang.
-   OLED menampilkan mata dasar.
-   MAX98357A mengeluarkan pola nada elektronik.
-   Perintah uji tersedia melalui Serial Monitor.

### V1.1 --- Personality

-   Menambahkan keadaan NORMAL, HAPPY, CURIOUS, SURPRISED, SLEEPY, dan
    ERROR.
-   Menautkan setiap keadaan dengan ekspresi dan pola suara.
-   Mencegah pembacaan sensor menimpa keadaan manual secara tidak
    sengaja.

### V1.2 --- Sensor Awareness

-   Menambahkan respons terhadap gerakan dan kemiringan.
-   Menampilkan status GPS jika data valid.
-   Mengintegrasikan ADC setelah tipe modul dipastikan.

### V2 --- Indonesian Voice

-   Mengembangkan pengucapan suku kata bahasa Indonesia.
-   Menambahkan intonasi, jeda, dan tekanan kata.
-   Menentukan apakah suara akan dibuat dari sintesis audio, potongan
    fonem, atau TTS.

### V3 --- Communication & AI

-   Menghubungkan ESP32 ke komputer atau Raspberry Pi sebagai otak
    tingkat lanjut.
-   Menambahkan mikrofon, pengenalan ucapan, percakapan, dan memori.
-   ESP32 tetap menangani sensor, ekspresi, audio, dan kontrol perangkat
    keras.

## 11. Kriteria keberhasilan tahap pertama

Tahap pertama dianggap berhasil apabila:

-   OLED dapat menampilkan beberapa ekspresi tanpa berkedip atau macet.
-   MAX98357A menghasilkan suara bersih dan konsisten.
-   Setiap keadaan memiliki pola suara yang mudah dibedakan.
-   MPU6050 dapat memicu respons penasaran tanpa mengganggu keadaan
    lain.
-   GPS dapat dibaca ketika memperoleh sinyal dan mengirim data valid.
-   Pembacaan sensor, tampilan, dan audio dapat berjalan bersamaan
    dengan stabil.

## 12. Hal yang perlu dikonfirmasi sebelum program final

1.  Apakah GPIO4 dan GPIO13 benar-benar belum digunakan?
2.  Apa tipe atau nomor model modul ADC yang dimiliki?
3.  Apa nomor model GPS/GNSS DFRobot?
4.  Berapa impedansi dan daya speaker yang akan dipakai?
5.  Apakah ESP32 menggunakan Arduino-ESP32 Core 2.x atau 3.x?

Setelah informasi tersebut dipastikan, wiring final dan program dapat
disusun sesuai perangkat nyata, tanpa bentrok dengan pin motor,
komunikasi serial, atau I2C.

------------------------------------------------------------------------

**Prinsip pengembangan:** Voliofun harus terasa memiliki kepribadian
melalui respons yang konsisten, bukan sekadar mengeluarkan bunyi. Mulai
dari suara elektronik dan ekspresi sederhana, uji kestabilan perangkat
keras, lalu tingkatkan secara bertahap menuju kemampuan berbicara dan
berinteraksi.
