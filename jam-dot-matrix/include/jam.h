// Logika jam, terpisah dari hardware supaya bisa dites di PC (pio test -e native).
#pragma once
#include <stdio.h>

// LDR modul (AO): makin gelap, tegangan makin tinggi. ADC ESP32 12 bit: 0..4095.
// Hasil: kecerahan MAX7219 0 (redup) .. 15 (terang).
inline int kecerahan(int adc) {
  if (adc < 0) adc = 0;
  if (adc > 4095) adc = 4095;
  return 15 - adc * 16 / 4096;
}

// "12:34", titik dua kedip tiap detik
inline void formatJam(char *buf, int jam, int menit, int detik) {
  snprintf(buf, 6, "%02d%c%02d", jam, detik % 2 ? ' ' : ':', menit);
}
