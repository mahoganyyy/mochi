#include <U8g2lib.h>
#include <WiFi.h>
// OLED 128 x 64, SCL di 22 dan SDA di 21
U8G2_SSD1306_128X64_NONAME_F_HW_I2C layar(U8G2_R0, U8X8_PIN_NONE, 22, 21);
const unsigned long SHOCKED_MS = 800;
bool kaget = false;
unsigned long waktuKaget = 0;
const unsigned long RESET_ELUSAN_MS = 5000;
const unsigned long LONELY_MS = 15000;
const unsigned long SLEEPY_MS = 30000;
const int TOMBOL = 18;
const int KEDIP_MS = 3000;
const int SENANG_MS = 2000;
unsigned long terakhir = 0;
bool pernah = false;
enum Ekspresi {
    NORMAL,
    HAPPY,
    BLUSHING,
    ANGRY,
    LONELY,
    SLEEPY,
    SHOCKED
};

Ekspresi mood = NORMAL;
// Random Cute Reactions
enum Reaksi {
    TIDAK_ADA,
    BERSIN,
    MENGUAP,
    SENYUM
};

Reaksi reaksi = TIDAK_ADA;

unsigned long waktuReaksi = 0;
unsigned long mulaiReaksi = 0;
unsigned long durasiReaksi = 0;
unsigned long intervalReaksi = 7000;

// Transisi ekspresi
Ekspresi moodSebelumnya = NORMAL;

bool sedangTransisi = false;
unsigned long waktuTransisi = 0;

const unsigned long DURASI_TRANSISI = 300;

int jumlahElusan = 0;

int tombolSebelumnya = HIGH;
int tombolStabil = HIGH;

unsigned long waktuDebounce = 0;
const unsigned long DEBOUNCE_MS = 50;

// Animasi pupil
int pupilX = 0;
int targetPupilX = 0;
unsigned long waktuLirik = 0;
unsigned long waktuGerak = 0;
const unsigned long INTERVAL_LIRIK = 500;
const unsigned long INTERVAL_GERAK = 40;

// Animasi kedipan
bool sedangKedip = false;
bool kedipGanda = false;
unsigned long waktuMulaiKedip = 0;
unsigned long waktuTerakhirKedip = 0;
unsigned long intervalKedip = 3000;
int kelopak = 0;

// Animasi pernapasan
int napasY = 0;
const float AMPLITUDO_NAPAS = 2.0;
const unsigned long PERIODE_NAPAS = 4000;

struct Hati {
    bool aktif;
    int x;
    int y;
    unsigned long mulai;
    unsigned long durasi;
};

const int MAX_HATI = 5;

Hati hati[MAX_HATI] = {};

// Random Wink
bool sedangWink = false;
bool winkKiri = true;

unsigned long waktuWink = 0;
unsigned long waktuMulaiWink = 0;
unsigned long intervalWink = 5000;

const unsigned long DURASI_WINK = 600;

// Jaringan virtual Wokwi
const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";
bool wifiTerhubung = false;
unsigned long waktuCekWifi = 0;
const unsigned long INTERVAL_WIFI = 1000;

void setup() {
    Serial.begin(115200);
    pinMode(TOMBOL, INPUT_PULLUP);
    Serial.println("Mochi mulai");
    layar.begin();
    Serial.println("OLED siap diuji");

    Serial.println("Menghubungkan Mochi ke WiFi...");
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD, 6);
}

void animasiPupil() {
    unsigned long waktu = millis();

    // Bergerak hanya ketika mood normal
    if (mood != NORMAL) {
        pupilX = 0;
        targetPupilX = 0;
        return;
    }

    // Pilih arah pandangan
    if (waktu - waktuLirik >= INTERVAL_LIRIK) {

        targetPupilX = random(-3, 4);
        waktuLirik = waktu;
    }

    // Gerakkan pupil secara bertahap
    if (waktu - waktuGerak >= INTERVAL_GERAK) {

        if (pupilX < targetPupilX) {
            pupilX++;
        }
        else if (pupilX > targetPupilX) {
            pupilX--;
        }

        waktuGerak = waktu;
    }
}

