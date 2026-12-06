# Pemasangan Hardware

## Tabel pin ESP32

| Komponen | Pin modul | Pin ESP32 | Catatan |
|---|---|---|---|
| Sensor LDR LM393 | AO | GPIO34 (ADC1) | Daya dari **3V3**, bukan 5V, agar keluaran analog aman untuk ADC ESP32 |
| Sensor PIR AM312 #1 | OUT | GPIO27 | Tiang 1 |
| Sensor PIR AM312 #2 | OUT | GPIO26 | Tiang 2 |
| Sensor PIR AM312 #3 | OUT | GPIO25 | Tiang 3 |
| Transistor 2N2222 #1 | Basis (via 1 kΩ) | GPIO18 | PWM lampu tiang 1 |
| Transistor 2N2222 #2 | Basis (via 1 kΩ) | GPIO19 | PWM lampu tiang 2 |
| Transistor 2N2222 #3 | Basis (via 1 kΩ) | GPIO23 | PWM lampu tiang 3 |
| INA219 | SDA / SCL | GPIO21 / GPIO22 | I2C, alamat 0x40 |
| OLED 0,96" | SDA / SCL | GPIO21 / GPIO22 | I2C, alamat 0x3C |

Pin dapat diubah di `firmware/PJU_Pintar_ESP32/config.h`.

## Jalur daya lampu

INA219 dipasang **seri** di jalur 5 V menuju ketiga LED, sehingga yang terukur hanya konsumsi lampu.

```
Adaptor 5V (+) --> INA219 VIN+ --> (shunt) --> INA219 VIN- --+--> R150 --> LED1 --> Kolektor 2N2222 #1 --> Emitor --> GND
                                                             +--> R150 --> LED2 --> Kolektor 2N2222 #2 --> Emitor --> GND
                                                             +--> R150 --> LED3 --> Kolektor 2N2222 #3 --> Emitor --> GND

GPIO18/19/23 --> R1k --> Basis 2N2222 (masing-masing)
```

Semua GND (adaptor, ESP32, INA219, sensor, OLED) harus disatukan.

## Catu daya

- Adaptor 5 V minimal 1 A (disarankan 2 A) ke pin VIN ESP32 dan jalur lampu.
- Sensor PIR, LDR, OLED, dan INA219 memakai 3V3 dari ESP32.
- Gunakan kabel USB/adaptor yang baik. Daya kurang membuat ESP32 restart (brownout) saat Wi-Fi menyala.

## Perhitungan resistor LED (perkiraan)

LED putih 5 mm: Vf ≈ 3 V. Dengan 5 V dan 150 Ω, arus ≈ (5 − 3) / 150 ≈ 13 mA per lampu.
Arus basis: (3,3 − 0,7) / 1 kΩ ≈ 2,6 mA, cukup untuk menjenuhkan 2N2222 pada arus tersebut.
