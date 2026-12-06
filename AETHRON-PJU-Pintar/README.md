# AETHRON · PJU Pintar

**Pengatur Otomatis Kecerahan Lampu Jalan saat Tidak Ada Aktivitas** — sistem penerangan jalan pintar berbasis ESP32 dengan pemantauan daya dan dashboard web.

Tim **AETHRON** · SMK Negeri 4 Malang · 2026
Naufal Aryasatya · Moch Arkhan Putra Al Awal

---

## Ringkasan

Lampu jalan konvensional menyala penuh sepanjang malam walaupun jalan sepi. Sistem ini menyesuaikan kecerahan lampu secara otomatis:

- **LDR** membedakan siang dan malam.
- **3 sensor PIR** (satu per tiang) mendeteksi posisi dan arah gerak.
- **ESP32** mengatur kecerahan tiga lampu LED dengan PWM.
- **INA219** mengukur tegangan, arus, daya, dan energi, serta mendeteksi lampu rusak.
- **OLED 0,96"** dan **dashboard web** menampilkan hasil pemantauan.

## Skema kecerahan

| Kondisi | Tiang 1 | Tiang 2 | Tiang 3 |
|---|---|---|---|
| Siang | 0 % | 0 % | 0 % |
| Malam, tidak ada aktivitas | 30 % | 30 % | 30 % |
| Orang di tiang 1 | **100 %** | 70 % | 30 % |
| Orang di tiang 2 | 30 % | **100 %** | 70 % |
| Orang di tiang 3 | 30 % | 30 % | **100 %** |
| Tanpa gerakan ± 5 detik | turun perlahan ke 30 % | | |

Tiang di depan arah gerak naik ke 70 % lebih dulu (*welcoming light*). Bila orang pertama kali muncul di ujung jalan (arah belum diketahui), tiang tetangganya yang menyala 70 %, misalnya orang di tiang 3 → T3 100 %, T2 70 %, T1 30 %. Detail aturan ada di [docs/logika-kendali.md](docs/logika-kendali.md).

## Struktur repositori

```
AETHRON-PJU-Pintar/
├── README.md                          ← dokumen ini
├── LICENSE
├── firmware/
│   └── PJU_Pintar_ESP32/              ← buka folder ini di Arduino IDE
│       ├── PJU_Pintar_ESP32.ino       ← program utama (logika, sensor, web server)
│       ├── config.h                   ← semua pengaturan (Wi-Fi, pin, kecerahan, waktu)
│       └── dashboard_html.h           ← halaman dashboard (dibuat otomatis)
├── dashboard/
│   └── index.html                     ← sumber dashboard; bisa dibuka langsung (mode demo)
├── docs/
│   ├── wiring.md                      ← pin dan rangkaian
│   ├── konfigurasi.md                 ← penjelasan tiap nilai di config.h
│   ├── logika-kendali.md              ← aturan kendali
│   ├── api.md                         ← endpoint dan format JSON
│   └── pengujian.md                   ← panduan dan tabel pengujian
└── tools/
    └── embed_dashboard.py             ← index.html → dashboard_html.h
```

## Perangkat keras

| No | Komponen | Spesifikasi | Jumlah |
|---|---|---|---|
| 1 | Mikrokontroler | ESP32 DevKit | 1 |
| 2 | Sensor gerak | PIR AM312 | 3 |
| 3 | Sensor cahaya | LDR modul LM393 | 1 |
| 4 | Sensor arus dan tegangan | INA219 | 1 |
| 5 | Lampu | LED putih 5 mm | 3 |
| 6 | Transistor | 2N2222 | 3 |
| 7 | Resistor LED / basis | 150 Ω / 1 kΩ | 3 / 3 |
| 8 | Display | OLED 0,96" I2C | 1 |
| 9 | Catu daya | Adaptor 5 V, min. 1 A | 1 |

Pemasangan pin lengkap: [docs/wiring.md](docs/wiring.md).

## Perangkat lunak