void animasiKedip() {
      if (reaksi != TIDAK_ADA) {
        sedangKedip = false;
        kelopak = 0;
        waktuTerakhirKedip = millis();
        return;
    }
      if (sedangWink) {
        kelopak = 0;
        sedangKedip = false;
        waktuTerakhirKedip = millis();
        return;
    }

    unsigned long waktu = millis();

    if (mood != NORMAL) {
        kelopak = 0;
        sedangKedip = false;
        kedipGanda = false;
        waktuTerakhirKedip = waktu;
        return;
    }

    // Mulai berkedip
    if (!sedangKedip &&
        waktu - waktuTerakhirKedip >= intervalKedip) {
        sedangKedip = true;
        waktuMulaiKedip = waktu;
    }

    if (sedangKedip) {
        unsigned long durasi = waktu - waktuMulaiKedip;

        if (durasi < 120) {
            // Mata menutup
            kelopak = map(durasi, 0, 120, 0, 12);
        }
        else if (durasi < 200) {
            // Mata tertutup
            kelopak = 12;
        }
        else if (durasi < 320) {
            // Mata membuka
            kelopak = map(durasi, 200, 320, 12, 0);
        }
        else {
            // Kedipan selesai
            kelopak = 0;
            sedangKedip = false;
            waktuTerakhirKedip = waktu;

            if (!kedipGanda && random(100) < 20) {
                kedipGanda = true;
                intervalKedip = 180;
            }
            else {
                kedipGanda = false;
                intervalKedip = random(2000, 6001);
            }
        }
    }
}

void animasiNapas() {
    if (mood != NORMAL) {
        napasY = 0;
        return;
    }
    unsigned long waktu = millis();

    float sudut = 2.0 * PI *
                  (waktu % PERIODE_NAPAS) /
                  PERIODE_NAPAS;
    napasY = round(sin(sudut) * AMPLITUDO_NAPAS);
}

void mata(int x, bool senang, bool kedip) {
    int y = 28 + napasY;

    if (senang) {
        layar.drawLine(x-8, y+4, x, y-5);
        layar.drawLine(x, y-5, x+8, y+4);
    }
    else if (kedip || kelopak >= 12) {
        layar.drawHLine(x-7, y+2, 15);
    }
    else {
        // Bagian putih mata
        layar.drawFilledEllipse(x, y, 10, 12);

        // Pupil
        layar.setDrawColor(0);
        layar.drawDisc(x + pupilX, y, 6);

        // Pantulan cahaya
        layar.setDrawColor(1);
        layar.drawDisc(x + pupilX - 2, y-3, 2);
        layar.drawDisc(x + pupilX + 2, y+3, 1);

        // Kelopak mata
        if (kelopak > 0) {

            layar.setDrawColor(0);

            layar.drawBox(
                x-11,
                y-12,
                23,
                kelopak
            );

            layar.drawBox(
                x-11,
                y+13-kelopak,
                23,
                kelopak
            );

            layar.setDrawColor(1);
        }
    }

    // Pipi merona
    for (int i = -5; i <= 5; i += 5) {
        layar.drawLine(
            x+i, y+17,
            x+i+2, y+13
        );
    }
}

void gambarHati(int x, int y) {

    // Lingkaran kiri
    layar.drawDisc(x-2, y, 2);

    // Lingkaran kanan
    layar.drawDisc(x+2, y, 2);

    // Bagian bawah hati
    layar.drawTriangle(
        x-4, y+1,
        x+4, y+1,
        x, y+5
    );
}

void spawnHati() {

    for (int i = 0; i < MAX_HATI; i++) {

        if (!hati[i].aktif) {

            hati[i].aktif = true;

            // Pilih sisi kiri atau kanan
            if (random(2) == 0) {
                hati[i].x = random(8, 17);
            }
            else {
                hati[i].x = random(111, 120);
            }

            hati[i].y = 48;
            hati[i].mulai = millis();

            // Durasi acak 1-2 detik
            hati[i].durasi = random(1000, 2001);

            Serial.print("Spawn hati ke-");
            Serial.println(i);

            break;
        }
    }
}

void animasiHati() {

    unsigned long waktu = millis();

    for (int i = 0; i < MAX_HATI; i++) {

        if (!hati[i].aktif) {
            continue;
        }

        unsigned long umur =
            waktu - hati[i].mulai;

        // Hapus hati yang sudah kedaluwarsa
        if (umur >= hati[i].durasi) {
            hati[i].aktif = false;
            continue;
        }

        // Gerakan vertikal
        hati[i].y = map(
            umur,
            0,
            hati[i].durasi,
            48,
            3
        );

        // Gerakan horizontal
        int goyang = round(
            sin(umur * 2.0 * PI / 800.0) * 3
        );

        gambarHati(
            hati[i].x + goyang,
            hati[i].y
        );
    }
}

bool bolehGerakTelinga() {
    return mood == NORMAL &&
           !sedangTransisi &&
           reaksi == TIDAK_ADA &&
           !sedangWink &&
           !sedangKedip;
}

void gambarTelinga() {
    int turun = 0;
    int miring = 0;
    unsigned long waktu = millis();

    switch (mood) {
        case NORMAL:
            turun = 2 + napasY;
            break;

        case HAPPY:
            turun = 2 + round(sin(
                (waktu % 400UL) * 2.0 * PI / 400
            ) * 2);
            break;

        case BLUSHING:
            turun = 3;
            miring = 2;
            break;

        case ANGRY:
            turun = 3;
            miring = 6;
            break;

        case LONELY:
            turun = 6;
            miring = 3;
            break;

        case SLEEPY:
            turun = 8;
            miring = 5;
            break;

        case SHOCKED:
            turun = 0;
            miring = -3;
            break;
    }

    // Telinga kiri
    // Ear Twitch
    static unsigned long awal = 0;
    static unsigned long jeda = 3000;
    static bool aktif = false;
    static bool kiri = true;

    unsigned long kini = millis();
    int gerak = 0;

    if (mood != NORMAL || sedangTransisi) {

        awal = kini;
        aktif = false;

    } else {

        unsigned long umur = kini - awal;

        if (!bolehGerakTelinga()) {
            aktif = false;
        }

        if (umur >= jeda && bolehGerakTelinga()) {

            aktif = true;
            kiri = random(2) == 0;

            awal = kini;
            jeda = random(4000, 7001);
            umur = 0;

            Serial.println(
                kiri ? "Telinga kiri" : "Telinga kanan"
            );
        }

        if (aktif && umur < 360) {

            gerak = round(
                5 * sin(PI * umur / 360.0)
            );
        }
    }

    int geserKiri = kiri ? gerak : 0;
    int geserKanan = kiri ? 0 : gerak;

    // Telinga kiri
    layar.drawTriangle(
        28, 12,
        31 - miring - geserKiri, 1 + turun,
        45, 12
    );

    // Telinga kanan
    layar.drawTriangle(
        83, 12,
        97 + miring + geserKanan, 1 + turun,
        100, 12
    );

    // Bagian dalam telinga
    if (turun < 6) {

        layar.setDrawColor(0);

        layar.drawTriangle(
            31, 11,
            33 - miring - geserKiri, 5 + turun,
            40, 11
        );

        layar.drawTriangle(
            88, 11,
            95 + miring + geserKanan, 5 + turun,
            97, 11
        );

        layar.setDrawColor(1);
    }
}

void cekTransisi() {

    if (mood != moodSebelumnya) {

        Serial.print("Mood berubah dari ");
        Serial.print(moodSebelumnya);
        Serial.print(" ke ");
        Serial.println(mood);

        // Mulai transisi ketika kembali normal
        sedangTransisi = (mood == NORMAL);

        waktuTransisi = millis();

        moodSebelumnya = mood;
    }
}

