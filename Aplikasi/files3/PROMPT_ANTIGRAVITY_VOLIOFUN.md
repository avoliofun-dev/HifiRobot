Kembangkan proyek Android Kotlin "Voliofun Companion" yang sudah ada di folder ini menjadi aplikasi pengendali robot humanoid NARAYAN dengan UI/UX profesional.
ganti nama aplikasinya jadi Robot Smart notif

## Batasan
- Firmware ESP32 sudah jadi. JANGAN ubah protokol, dan jangan mengarang perintah atau data yang tidak ada di sini.
- Bluetooth Classic SPP, nama perangkat diawali "VOLIOFUN-" (unik tiap robot, mis. VOLIOFUN-Jaka-3F9A), satu JSON per baris diakhiri "\n".
- Tanpa server, cloud, atau analitik.

## Protokol
Perintah robot: {"type":"command","text":"<perintah>"}
Balasan perintah berupa teks biasa banyak baris. Balasan data JSON: {"ok":true} atau {"ok":false,"error":"..."}.

Data:
- {"type":"notification","app":"..","sender":"..","message":".."}  (sender maks 32, message maks 240)
- {"type":"call","caller":"..","number":".."} dan {"type":"call_end"}
- {"type":"battery","level":85}
- {"type":"time","hour":14,"minute":30,"second":0,"epoch":1790000000}
- {"type":"navigation","direction":"LEFT|RIGHT|STRAIGHT|UTURN","distance":"200 m","eta":"5 mnt"} dan {"type":"navigation_end"}
- {"type":"home"}  (menutup menu dan menghapus notifikasi/navigasi, kembali ke wajah)

## Banyak robot
Cari semua perangkat berawalan "VOLIOFUN-". Jika lebih dari satu, tampilkan daftar untuk dipilih. Ingat robot terakhir berdasarkan alamat MAC (bukan nama), sambung ulang hanya ke robot itu, dan sediakan tombol "Ganti robot".

## Desain
- Jetpack Compose + Material 3, tema gelap, aksen cyan, branding VOLIOFUN.
- Bahasa Indonesia. Tanpa kolom ketik perintah: semua aksi lewat tombol, kartu, slider, dan switch.
- Status koneksi selalu terlihat di atas. Tombol E-STOP merah besar selalu terlihat di semua layar.
- Navigasi bawah: Beranda, Gerak, Wajah, GPS, Lainnya.
- Tombol robot nonaktif saat belum tersambung. Setiap aksi memberi umpan balik (getar ringan + snackbar).

## Menu (setara menu stik PS4 versi lama)
1. Beranda: sambung/putus, kartu status, mode AI / MANUAL (`mode ai`, `mode manual`), tombol "Tampilkan wajah" ({"type":"home"}).
2. Test Gerakan: `do wave`, `do nod`, `do shake`, `do sweep`, `do peek`, `do droop`, `do think`.
3. Kontrol Manual (pengganti stik analog): slider `servo <pos>`, maksimal 1 kiriman per 100 ms, tombol Tengah (`servo center`), `servoon`, `servooff`. Batas slider dibaca dari baris "batas" pada balasan `status`, default 1000-2000.
4. Pilih Wajah (grid ikon): normal, mikir, maaf, kedip, ngantuk, senang, kaget, tidur, makasih, marah. Arah mata: lookleft, center, lookright, idle.
5. Status Servo: `status`, sekaligus `page status`.
6. Sensor MPU6050: `imustatus` + `page imu`.
7. GPS: `gps` + `page gps`; simpan lokasi `gpssave <nama>` (maks 14 huruf, dialog); daftar `gpslist` sebagai kartu dengan tombol Pergi (`goto <nama>`) dan Berhenti (`gotostop`); kunci area `gpslock <5-1000>` dan `gpsunlock`.
8. Identitas: `identity` + `page identity`.
9. Panduan Tombol: penjelasan fungsi tombol aplikasi dan tombol BOOT (tekan = ganti halaman, tahan 1,5 dtk = E-STOP).
10. Versi & Kesehatan: `health`.
11. Suara: `beep`, `talk`, switch `sound on|off`, dan "Ucapkan" berupa pilihan kalimat siap pakai `say <maks 21 huruf>`.
12. Jam & Sholat: `time` + `page clock`.
13. Info HP di OLED: `page phone`.

