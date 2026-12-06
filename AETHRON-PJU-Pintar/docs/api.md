# API Dashboard (custom server pada ESP32)

Server berjalan di ESP32 (`WebServer`, port 80). Tidak membutuhkan internet maupun cloud.

| Method | Path | Fungsi |
|---|---|---|
| GET | `/` | Halaman dashboard |
| GET | `/api/status` | Data sensor dan status dalam JSON |
| POST | `/api/calibrate` | Mulai kalibrasi baseline (3 lampu 100 % selama ± 3,5 detik) |
| POST | `/api/reset` | Reset akumulasi energi |
| * | path lain | Dialihkan (302) ke `/` — captive portal |

## Contoh respons `/api/status`

```json
{
  "night": true,
  "dark": 86.0,
  "dir": 1,
  "lamps": [100.0, 70.0, 30.0],
  "pir": [true, false, false],
  "v": 4.980,
  "i": 25.10,
  "p": 125.00,
  "e": 0.01250,
  "eb": 0.02300,
  "save": 45.65,
  "fault": false,
  "calibrated": true,
  "up": 1234,
  "cal": ""
}
```

| Field | Arti |
|---|---|
| `night` | `true` bila malam |
| `dark` | Tingkat kegelapan LDR (0–100 %) |
| `dir` | Arah gerak: `1` = tiang 1→3, `-1` = tiang 3→1, `0` = belum diketahui |
| `lamps` | Kecerahan tiap lampu (%) |
| `pir` | Status gerakan tiap tiang |
| `v`, `i`, `p` | Tegangan (V), arus (mA), daya (mW) |
| `e`, `eb` | Energi aktual dan baseline (Wh) |
| `save` | Penghematan (%) |
| `fault` | `true` bila terindikasi gangguan lampu |
| `calibrated` | `true` bila kalibrasi baseline sudah dilakukan |
| `up` | Lama alat menyala (detik) |
| `cal` | Pesan status kalibrasi |

## Integrasi platform lain (opsional)

Karena data tersedia sebagai JSON, `/api/status` dapat diteruskan ke Blynk, ThingsBoard, atau Antares dengan menambahkan klien HTTP/MQTT di firmware. Pada versi lomba ini dipakai custom server lokal.