void animasiTransisi() {
    if (!sedangTransisi) {
        return;
    }

    unsigned long durasi =
        millis() - waktuTransisi;

    if (durasi >= DURASI_TRANSISI) {

        sedangTransisi = false;
        kelopak = 0;
        return;
    }

    // Progress animasi 0.0 sampai 1.0
    float progress =
        (float)durasi / DURASI_TRANSISI;

    // Ease Out Quadratic
    float easing =
        1.0 - (1.0 - progress)
            * (1.0 - progress);

    // Mengatur keterbukaan mata
    kelopak = round(12 * (1.0 - easing));
}

void animasiWink() {
      if (reaksi != TIDAK_ADA) {
        sedangWink = false;
        waktuWink = millis();
        return;
    }

    unsigned long waktu = millis();

    // Hanya wink ketika normal
    if (mood != NORMAL || sedangTransisi) {

        sedangWink = false;
        waktuWink = waktu;
        return;
    }

    // Mulai wink
    if (!sedangWink &&
        !sedangKedip &&
        waktu - waktuWink >= intervalWink) {

        sedangWink = true;
        waktuMulaiWink = waktu;

        // Pilih mata secara acak
        winkKiri = random(2) == 0;

        Serial.println("Mochi wink!");
    }

    // Akhiri wink
    if (sedangWink &&
        waktu - waktuMulaiWink >= DURASI_WINK) {

        sedangWink = false;
        waktuWink = waktu;

        intervalWink = random(4000, 10001);
    }
}

void updateReaksi() {

    unsigned long waktu = millis();

    // Batalkan reaksi ketika mood berubah
    if (mood != NORMAL || sedangTransisi) {
        reaksi = TIDAK_ADA;
        waktuReaksi = waktu;
        return;
    }

    // Periksa reaksi yang sedang berlangsung
    if (reaksi != TIDAK_ADA) {

        if (waktu - mulaiReaksi >= durasiReaksi) {

            reaksi = TIDAK_ADA;
            waktuReaksi = waktu;
            intervalReaksi = random(5000, 10001);
        }

        return;
    }

    // Tunggu sampai waktunya bereaksi
    if (waktu - waktuReaksi < intervalReaksi) {
        return;
    }

    // Hindari bentrok dengan animasi mata
    if (sedangWink || sedangKedip) {
        return;
    }

    int pilihan = random(3);

    switch (pilihan) {

        case 0:
            reaksi = BERSIN;
            durasiReaksi = 800;
            Serial.println("Mochi bersin!");
            break;

        case 1:
            reaksi = MENGUAP;
            durasiReaksi = 1500;
            Serial.println("Mochi menguap!");
            break;

        case 2:
            reaksi = SENYUM;
            durasiReaksi = 1000;
            Serial.println("Mochi senyum!");
            break;
    }

    mulaiReaksi = waktu;
}

void gambarReaksi() {

    switch (reaksi) {

        case BERSIN:

            // Mata kiri >
            layar.drawLine(25, 21, 41, 29);
            layar.drawLine(41, 29, 25, 37);

            // Mata kanan <
            layar.drawLine(103, 21, 87, 29);
            layar.drawLine(87, 29, 103, 37);

            // Mulut
            layar.drawDisc(64, 39, 4);

            // Efek bersin
            layar.drawLine(72, 37, 78, 34);
            layar.drawLine(73, 40, 81, 40);
            layar.drawLine(72, 43, 78, 46);

            layar.drawStr(46, 60, "Achoo!");
            break;

        case MENGUAP:

            // Mata tertutup
            layar.drawHLine(25, 29, 19);
            layar.drawHLine(85, 29, 19);

            // Mulut menguap
            layar.drawFilledEllipse(
                64, 38, 6, 9
            );

            // Air mata kecil
            layar.drawDisc(23, 34, 2);

            layar.drawStr(43, 60, "Yaaawn~");
            break;

        case SENYUM:

            // Mata bahagia
            mata(34, true, false);
            mata(94, true, false);

            // Mulut tersenyum
            layar.drawCircle(
                64, 34, 9,
                U8G2_DRAW_LOWER_LEFT |
                U8G2_DRAW_LOWER_RIGHT
            );

            layar.drawHLine(55, 34, 19);

            layar.drawStr(49, 60, "Hehe~");
            break;

        default:
            break;
    }
}

