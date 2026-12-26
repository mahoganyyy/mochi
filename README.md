# Mochi 🍡

Mochi adalah teman meja virtual berbasis ESP32 dengan layar OLED 128 × 64. Tekan tombol pink untuk mengelus Mochi dan lihat perubahan ekspresinya.

## Lima ekspresi

| Kondisi | Ekspresi | Teks OLED |
| --- | --- | --- |
| Saat menyala atau setelah reaksi selesai | Normal | Mochi |
| 1–2 elusan | Senang selama 2 detik | Kawaii! |
| 3–5 elusan | Malu | E-eh?! |
| 6 elusan atau lebih | Marah | Baka!! |
| 30 detik tanpa elusan | Tidur | Zzz... |

Hitungan kembali ke nol setelah 5 detik tanpa elusan. Waktu dihitung sejak tombol terdeteksi ditekan. Menahan tombol hanya dihitung sekali.

## Jalankan di Wokwi

1. Buka [proyek ESP32 baru](https://wokwi.com/projects/new/esp32).
2. Salin isi [diagram.json](diagram.json) dan [sketch.ino](sketch.ino) ke tab dengan nama yang sama.
3. Buka **Library Manager** dan tambahkan **U8g2** sesuai [libraries.txt](libraries.txt).
4. Klik ▶ lalu tekan dan lepas tombol pink enam kali dengan jeda sekitar setengah detik. Serial Monitor menampilkan hitungan 1 sampai 6 dan OLED menampilkan **Baka!!**.
5. Tunggu 5 detik dan tekan lagi. Hitungan mulai dari 1.

## Rangkaian

| ESP32 | Komponen | Fungsi |
| --- | --- | --- |
| 3V3 dan GND | VCC dan GND OLED SSD1306 | Daya |
| GPIO 21 | SDA OLED | Data I2C |
| GPIO 22 | SCL OLED | Clock I2C |
| GPIO 18 dan GND | Tombol | Input aktif saat LOW |

GPIO 18 memakai `INPUT_PULLUP`. Program menerima perubahan sinyal setelah stabil selama 50 ms. Setiap transisi stabil dari HIGH ke LOW menambah satu elusan. Serial Monitor menggunakan 115200 baud.

## Tahap B.4

`loop()` memilih mood berdasarkan hitungan dan waktu sejak elusan terakhir. `gambarEkspresi()` menggambar wajah dengan U8g2. `LONELY` dan `SHOCKED` sudah ada di enum dan belum memiliki animasi.

## Rencana belajar B.5 · Kesepian dan kaget

Tujuan latihan ini adalah membuat Mochi bereaksi berbeda terhadap elusan yang sama, tergantung apakah ia sedang terjaga atau tidur.

- [ ] Gambar mata sayu untuk `LONELY` dan mata membulat untuk `SHOCKED` di `gambarEkspresi()`.
- [ ] Tampilkan `LONELY` setelah 15 detik tanpa elusan dan `SLEEPY` setelah 30 detik. Periksa batas 30 detik lebih dulu.
- [ ] Saat tombol ditekan, cek apakah Mochi sedang tidur sebelum memperbarui waktu elusan. Jika iya, tampilkan `SHOCKED` selama 800 ms dengan `millis()`, lalu beralih ke `HAPPY`. Biarkan tombol tetap responsif.

### Uji di Wokwi

| Percobaan | Hasil yang diharapkan |
| --- | --- |
| Biarkan Mochi selama 15 detik, lalu elus sekali | Kesepian lalu langsung senang |
| Tunggu 30 detik sejak elusan terakhir, lalu elus sekali | Tidur, kaget sebentar, lalu senang |
| Tahan tombol saat membangunkan Mochi | Serial Monitor mencatat satu elusan |
| Tekan dan lepas enam kali dengan jeda sekitar setengah detik | Mochi tetap marah pada elusan keenam |
