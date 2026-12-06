# Logika Kendali

Kode: fungsi `updateDayNight()`, `updatePIR()`, `computeTargets()`, `rampLamps()` di `PJU_Pintar_ESP32.ino`.

## Aturan kecerahan

1. **Siang** (LDR terang): semua lampu 0 %.
2. **Malam, tidak ada aktivitas**: semua lampu 30 % (siaga).
3. **Malam, ada orang di sebuah tiang**:
   - tiang tempat orang berada: **100 %**
   - tiang di depan arah gerak: **70 %**
   - tiang lain (termasuk di belakang): **30 %**
4. **Tidak ada gerakan selama 5 detik**: semua lampu turun perlahan ke 30 %.

## Contoh (arah tiang 1 → 3)

| Posisi orang | Tiang 1 | Tiang 2 | Tiang 3 |
|---|---|---|---|
| Tidak ada | 30 % | 30 % | 30 % |
| Tiang 1 | 100 % | 70 % | 30 % |
| Tiang 2 | 30 % | 100 % | 70 % |
| Tiang 3 (datang dari tiang 2) | 30 % | 30 % | 100 % |
| Tiang 3 (posisi awal, arah belum diketahui) | 30 % | 70 % | 100 % |

Arah sebaliknya (tiang 3 → 1) berlaku simetris: orang di tiang 3 → T3 100 %, T2 70 %, T1 30 %; orang di tiang 2 → T2 100 %, T1 70 %, T3 30 %.

## Penentuan posisi dan arah

- **Posisi**: tiang yang sensor PIR-nya *terakhir* terpicu (tepi naik). Hanya satu posisi aktif pada satu waktu.
- **Arah**: bila PIR tiang yang bersebelahan terpicu berurutan dalam `DIR_WINDOW_MS` (6 detik), arah = dari tiang pertama ke tiang kedua.
- Selama arah belum pernah terdeteksi, dipakai arah bawaan **tiang 1 → 3**. Setelah terdeteksi, arah terakhir dipakai sampai ada arah baru.
- Bila orang berada di ujung jalan dan arah belum diketahui (posisi awal), satu-satunya tiang tetangga dinyalakan 70 %. Contoh: orang pertama kali muncul di tiang 3 → T3 100 %, T2 70 %, T1 30 %.

## Transisi kecerahan

Perubahan kecerahan di-*ramp* agar tidak berkedip:

| Arah | Kecepatan | Waktu tempuh 30 % ↔ 100 % |
|---|---|---|
| Naik | 5 % / 15 ms | ± 0,2 detik |
| Turun | 0,3 % / 15 ms | ± 3,5 detik |

## Siang / malam

LDR dibaca 16 kali lalu dirata-rata. Histeresis: masuk malam bila kegelapan ≥ 60 %, kembali siang bila ≤ 40 %, dengan penundaan 3 detik untuk mencegah bolak-balik.

## Daya, energi, dan fault

- INA219 memberi tegangan dan arus → `P = V × I`, `E = Σ P·Δt`.
- **Baseline**: energi bila ketiga lampu 100 % terus-menerus di malam hari. Besarnya diukur lewat tombol **Kalibrasi baseline** di dashboard.
- **Penghematan** = `1 − E_aktual / E_baseline`.
- **Fault**: bila lampu diperintah menyala dan arus terukur < 50 % dari arus yang diharapkan selama 3 detik (setelah kecerahan stabil), dashboard dan OLED menampilkan peringatan. Karena hanya ada satu sensor arus, tiang yang rusak belum dapat ditentukan.