void gambarEkspresi() {

    layar.clearBuffer();
    gambarTelinga();
    layar.setFont(u8g2_font_6x10_tf);

    // Prioritaskan reaksi spontan
    if (reaksi != TIDAK_ADA) {
        gambarReaksi();
        animasiHati();
        layar.sendBuffer();
        return;
    }

    switch (mood) {

        case NORMAL:
          // Mata kiri
          mata(34, false, sedangWink && winkKiri);

          // Mata kanan
          mata(94, false, sedangWink && !winkKiri);

          layar.drawStr(49, 60, "Mochi");

          break;

        case HAPPY:
            mata(34, true, false);
            mata(94, true, false);

            // Gambar hati
            layar.drawDisc(61, 8, 4);
            layar.drawDisc(67, 8, 4);
            layar.drawTriangle(57, 9, 71, 9, 64, 16);

            layar.drawStr(43, 60, "Kawaii!");
            break;

        case BLUSHING:
            // Mata tertutup
            mata(34, false, true);
            mata(94, false, true);

            // Pipi super merona
            for (int i = 0; i < 5; i++) {
                layar.drawLine(
                    20 + i * 5, 45,
                    23 + i * 5, 39
                );

                layar.drawLine(
                    85 + i * 5, 45,
                    88 + i * 5, 39
                );
            }
            // Keringat anime
            layar.drawDisc(108, 16, 3);

            layar.drawStr(46, 60, "E-eh?!");
            break;

        case ANGRY:
            // Mata kiri
            layar.drawDisc(34, 30, 5);

            // Mata kanan
            layar.drawDisc(94, 30, 5);

            // Alis kiri
            layar.drawLine(22, 15, 45, 23);
            layar.drawLine(22, 16, 45, 24);

            // Alis kanan
            layar.drawLine(83, 23, 106, 15);
            layar.drawLine(83, 24, 106, 16);

            // Simbol marah anime
            layar.drawLine(110, 5, 110, 15);
            layar.drawLine(105, 10, 115, 10);

            layar.drawStr(46, 60, "Baka!!");
            break;

        case LONELY:
            // Mata kiri dan kanan
            layar.drawFilledEllipse(34, 30, 6, 8);
            layar.drawFilledEllipse(94, 30, 6, 8);

            // Pantulan cahaya mata
            layar.setDrawColor(0);
            layar.drawDisc(32, 27, 2);
            layar.drawDisc(92, 27, 2);
            layar.setDrawColor(1);

            // Alis sedih
            layar.drawLine(23, 20, 43, 13);
            layar.drawLine(85, 13, 105, 20);

            // Air mata
            layar.drawDisc(28, 42, 2);
            layar.drawDisc(100, 42, 2);

            // Tulisan
            layar.drawStr(34, 60, "Miss you..");
            break;

        case SLEEPY:
            mata(34, false, true);
            mata(94, false, true);

            layar.drawStr(100, 12, "Zzz");
            layar.drawStr(46, 60, "Zzz...");
            break;

        case SHOCKED:
              // Mata membesar
              layar.drawCircle(34, 28, 12);
              layar.drawCircle(94, 28, 12);

              // Pupil kecil
              layar.drawDisc(34, 28, 3);
              layar.drawDisc(94, 28, 3);

              // Mulut terbuka
              layar.drawCircle(64, 43, 5);

              // Tanda seru
              layar.drawStr(108, 12, "!!");

              layar.drawStr(49, 60, "NANI?");
              break;

        default:
            mata(34, false, false);
            mata(94, false, false);
            layar.drawStr(49, 60, "Mochi");
            break;
    }

    // Mulut Mochi
    if (mood != SHOCKED) {

        layar.drawCircle(
          60, 37 + napasY, 4,
          U8G2_DRAW_LOWER_LEFT |
          U8G2_DRAW_LOWER_RIGHT
        );

        layar.drawCircle(
          68, 37 + napasY, 4,
          U8G2_DRAW_LOWER_LEFT |
          U8G2_DRAW_LOWER_RIGHT
        );
    }
    animasiHati();
    layar.sendBuffer();
}

