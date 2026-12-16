// Logika perasaan robot, terpisah dari hardware supaya bisa dites di PC (pio test -e native).
#pragma once
#include <stdint.h>

enum Mood { NORMAL, SAYU, TIDUR, MARAH };

constexpr uint32_t SAYU_MS = 5000;    // 5 detik nggak disentuh: matanya sayu
constexpr uint32_t TIDUR_MS = 10000;  // 10 detik: tidur
constexpr uint32_t MARAH_MS = 2000;   // lama marah setelah diguncang
constexpr float GUNCANG_G = 0.8f;     // selisih dari 1 g yang dihitung "diguncang keras"

inline Mood moodAt(uint32_t now, uint32_t lastTouch, uint32_t marahSampai) {
  if ((int32_t)(marahSampai - now) > 0) return MARAH;  // aman walau millis() overflow
  uint32_t diam = now - lastTouch;
  if (diam >= TIDUR_MS) return TIDUR;
  if (diam >= SAYU_MS) return SAYU;
  return NORMAL;
}

// total percepatan (g) dari MPU6050; diam di meja = 1 g
inline bool diguncang(float ax, float ay, float az) {
  float g2 = ax * ax + ay * ay + az * az;
  float lo = 1 - GUNCANG_G, hi = 1 + GUNCANG_G;
  return g2 > hi * hi || g2 < lo * lo;
}

inline int clampi(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }
