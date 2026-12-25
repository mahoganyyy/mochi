#include <U8g2lib.h>
// OLED 128 x 64, SCL di 22 dan SDA di 21
U8G2_SSD1306_128X64_NONAME_F_HW_I2C layar(U8G2_R0, U8X8_PIN_NONE, 22, 21);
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

void setup() {
  pinMode(TOMBOL, INPUT_PULLUP);
  layar.begin();
}

void mata(int x, bool senang, bool kedip) {
  if (senang) {
    layar.drawLine(x-8,32,x,23);
    layar.drawLine(x,23,x+8,32);
  } else if (kedip) {
    layar.drawHLine(x-7,30,15);
  } else {
    layar.drawFilledEllipse(x,28,8,11);
    layar.setDrawColor(0);
    layar.drawDisc(x-3,24,3);
    layar.drawDisc(x+3,32,1);
    layar.setDrawColor(1);
  }
  // Pipi merona
  for(int i=-5;i<=5;i+=5) layar.drawLine(x+i,43,x+i+2,39);
}

void loop() {
  unsigned long waktu = millis();
  if (digitalRead(TOMBOL) == LOW) {
    terakhir = waktu;
    pernah = true;
  }
  bool senang = pernah && waktu - terakhir < SENANG_MS;
  bool kedip = waktu % KEDIP_MS < 150;
  layar.clearBuffer();
  mata(34,senang,kedip);
  mata(94,senang,kedip);
  layar.drawCircle(60,37,4,U8G2_DRAW_LOWER_LEFT | U8G2_DRAW_LOWER_RIGHT);
  layar.drawCircle(68,37,4,U8G2_DRAW_LOWER_LEFT | U8G2_DRAW_LOWER_RIGHT);
  if (senang) {
    layar.drawDisc(61,8,4);
    layar.drawDisc(67,8,4);
    layar.drawTriangle(57,9,71,9,64,16);
  }
  layar.setFont(u8g2_font_6x10_tf);
  layar.drawStr(49,60,senang ? "Yatta" : "Mochi");
  layar.sendBuffer();
  delay(20);
}
