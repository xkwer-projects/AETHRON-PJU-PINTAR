# Penjelasan config.h

Semua pengaturan ada di `firmware/PJU_Pintar_ESP32/config.h`. Berkas tersebut sengaja tidak berisi komentar; penjelasan tiap nilai ada di sini.

## Jaringan

| Nama | Bawaan | Fungsi |
|---|---|---|
| `WIFI_SSID`, `WIFI_PASS` | NAMA_WIFI, PASSWORD_WIFI | Wi-Fi yang akan disambungi bila `FORCE_AP_MODE` = false |
| `AP_SSID`, `AP_PASS` | PJU-Pintar, 12345678 | Nama dan password hotspot buatan ESP32 |
| `FORCE_AP_MODE` | true | true: langsung membuat hotspot (cocok tanpa Wi-Fi). false: coba sambung ke Wi-Fi dulu, gagal baru hotspot |

## Pin

| Nama | Bawaan | Fungsi |
|---|---|---|
| `LDR_PIN` | 34 | Keluaran analog LDR |
| `PIR_PINS` | 27, 26, 25 | Sensor PIR tiang 1, 2, 3 |
| `LED_PINS` | 18, 19, 23 | Basis transistor lampu 1, 2, 3 (PWM) |
| `I2C_SDA`, `I2C_SCL` | 21, 22 | Jalur I2C untuk OLED dan INA219 |

## PWM

| Nama | Bawaan | Fungsi |
|---|---|---|
| `PWM_FREQ` | 5000 | Frekuensi PWM (Hz) |
| `PWM_RES` | 10 | Resolusi PWM (bit), nilai 0 sampai 1023 |
| `PWM_MAX` | dihitung | Nilai duty maksimum |

## Tingkat kecerahan (%)

| Nama | Bawaan | Kondisi |
|---|---|---|
| `LEVEL_OFF` | 0 | Siang |
| `LEVEL_STBY` | 30 | Malam, tidak ada aktivitas |
| `LEVEL_ASSIST` | 70 | Tiang di depan arah gerak |
| `LEVEL_FULL` | 100 | Tiang tempat orang berada |

## Waktu

| Nama | Bawaan | Fungsi |
|---|---|---|
| `HOLD_MS` | 5000 | Lama tanpa gerakan sebelum lampu kembali ke siaga (ms) |
| `DIR_WINDOW_MS` | 6000 | Jeda maksimum antar dua PIR bersebelahan untuk menentukan arah (ms) |
| `DAYNIGHT_DEBOUNCE_MS` | 3000 | Penundaan sebelum status siang/malam berganti (ms) |
| `RAMP_TICK_MS` | 15 | Selang pembaruan kecerahan (ms) |
| `RAMP_UP_STEP` | 5.0 | Kenaikan kecerahan per selang (%) |
| `RAMP_DOWN_STEP` | 0.3 | Penurunan kecerahan per selang (%), makin kecil makin lambat |

## LDR

| Nama | Bawaan | Fungsi |
|---|---|---|
| `LDR_DARK_IS_HIGH` | true | Ubah ke false bila pembacaan modul turun saat gelap (siang/malam terbalik) |
| `NIGHT_ON_PCT` | 60 | Tingkat kegelapan (%) untuk masuk mode malam |
| `NIGHT_OFF_PCT` | 40 | Tingkat kegelapan (%) untuk kembali ke siang |

## Deteksi gangguan

| Nama | Bawaan | Fungsi |
|---|---|---|
| `DEFAULT_I100_MA_PER_LAMP` | 12 | Perkiraan arus satu lampu pada 100% (mA), diganti hasil kalibrasi |
| `FAULT_RATIO` | 0.5 | Gangguan bila arus terukur kurang dari rasio ini terhadap arus yang diharapkan |
| `FAULT_MIN_EXPECTED_MA` | 3 | Batas arus minimal yang diharapkan agar deteksi dijalankan (mA) |
| `FAULT_CONFIRM_MS` | 3000 | Lama kondisi harus bertahan sebelum peringatan muncul (ms) |

## OLED

| Nama | Nilai | Fungsi |
|---|---|---|
| `SCREEN_W`, `SCREEN_H` | 128, 64 | Ukuran layar (piksel) |
| `OLED_ADDR` | 0x3C | Alamat I2C OLED |
