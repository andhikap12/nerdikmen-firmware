# Firmware NerDikmen

Kode untuk build di video **Bikin Sendiri**. Semua gratis dan open source. Bisa dicoba tanpa hardware lewat simulator [Wokwi](https://wokwi.com).

| Folder | Video | Isi |
|---|---|---|
| `jam-dot-matrix/` | Bikin Sendiri #1, jam dot matrix 256 LED | ESP32, 4 modul MAX7219 8x8, RTC DS3231, sensor cahaya |
| `robot-meja/` | Bikin Sendiri #2, robot meja yang bisa ngantuk | ESP32-C3, OLED SSD1306, sensor sentuh TTP223, MPU6050 |

## Cara pakai (PlatformIO)

1. Pasang [VS Code](https://code.visualstudio.com) dan ekstensi **PlatformIO IDE**. Bisa juga lewat terminal: `pip install platformio`.
2. Buka salah satu folder (misalnya `robot-meja/`).
3. Colok board lewat USB, lalu jalankan:
   ```
   pio run -t upload        # compile + upload
   pio device monitor       # lihat pesan Serial (115200)
   ```
   Library diunduh otomatis oleh PlatformIO, sesuai daftar `lib_deps` di `platformio.ini`.
4. Tes logika di PC, tanpa board: `pio test -e native`.

Pakai Arduino IDE? Salin isi `src/main.cpp` dan file di `include/` ke satu sketch. Pasang library yang tertulis di `lib_deps` lewat Library Manager.

## Rangkaian

### Jam dot matrix (ESP32 DevKit)

| Komponen | Pin komponen | Pin ESP32 |
|---|---|---|
| MAX7219 (4 modul FC-16 berantai) | VCC / GND / DIN / CS / CLK | 5V / GND / GPIO23 / GPIO5 / GPIO18 |
| RTC DS3231 | VCC / GND / SDA / SCL | 3V3 / GND / GPIO21 / GPIO22 |
| Sensor cahaya (modul LDR) | VCC / GND / AO | 3V3 / GND / GPIO34 |

Ganti `WIFI_SSID` dan `WIFI_PASS` di `src/main.cpp` dengan WiFi rumahmu. Zona waktu default WIB (`ZONA`).

### Robot meja (ESP32-C3 DevKitM / SuperMini)

| Komponen | Pin komponen | Pin ESP32-C3 |
|---|---|---|
| OLED SSD1306 128x64 I2C | VCC / GND / SDA / SCL | 3V3 / GND / GPIO8 / GPIO9 |
| MPU6050 | VCC / GND / SDA / SCL | 3V3 / GND / GPIO8 / GPIO9 (I2C sama dengan OLED) |
| TTP223 | VCC / GND / OUT | 3V3 / GND / GPIO3 |

Robotnya bereaksi begini:
- Tidak disentuh 5 detik: matanya sayu. 10 detik: tidur.
- Disentuh: melek lagi.
- Diguncang keras: marah selama 2 detik.
- Dimiringkan: matanya melirik.

Angka-angka itu bisa diubah di `include/mood.h`.

## Alternatif yang kami pakai (dan kenapa)

| Di video / hardware asli | Yang dipakai di sini | Alasan |
|---|---|---|
| RTC **DS3231** | Simulator Wokwi pakai **DS1307** | Wokwi belum punya DS3231. Register jamnya sama (I2C alamat 0x68), jadi kode `RTC_DS3231` tetap membaca jam dengan benar di simulator. Yang tidak bisa diuji di Wokwi hanya fitur khusus DS3231 (suhu, `lostPower()`). Di hardware asli tetap pakai DS3231: jauh lebih akurat (meleset sekitar 1 menit per tahun). |
| Sensor sentuh **TTP223** | Simulator Wokwi pakai **tombol** | Wokwi tidak punya TTP223. Keluaran TTP223 sama seperti tombol (HIGH saat disentuh), jadi kodenya tidak berubah. |
| "Sentuh langsung di pin ESP32" | Modul **TTP223** | ESP32-C3 **tidak punya pin sentuh kapasitif** (ESP32 biasa punya, C3 tidak). Karena itu sensor sentuhnya modul terpisah. |
| Library MPU6050 | Baca register langsung lewat `Wire` | Cukup 10 baris, satu library lebih sedikit yang harus dipasang. |
| Jam dari internet saja | NTP + RTC | Kalau WiFi atau listrik mati, jam tetap jalan dari RTC berbaterai koin. Tanpa RTC, kode memakai jam internal ESP32 (hilang saat listrik mati). |
| Jam dot matrix di simulator | WiFi virtual `Wokwi-GUEST` | Di simulator, NTP lewat WiFi virtual Wokwi (channel 6, kode otomatis memakainya). Di rumah, ganti SSID/password. Kode menunggu WiFi sampai 20 detik, lalu jalan dari RTC. |
| Modul matrix **FC-16** | Simulator Wokwi pakai jenis **PAROLA_HW** | Matrix virtual Wokwi disusun beda dengan modul FC-16 yang umum dijual, jadi teks tampil terbalik. Untuk simulator, tambahkan `#define JENIS_MODUL MD_MAX72XX::PAROLA_HW` di baris paling atas sketch. Di hardware asli biarkan default (`FC16_HW`). Kalau modul kamu juga menampilkan teks terbalik, coba `GENERIC_HW` atau `ICSTATION_HW`. |

## Coba di Wokwi

Setiap folder punya `diagram.json` (rangkaian) dan `wokwi.toml` (lokasi firmware hasil compile).
- **Lewat web (gratis):** buat proyek ESP32 / ESP32-C3 baru di wokwi.com. Tempel `diagram.json`. Untuk sketch, tempel isi file di folder `include/` (`jam.h` atau `mood.h`) lalu isi `src/main.cpp` di bawahnya, dan hapus baris `#include "jam.h"` / `#include "mood.h"`. Tambahkan library lewat tab Library Manager.
- **Lewat VS Code:** pasang ekstensi Wokwi, jalankan `pio run -e wokwi` (untuk jam) atau `pio run` (robot), lalu buka `diagram.json` dan tekan Start. Butuh login akun Wokwi.

Sudah dicoba di Wokwi (11 Desember 2026):
- **Jam dot matrix:** ambil jam dari internet lewat WiFi virtual, tampil di matrix, dan jalan dari RTC kalau WiFi gagal.
- **Robot meja:** OLED dan MPU6050 terdeteksi. Diam 10 detik membuat mata tidur. Disentuh, mata melek. Lima detik kemudian mata sayu. Diguncang juga sudah dicoba: akselerasi MPU6050 sumbu X dibuat 2 g (klik modul MPU6050 saat simulasi jalan, geser slider), mood berubah ke MARAH (`mood 3` di Serial) dan OLED menampilkan mata marah.

Catatan: alat di video adalah model ilustrasi 3D. Kode ini ditulis untuk rangkaian yang sama, di-compile, dites logikanya, dan dicoba di simulator. Kalau ada yang tidak jalan di board kamu, tulis di komentar video atau buka Issue.
