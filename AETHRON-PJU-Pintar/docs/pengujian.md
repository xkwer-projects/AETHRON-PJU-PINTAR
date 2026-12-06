# Panduan Pengujian

Isi kolom **Hasil** saat pengujian dilakukan.

## 1. Pengujian per komponen

| No | Uji | Cara | Hasil yang diharapkan | Hasil |
|---|---|---|---|---|
| 1 | Hotspot dan dashboard | Sambung ke Wi-Fi `PJU-Pintar`, buka `192.168.4.1` | Dashboard tampil, badge "terhubung ke alat" | |
| 2 | OLED | Nyalakan alat | Tampil status, IP, dan nilai daya | |
| 3 | LDR siang | Beri cahaya ke LDR | Mode SIANG, semua lampu 0 % | |
| 4 | LDR malam | Tutup LDR | Mode MALAM, semua lampu 30 % | |
| 5 | PWM | Lihat tiap lampu saat 30 %, 70 %, 100 % | Kecerahan berbeda jelas | |
| 6 | INA219 | Lihat nilai V dan mA | Nilai tidak 0 saat lampu menyala | |

## 2. Pengujian skenario gerakan (malam)

| No | Skenario | Tiang 1 | Tiang 2 | Tiang 3 | Hasil |
|---|---|---|---|---|---|
| 1 | Tidak ada gerakan | 30 % | 30 % | 30 % | |
| 2 | Gerakan di tiang 1 | 100 % | 70 % | 30 % | |
| 3 | Lalu berpindah ke tiang 2 | 30 % | 100 % | 70 % | |
| 4 | Lalu berpindah ke tiang 3 | 30 % | 30 % | 100 % | |
| 5 | Diam 5 detik | turun ke 30 % | 30 % | 30 % | |
| 6 | Arah sebaliknya (3 → 2) | 70 % | 100 % | 30 % | |
| 7 | Gerakan pertama kali di tiang 3 (posisi awal) | 30 % | 70 % | 100 % | |

## 3. Pengujian energi dan fault

| No | Uji | Cara | Hasil yang diharapkan | Hasil |
|---|---|---|---|---|
| 1 | Kalibrasi baseline | Tekan tombol di dashboard | Pesan "Kalibrasi berhasil" | |
| 2 | Penghematan | Jalankan beberapa menit dengan sedikit gerakan | Persentase hemat naik | |
| 3 | Fault | Cabut satu LED saat menyala | Banner peringatan muncul dalam ± 3–5 detik | |

## Tips

- Sesuaikan `LDR_DARK_IS_HIGH` di `config.h` bila siang/malam terbalik.
- Bila hotspot tidak muncul: cek kabel dan adaptor (brownout), lalu lihat Serial Monitor 115200.
- Lampu dapat dites tanpa INA219; nilai daya akan 0 dan fault tidak aktif.
