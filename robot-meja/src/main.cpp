// Robot meja NerDikmen (Bikin Sendiri #2)
// ESP32-C3 + OLED SSD1306 128x64 (I2C) + sensor sentuh TTP223 + sensor gerak MPU6050 (I2C)
// Diemin 5 detik: ngantuk. 10 detik: tidur. Disentuh: melek. Diguncang: marah. Dimiringin: ngelirik.
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "mood.h"

constexpr int PIN_SDA = 8;     // I2C bersama untuk OLED dan MPU6050
constexpr int PIN_SCL = 9;
constexpr int PIN_TOUCH = 3;   // OUT dari TTP223: HIGH saat disentuh
constexpr uint8_t OLED_ADDR = 0x3C;
constexpr uint8_t MPU_ADDR = 0x68;

Adafruit_SSD1306 oled(128, 64, &Wire, -1);
bool adaMpu = false;
uint32_t lastTouch = 0, marahSampai = 0, kedipSampai = 0, kedipBerikut = 3000;

void mpuMulai() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);  // PWR_MGMT_1: bangunkan dari sleep
  Wire.write(0);
  adaMpu = Wire.endTransmission() == 0;
}

// baca akselerometer, satuan g (rentang default +-2 g = 16384 per g)
bool mpuBaca(float &ax, float &ay, float &az) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);  // ACCEL_XOUT_H
  if (Wire.endTransmission(false) != 0 || Wire.requestFrom(MPU_ADDR, (uint8_t)6) != 6) return false;
  int16_t v[3];
  for (auto &x : v) { x = Wire.read() << 8; x |= Wire.read(); }
  ax = v[0] / 16384.0f; ay = v[1] / 16384.0f; az = v[2] / 16384.0f;
  return true;
}

// dua mata = dua kotak tumpul; bentuknya yang bikin "perasaan"
void gambarMata(Mood m, int lirikX, int lirikY, bool kedip) {
  oled.clearDisplay();
  int tinggi = kedip ? 4 : m == SAYU ? 14 : m == TIDUR ? 3 : 28;
  const int lebar = 28;
  for (int s = 0; s < 2; s++) {
    int cx = (s == 0 ? 40 : 88) + lirikX, cy = 32 + lirikY;
    int x = cx - lebar / 2, y = cy - tinggi / 2;
    oled.fillRoundRect(x, y, lebar, tinggi, tinggi / 2 < 8 ? tinggi / 2 : 8, SSD1306_WHITE);
    if (m == MARAH) {  // kelopak miring ke tengah: segitiga hitam di atas mata
      int x0 = x - 1, x1 = x + lebar + 1, y0 = y - 1;
      if (s == 0) oled.fillTriangle(x0, y0, x1, y0, x1, y0 + 12, SSD1306_BLACK);
      else oled.fillTriangle(x0, y0, x1, y0, x0, y0 + 12, SSD1306_BLACK);
    }
  }
  if (m == TIDUR) { oled.setTextSize(1); oled.setTextColor(SSD1306_WHITE); oled.setCursor(112, 6); oled.print("z"); }
  oled.display();
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_TOUCH, INPUT_PULLDOWN);
  Wire.begin(PIN_SDA, PIN_SCL);
  if (!oled.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("OLED tidak ketemu: cek kabel SDA/SCL dan alamat 0x3C");
    for (;;) delay(1000);
  }
  mpuMulai();
  Serial.println(adaMpu ? "MPU6050 siap" : "MPU6050 tidak ketemu: robot jalan tanpa sensor gerak");
  randomSeed(esp_random());
}

void loop() {
  uint32_t now = millis();
  if (digitalRead(PIN_TOUCH) == HIGH) lastTouch = now;  // stopwatch balik ke nol

  int lirikX = 0, lirikY = 0;
  float ax, ay, az;
  if (adaMpu && mpuBaca(ax, ay, az)) {
    if (diguncang(ax, ay, az)) { marahSampai = now + MARAH_MS; lastTouch = now; }
    lirikX = clampi((int)(ay * 20), -12, 12);  // dimiringin: mata ikut ke arah miringnya
    lirikY = clampi((int)(ax * 14), -8, 8);
  }

  Mood m = moodAt(now, lastTouch, marahSampai);
  if (m == NORMAL && now >= kedipBerikut) { kedipSampai = now + 120; kedipBerikut = now + random(2000, 5000); }
  gambarMata(m, m == TIDUR ? 0 : lirikX, m == TIDUR ? 6 : lirikY, now < kedipSampai);
  delay(33);  // ~30 fps
}