- **Firmware**: Arduino C++ (ESP32 Arduino core 2.x atau 3.x).
- **Platform dashboard**: *custom server* — web server berjalan langsung di ESP32 sehingga tidak butuh cloud atau internet. Data tersedia dalam JSON ([docs/api.md](docs/api.md)) bila ingin diteruskan ke Blynk, ThingsBoard, atau Antares.
- **Library** (Library Manager Arduino IDE):
  - Adafruit SSD1306
  - Adafruit GFX Library
  - Adafruit INA219

## Cara upload

1. Pasang Arduino IDE dan dukungan board **ESP32**, lalu install tiga library di atas.
2. Buka `firmware/PJU_Pintar_ESP32/PJU_Pintar_ESP32.ino` (ketiga file di folder itu harus ikut terbuka).
3. Pilih board **ESP32 Dev Module** dan port yang sesuai, lalu **Upload**.
4. Buka Serial Monitor (115200 baud) untuk melihat alamat dashboard.

## Mengakses dashboard

**Tanpa Wi-Fi (default):** alat membuat hotspot sendiri.

1. Sambungkan HP/laptop ke Wi-Fi **PJU-Pintar** (password `12345678`).
2. Dashboard terbuka otomatis (captive portal). Bila tidak, buka `http://192.168.4.1`.

**Lewat Wi-Fi yang ada:** di `config.h` isi `WIFI_SSID` dan `WIFI_PASS`, lalu ubah `FORCE_AP_MODE` menjadi `false`. Alamat IP tampil di OLED dan Serial Monitor.

**Pratinjau tanpa alat:** buka `dashboard/index.html` di browser. Dashboard otomatis masuk mode demo dengan data simulasi.

## Kalibrasi

Setelah rangkaian terpasang, tekan **Kalibrasi baseline** di dashboard. Ketiga lampu menyala 100 % selama ± 3,5 detik untuk mengukur arus dan daya acuan, yang dipakai menghitung penghematan dan batas deteksi fault.

## Mengubah tampilan dashboard

1. Edit `dashboard/index.html`.
2. Jalankan `python tools/embed_dashboard.py` untuk memperbarui `dashboard_html.h`.
3. Upload ulang firmware.

## Batasan

- Satu sensor arus untuk tiga lampu, sehingga fault belum menunjukkan tiang mana yang rusak.
- Sistem melacak satu objek bergerak pada satu waktu.
- Nilai duty cycle PWM tidak sama dengan persentase kecerahan atau daya; hasil sebenarnya perlu diukur lewat pengujian ([docs/pengujian.md](docs/pengujian.md)).

## Referensi

1. Pradanugraha & Sudiarto (2022). Pengaruh Sistem Peredupan terhadap Efisiensi Energi PJU pada Universitas Indonesia Berdasarkan Metode Lumen.
2. Sastra Surya dkk. (2023). Sistem Kontrol dan Pengawasan PJUTS yang Cerdas Berbasis Mikrokontroler dengan Pemantauan.
3. Diah Larasati dkk. (2024). Analisis Penghematan Energi Listrik pada PJU di Ruas Jalan Lamper Tengah Kota Semarang Menggunakan LED dan PJU-TS.
4. Saputra & Surapati (2024). Analisis Efektivitas Sistem Kendali Otomatis PJU Berbasis IoT Menggunakan ESP32 dengan Metode Regresi Linier.
5. Sanhaji dkk. (2025). Analisis Daya Listrik PJU Otomatis Menggunakan Sensor LDR dan PIR Berbasis PLC.
6. Darsana dkk. (2025). Rancang Bangun Sistem Sensor Otomatis pada Alat Penerangan Jalan (APJ) di Jalan Bukit Dharma Raya Jimbaran.
7. Hadhiwibowo dkk. (2026). Pengembangan Sistem Lampu Jalan Otomatis Berbasis ESP32 dengan Integrasi Sensor LDR dan PIR untuk Efisiensi Energi.

## Lisensi

MIT — lihat [LICENSE](LICENSE).
