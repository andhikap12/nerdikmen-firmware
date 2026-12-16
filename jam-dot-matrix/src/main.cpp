// Jam dot matrix NerDikmen (Bikin Sendiri #1)
// ESP32 + 4 modul MAX7219 8x8 berantai (FC-16) + RTC DS3231 + sensor cahaya (LDR)
// Jam diambil dari internet (NTP) lewat WiFi, disimpan ke DS3231 supaya tetap jalan saat listrik/WiFi mati.
#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>
#include <WiFi.h>
#include <time.h>
#include <MD_Parola.h>
#include <MD_MAX72xx.h>
#include <RTClib.h>
#include "jam.h"

// --- ganti sesuai WiFi kamu ("Wokwi-GUEST" tanpa password = WiFi virtual di simulator Wokwi) ---
const char *WIFI_SSID = "Wokwi-GUEST";
const char *WIFI_PASS = "";
constexpr long ZONA = 7 * 3600;  // WIB (UTC+7). WITA: 8 * 3600, WIT: 9 * 3600

// MAX7219: DIN -> GPIO23, CLK -> GPIO18 (SPI hardware), CS -> GPIO5
constexpr int PIN_CS = 5;
constexpr int JUMLAH_MODUL = 4;
constexpr int PIN_LDR = 34;  // AO sensor cahaya (pin input analog)
// DS3231: SDA -> GPIO21, SCL -> GPIO22 (I2C bawaan ESP32)
constexpr uint32_t SINKRON_MS = 6UL * 3600 * 1000;  // cocokkan ke internet tiap 6 jam

// Modul 4-in-1 merah yang umum dijual = FC16_HW. Simulator Wokwi = PAROLA_HW (kalau salah, teks terbalik)
#ifndef JENIS_MODUL
#define JENIS_MODUL MD_MAX72XX::FC16_HW
#endif
MD_Parola layar(JENIS_MODUL, PIN_CS, JUMLAH_MODUL);
RTC_DS3231 rtc;
bool adaRtc = false;
uint32_t sinkronTerakhir = 0;
int detikTerakhir = -1;

// ambil jam dari internet, tulis ke RTC. Gagal (WiFi mati) = pakai jam RTC saja.
bool sinkronInternet() {
  if (WiFi.status() != WL_CONNECTED) {
    // Wokwi-GUEST ada di channel 6; WiFi rumah: 0 = cari di semua channel
    WiFi.begin(WIFI_SSID, WIFI_PASS, strcmp(WIFI_SSID, "Wokwi-GUEST") == 0 ? 6 : 0);
    for (int i = 0; i < 80 && WiFi.status() != WL_CONNECTED; i++) delay(250);
    if (WiFi.status() != WL_CONNECTED) { Serial.println("WiFi gagal: jam jalan dari RTC"); return false; }
  }
  configTime(ZONA, 0, "pool.ntp.org", "time.google.com");
  struct tm t;
  if (!getLocalTime(&t, 10000)) { Serial.println("NTP gagal: jam jalan dari RTC"); return false; }
  if (adaRtc) rtc.adjust(DateTime(t.tm_year + 1900, t.tm_mon + 1, t.tm_mday, t.tm_hour, t.tm_min, t.tm_sec));
  Serial.printf("Jam dari internet: %02d:%02d:%02d\n", t.tm_hour, t.tm_min, t.tm_sec);
  return true;
}

void setup() {
  Serial.begin(115200);
  layar.begin();
  layar.setIntensity(4);
  layar.setTextAlignment(PA_CENTER);
  layar.print("....");

  Wire.begin(21, 22);
  adaRtc = rtc.begin();
  if (!adaRtc) Serial.println("DS3231 tidak ketemu: cek kabel SDA/SCL");

  WiFi.mode(WIFI_STA);
  sinkronInternet();
  sinkronTerakhir = millis();
}

void loop() {
  if (millis() - sinkronTerakhir > SINKRON_MS) { sinkronInternet(); sinkronTerakhir = millis(); }

  int jam, menit, detik;
  if (adaRtc) {
    DateTime n = rtc.now();
    jam = n.hour(); menit = n.minute(); detik = n.second();
  } else {  // tanpa RTC: pakai jam internal ESP32 (hilang saat listrik mati)
    struct tm t;
    if (!getLocalTime(&t, 0)) { delay(200); return; }
    jam = t.tm_hour; menit = t.tm_min; detik = t.tm_sec;
  }

  if (detik != detikTerakhir) {
    detikTerakhir = detik;
    char buf[6];
    formatJam(buf, jam, menit, detik);
    layar.setIntensity(kecerahan(analogRead(PIN_LDR)));  // malam redup, siang terang
    layar.print(buf);
  }
  delay(50);
}
