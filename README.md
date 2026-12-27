# Mochi 🍡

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
4. Klik ▶. Tunggu layar tes selama 2 detik, lalu tekan dan lepas tombol pink enam kali dengan jeda sekitar setengah detik. Serial Monitor menampilkan hitungan 1 sampai 6 dan OLED menampilkan **Baka!!**.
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

Saat mulai, periksa respons alamat 0x3C di Serial Monitor. Pastikan tulisan `TES OLED OK` juga terlihat di layar.

## Selanjutnya · Chapter D

Latihan pertama adalah menggerakkan kedua pupil saat Mochi dalam keadaan normal sambil mempertahankan kedipan dan respons tombol.
