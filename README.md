# Mochi 🍡 · v0.3

Mochi adalah teman meja virtual berbasis ESP32 dengan layar OLED 128 × 64. Tekan tombol pink untuk mengelus Mochi dan lihat perubahan ekspresinya.

## Tujuh ekspresi · v0.2

| Kondisi | Ekspresi | Teks OLED |
| --- | --- | --- |
| Saat menyala atau setelah reaksi selesai | Normal | Mochi |
| 1–2 elusan | Senang selama 2 detik | Kawaii! |
| 3–5 elusan | Malu | E-eh?! |
| 6 elusan atau lebih | Marah | Baka!! |
| 15 detik tanpa elusan | Kesepian | Miss you.. |
| 30 detik tanpa elusan | Tidur | Zzz... |
| Dibangunkan dengan satu elusan | Kaget selama 800 ms, lalu senang | NANI? → Kawaii! |

Hitungan kembali ke nol setelah 5 detik tanpa elusan. Saat Mochi bangun, timer dimulai ulang setelah ekspresi kaget selesai. Menahan tombol hanya dihitung sekali.

## Jalankan di Wokwi

1. Buka [proyek ESP32 baru](https://wokwi.com/projects/new/esp32).
2. Salin isi [diagram.json](diagram.json) dan [sketch.ino](sketch.ino) ke tab dengan nama yang sama.
3. Buka **Library Manager** dan tambahkan **U8g2** sesuai [libraries.txt](libraries.txt).
4. Klik ▶. Tunggu wajah Mochi muncul, lalu tekan dan lepas tombol pink enam kali dengan jeda sekitar setengah detik. Serial Monitor menampilkan hitungan 1 sampai 6 dan OLED menampilkan **Baka!!**.
5. Tunggu 5 detik dan tekan lagi. Hitungan mulai dari 1.

## Rangkaian

| ESP32 | Komponen | Fungsi |
| --- | --- | --- |
| 3V3 dan GND | VCC dan GND OLED SSD1306 | Daya |
| GPIO 21 | SDA OLED | Data I2C |
| GPIO 22 | SCL OLED | Clock I2C |
| GPIO 18 dan GND | Tombol | Input aktif saat LOW |

GPIO 18 memakai `INPUT_PULLUP`. Program menerima perubahan sinyal setelah stabil selama 50 ms. Setiap transisi stabil dari HIGH ke LOW menambah satu elusan. Serial Monitor menggunakan 115200 baud.

## Pengujian v0.2 di Wokwi

- [x] Ketujuh ekspresi tampil. Saat kesepian, satu elusan langsung membuat Mochi senang. Saat tidur, Mochi kaget lebih dulu.
- [x] Menahan tombol hanya menambah satu elusan.
- [x] Setelah 5 detik tanpa elusan, hitungan berikutnya mulai dari 1.

## Chapter D · Animasi wajah

[Coba Mochi di Wokwi](https://wokwi.com/projects/484398779089297409). Perhatikan mata saat mood masih `NORMAL`.

- [x] **D.1 · Melirik.** Setiap 500 ms, Mochi memilih target antara −3 dan +3 piksel. Kedua pupil bergerak satu piksel per langkah menuju target.
- [x] **D.2 · Berkedip.** Kelopak menutup selama 120 ms, diam selama 80 ms, lalu membuka selama 120 ms. Jeda antarkedipan biasa diacak antara 2 dan 6 detik. Peluang kedipan ganda sebesar 20%.
- [x] **D.3 · Animasi napas.** Saat Mochi dalam keadaan NORMAL, mata, pipi, dan mulut bergerak bersama hingga 2 piksel ke atas dan ke bawah setiap 4 detik. Tulisan tetap di tempatnya. `layar.sendBuffer()` mengirim gambar lengkap ke OLED setelah semua bagian wajah digambar.
- [x] **D.4.1 · Telinga kucing.** Dua pasang segitiga membentuk tepi dan bagian dalam telinga.
- [x] **D.4.2 · Gerakan telinga.** Telinga mengikuti napas, bergoyang saat senang, terlipat saat tidur, dan tegak saat kaget.
- [x] **D.5.1 · Hati melayang.** Versi awal menampilkan satu hati yang naik sambil bergoyang.
- [x] **D.5.2 · Beberapa hati sekaligus.** Setiap elusan memakai tempat kosong pertama dalam array berisi lima hati. Masing-masing terbang selama 1–2 detik. Saat semua tempat terisi, elusan tetap dihitung tanpa mengulang animasi yang sedang berjalan.
- [x] **D.6 · Transisi ekspresi.** Saat kembali ke NORMAL, mata membuka selama 300 ms dengan gerakan yang melambat menjelang akhir.
- [x] **D.7.1 · Wink.** Saat NORMAL, Mochi menutup satu mata selama 600 ms. Setelah wink pertama, jeda acak berikutnya 4–10 detik.
- [x] **D.7.2 · Gerakan telinga spontan.** Saat NORMAL, satu telinga dipilih secara acak. Ujungnya bergerak ke luar hingga 5 piksel lalu kembali dalam 360 ms. Gerakan pertama dimulai setelah 3 detik, berikutnya berjarak 4–7 detik.
  - [x] Uji di Wokwi dengan kode dari repo. Cocokkan gerakan dengan pesan `Telinga kiri` atau `Telinga kanan` di Serial Monitor, lalu pastikan elusan tetap mengubah ekspresi.

- [x] **D.7.3 · Reaksi spontan.** Saat NORMAL, Mochi dapat bersin (800 ms), menguap (1.500 ms), atau tersenyum (1.000 ms). Reaksi menunggu wink atau kedipan selesai. Perubahan mood membatalkan reaksi.
  - [x] Uji tampilan di Wokwi. Tunggu sekitar 7 detik, lalu elus Mochi saat reaksi berlangsung. Pastikan ekspresi berubah dan hati muncul.
- [x] **D.7.4 · Prioritas animasi.** Telinga hanya bergerak spontan saat mood NORMAL dan tidak ada transisi, reaksi, wink, atau kedipan.

### C.1 · Wi-Fi di Wokwi

- [x] Mulai koneksi ke jaringan simulasi `Wokwi-GUEST` tanpa menghentikan animasi.
- [x] Tampilkan alamat IP lokal di Serial Monitor saat tersambung.
- [ ] Uji respons tombol saat jaringan belum tersedia.

`updateWiFi()` memeriksa status setiap detik menggunakan `millis()`. Saat terhubung, Serial Monitor menampilkan `MOCHI CONNECTED!`, SSID, IP lokal dan kekuatan sinyal. Wi-Fi virtual menggunakan kanal 6 tanpa kata sandi. Akses ke server internet belum diuji.

### C.2 · Informasi jaringan

Saat Wi-Fi tersambung atau tersambung kembali, `informasiJaringan()` mencetak satu laporan `MOCHI NETWORK INFO`. Di Wokwi, laporan muncul dan animasi Mochi tetap berjalan.

| Data | Kegunaan |
| --- | --- |
| SSID | Nama jaringan Wi-Fi |
| IP lokal dan subnet mask | Alamat Mochi dan batas jaringan lokal |
| Gateway | Jalur keluar ke jaringan lain |
| DNS server | Mencari alamat IP dari nama domain |
| MAC address | Identitas antarmuka Wi-Fi |
| RSSI | Kekuatan sinyal dalam dBm |

### C.3 · Rencana latihan jam Jakarta

`millis()` menghitung waktu sejak ESP32 menyala. Untuk mengetahui jam di Jakarta, Mochi perlu menyetel jam sistem lewat NTP (Network Time Protocol), lalu menampilkan waktu dalam WIB (UTC+7).

- [ ] Mulai sinkronisasi dengan `configTime(7 * 3600, 0, "pool.ntp.org", "time.google.com")` saat Wi-Fi pertama kali tersambung.
- [ ] Selama menunggu waktu yang valid, biarkan `loop()` tetap membaca tombol dan menggambar animasi.
- [ ] Gunakan `millis()` untuk menjadwalkan tampilan jam di Serial Monitor setiap detik. Gunakan `localtime_r()` untuk membaca waktu lokal tanpa menambahkan tujuh jam lagi.
- [ ] Bandingkan jam Mochi dengan jam Jakarta di ponsel, lalu tekan tombol dan pastikan Mochi merespons.

**Latihan pergantian hari** — Jika waktu UTC menunjukkan Senin pukul 18.30, jam Mochi seharusnya menunjukkan Selasa pukul 01.30 WIB.

### Panduan uji D.3 di Wokwi

Amati pusat mata saat Mochi dalam keadaan `NORMAL`. Dengan posisi awal Y = 28, satu siklus napas seharusnya mengikuti pola ini.

| Waktu dalam siklus | 0 dtk | 1 dtk | 2 dtk | 3 dtk | 4 dtk |
| --- | --- | --- | --- | --- | --- |
| Koordinat Y | 28 | 30 | 28 | 26 | 28 |
| Posisi | Tengah | Bawah | Tengah | Atas | Tengah |

- [ ] Amati dua siklus penuh. Jarak antara mata dan mulut harus tetap sama.
- [ ] Tekan tombol saat wajah bergerak. Ekspresi senang harus muncul tanpa menunggu siklus selesai.
- [ ] Tunggu sampai Mochi kembali normal dan pastikan gerakan napas berlanjut.

### Latihan D.5.2 · Dua hati dari dua elusan

Di D.5.1, setiap elusan memperbarui satu variabel `waktuHati`. Itu sebabnya hati pertama kembali ke bawah saat tombol ditekan lagi. Agar dua hati bisa terbang bersamaan, masing-masing perlu menyimpan waktu mulai sendiri.

Contoh sederhana dengan dua hati dan durasi tetap. Di `sketch.ino`, setiap hati juga menyimpan `y` dan `durasi`.

```cpp
struct Hati {
    bool aktif;
    int x;
    unsigned long mulai;
};

Hati hati[2] = {};
```

- `struct Hati` mengelompokkan status, posisi horizontal, dan waktu mulai satu hati.
- Array `hati[2]` menyediakan dua tempat. Indeks C++ dimulai dari nol, jadi hati pertama ada di `hati[0]` dan hati kedua di `hati[1]`.

**Target uji di Wokwi** — Elus Mochi dua kali dengan jeda 500 ms. Saat hati kedua muncul, hati pertama seharusnya sudah bergerak naik selama setengah detik. Jika keduanya bertahan 1,5 detik, hati pertama akan hilang 500 ms lebih dulu.

#### Latihan membaca umur tiap hati

Misalkan ESP32 mendeteksi elusan pertama saat `millis()` bernilai 1000 dan elusan kedua saat nilainya 1500. Hitung umur setiap hati dengan `waktu - hati[i].mulai`.

| Waktu ESP32 | Hati pertama | Hati kedua |
| --- | --- | --- |
| 1000 ms | Baru muncul | Belum muncul |
| 1500 ms | 500 ms | Baru muncul |
| 2000 ms | 1000 ms | 500 ms |
| 2500 ms | Hilang | 1000 ms |
| 3000 ms | Sudah hilang | Hilang |

**Coba prediksi** — Kalau elusan ketiga terdeteksi pada 2600 ms, tempat mana yang bisa dipakai lagi tanpa mengganggu hati yang masih bergerak?

<details>
<summary>Lihat jawaban</summary>

Pakai `hati[0]`. Hati pertama sudah hilang pada 2500 ms. Perbarui waktu mulai di tempat itu saja agar `hati[1]` tetap bergerak sampai 3000 ms.

</details>