E-STOP mengirim `estop`. Jelaskan di dialog bahwa reset hanya bisa lewat USB (emergencyreset lalu servoon).
Tampilkan balasan teks robot dalam kartu yang rapi, dengan log mentah di layar terpisah.
Peringatkan pengguna: di mode AI, ganti wajah bisa menggerakkan servo; koneksi putus saat mode MANUAL memicu E-STOP.

14. Karakter: pilihan `karakter ceria|penasaran|semangat|kalem|auto`, tampilkan yang aktif (`karakter`), dan switch `spontan on|off`.
15. Roda (halaman "Gerak"): switch "Aktifkan roda" (`motoron` / `motoroff`, `motoron` ditolak saat E-STOP); joystick virtual layar sentuh yang mengirim `drive <x> <y>` (x belok, y maju/mundur, -100..100) tiap 100 ms selama disentuh, dan mengirim `drive 0 0` lalu `motorstop` saat dilepas; tombol BERHENTI besar (`motorstop`); status dari `motor`. Roda otomatis berhenti jika perintah tidak datang dalam 0,5 detik, jadi jangan kirim hanya sekali. Kirim `motorstop` juga saat aplikasi ke latar belakang (onStop) atau layar dikunci. Batas kecepatan dan pembalikan arah hanya dari USB, jadi tampilkan petunjuknya saja.
16. Jelajah (halaman "Gerak"): pilihan durasi 60/120/300 detik + tombol "Mulai jelajah" (`explore <detik>`), tombol "Berhenti jelajah" (`explorestop`), switch "Jalan-jalan otomatis" (`jalan on|off`). Tampilkan balasan "DITOLAK: ..." dari robot apa adanya (mis. roda belum aktif atau sensor jarak tidak terbaca). Beri peringatan tetap di layar: hanya di lantai datar tanpa tangga, selalu diawasi.

## Fitur HP
- Foreground service memegang koneksi Bluetooth agar tetap jalan di latar belakang, dengan sambung ulang otomatis yang bisa dimatikan.
- NotificationListenerService untuk WhatsApp dan WhatsApp Business, hanya setelah pengguna memberi izin. Abaikan ringkasan grup dan duplikat.
- Panggilan masuk dideteksi dari notifikasi kategori panggilan; kirim call_end saat notifikasinya hilang.
- Switch: teruskan notifikasi (on/off) dan sembunyikan isi pesan.
- Jangan simpan isi notifikasi secara permanen dan jangan baca database WhatsApp.
- Kirim baterai dan waktu saat tersambung, lalu tiap 30 detik.

## Cara kerja
Kerjakan bertahap, dan pastikan APK debug berhasil di-build di akhir tiap tahap:
1. Tampilan baru + koneksi + semua menu.
2. Foreground service + baterai/waktu.
3. Notifikasi WhatsApp + panggilan.
Setelah tiap tahap, beri daftar singkat yang harus saya uji, lalu tunggu konfirmasi saya.


## Tahap 3 sudah ada kodenya (pakai, jangan tulis ulang dari nol)
Folder proyek berisi LinkHub.kt (koneksi Bluetooth bersama), LinkService.kt (foreground service, kirim jam + baterai tiap 30 detik),
NotificationListener.kt (WhatsApp + panggilan masuk, buang duplikat, mode sembunyikan isi pesan) dan AndroidManifest.xml.
Jika UI dibangun ulang dengan Compose, pertahankan tiga file itu dan sambungkan UI ke LinkHub. Robot dicari berdasarkan nama
berawalan "VOLIOFUN" (bukan nama persis).
