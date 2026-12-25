# Mochi 🍡

Mochi adalah teman meja virtual berbasis ESP32. Matanya berkedip tiap 3 detik. Tekan tombol pink untuk melihat ekspresi senang, ikon hati, dan tulisan *Yatta*.

**Tahap B.1** — Dua ekspresi sudah tampil. `enum Ekspresi` mendefinisikan tujuh pilihan mood untuk tahap selanjutnya. Saat ini `loop()` masih memakai `bool senang`.

## Jalankan di Wokwi

Buka https://wokwi.com/projects/new/esp32 di laptop. Buka kedua file berikut pakai editor teks seperti Notepad. Klik di dalam editor Wokwi sebelum menekan Ctrl+A untuk mengganti isi tiap tab.
1. Salin isi diagram.json ke tab diagram.json. Enam kabel akan muncul otomatis.
2. Salin isi sketch.ino ke tab sketch.ino. Ini program C++ yang dijalankan ESP32.
3. Buka Library Manager → tombol + → pilih U8g2. Wokwi membuat libraries.txt otomatis.
4. Klik ▶ hijau. Tunggu wajah muncul. Kalau layar terpotong, seret latar abu-abu ke kiri atau perkecil dengan roda mouse.
5. Tekan tombol pink sebentar. Mata jadi ^ ^ dan muncul hati. Dua detik setelah dilepas, Mochi kembali seperti semula.

## Ikuti sinyal dari tombol ke layar
Pin adalah titik sambungan di papan. GPIO 18 membaca tombol. INPUT_PULLUP membuat nilainya HIGH saat dilepas. Saat ditekan, tombol menghubungkan pin ke GND (acuan 0 volt), jadi nilainya LOW.
ESP32 menjalankan setup() sekali saat menyala. Lalu loop() terus membaca tombol, mengecek waktu dan menggambar ulang wajah.
Layar OLED mendapat daya dari 3V3 ke VCC dan GND ke GND. Dua kabel I2C menghubungkan GPIO 21 ke SDA untuk data dan GPIO 22 ke SCL untuk mengatur waktu pengiriman.
U8g2 membantu menggambar. clearBuffer() menyiapkan kanvas kosong, mata() menggambar satu mata dan pipi, lalu sendBuffer() mengirim seluruh gambar ke layar.

## Eksperimen
Hentikan simulasi sebelum mengedit. Ubah satu angka, lalu klik ▶ lagi.
- Ubah SENANG_MS dari 2000 ke 5000. Hitung durasi hati setelah tombol dilepas. Satu detik sama dengan 1000 milidetik.
- Ubah KEDIP_MS dari 3000 ke 1000. millis() menghitung milidetik sejak mulai. Operator % memberi sisa pembagian, jadi selama 150 milidetik pertama tiap siklus mata tertutup.
- Ubah mata(34,senang,kedip) menjadi mata(44,senang,kedip). Titik (0,0) ada di kiri atas. Angka x makin besar berarti makin ke kanan.

Kalau muncul U8g2lib.h: No such file or directory, periksa Library Manager dan pilih U8g2 persis. Kalau layar kosong, cek lagi diagram.json dan pastikan simulasi berjalan.