void informasiJaringan() {
    Serial.println("==============================");
    Serial.println("    MOCHI NETWORK INFO");
    Serial.println("==============================");
    Serial.print("SSID        : ");
    Serial.println(WiFi.SSID());

    Serial.print("IP Address  : ");
    Serial.println(WiFi.localIP());

    Serial.print("Gateway     : ");
    Serial.println(WiFi.gatewayIP());

    Serial.print("Subnet Mask : ");
    Serial.println(WiFi.subnetMask());

    Serial.print("DNS Server  : ");
    Serial.println(WiFi.dnsIP());

    Serial.print("MAC Address : ");
    Serial.println(WiFi.macAddress());

    Serial.print("Signal      : ");
    Serial.print(WiFi.RSSI());
    Serial.println(" dBm");
    Serial.println("==============================");
}

void updateWiFi() {
    unsigned long waktu = millis();
    if (waktu - waktuCekWifi < INTERVAL_WIFI) {
        return;
    }
    waktuCekWifi = waktu;

    if (WiFi.status() == WL_CONNECTED) {
        if (!wifiTerhubung) {
            wifiTerhubung = true;
            Serial.println("MOCHI CONNECTED!");
            informasiJaringan();
        }
    } else {
        if (wifiTerhubung) {
            Serial.println("WiFi terputus!");
        }
        wifiTerhubung = false;
        Serial.println("Menunggu koneksi WiFi...");
    }
}

void loop() {
    updateWiFi();
    unsigned long waktu = millis();
    // Reset elusan setelah 5 detik
    if (waktu - terakhir >= RESET_ELUSAN_MS) {
        jumlahElusan = 0;
    }

    int tombolSekarang = digitalRead(TOMBOL);

    // Deteksi perubahan sinyal
    if (tombolSekarang != tombolSebelumnya) {
        waktuDebounce = waktu;
    }

    // Cek apakah sinyal sudah stabil
    if (waktu - waktuDebounce >= DEBOUNCE_MS) {

        if (tombolSekarang != tombolStabil) {

            tombolStabil = tombolSekarang;

            // Tombol baru ditekan
            if (tombolStabil == LOW) {
                if (mood == SLEEPY) {
                    kaget = true;
                    waktuKaget = waktu;
                }
                jumlahElusan++;
                spawnHati();
                terakhir = waktu;
                pernah = true;

                Serial.print("Jumlah elusan: ");
                Serial.println(jumlahElusan);
            }
        }
    }

    tombolSebelumnya = tombolSekarang;

    // Tentukan mood Mochi
    if (kaget && waktu - waktuKaget >= SHOCKED_MS) {
        kaget = false;
        terakhir = waktu;
    }
    if (kaget) {
        mood = SHOCKED;
    }
    else if (waktu - terakhir >= SLEEPY_MS) {
        mood = SLEEPY;
    }
    else if (waktu - terakhir >= LONELY_MS) {
        mood = LONELY;
    }
    else if (jumlahElusan >= 6) {
        mood = ANGRY;
    }
    else if (jumlahElusan >= 3) {
        mood = BLUSHING;
    }
    else if (jumlahElusan >= 1 &&
            waktu - terakhir < SENANG_MS) {
        mood = HAPPY;
    }
    else {
        mood = NORMAL;
    }

    cekTransisi();

    updateReaksi();

    animasiPupil();
    animasiWink();
    animasiKedip();
    animasiNapas();
    animasiTransisi();

    gambarEkspresi();

    delay(20);
}
