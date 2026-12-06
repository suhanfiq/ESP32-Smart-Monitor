# ESP32 Smart Monitor

Proyek IoT sederhana: ESP32 membaca **suhu**, **kelembapan**, dan **gerakan**, lalu mengirimkannya ke dashboard **Blynk** secara real-time lewat WiFi.

> **Status:** diuji di simulator [Wokwi](https://wokwi.com). Versi hardware fisik belum diuji.

![Dashboard Blynk](Layout.png)

## Video Demonstrasi

[[▶ Tonton Video Demonstrasi](./smart-monitor-demo.mp4)]
(https://github.com/suhanfiq/ESP32-Smart-Monitor/issues/1#issue-6827814556)

## Fitur

- Membaca suhu dan kelembapan dari sensor **DHT22**
- Mendeteksi gerakan dengan sensor **PIR HC-SR501**
- Mengirim data ke **Blynk Cloud** tiap beberapa detik
- Dashboard web: Gauge (suhu), Radial Gauge (kelembapan), LED (gerakan)
- Data juga dicetak ke Serial Monitor untuk debugging

## Komponen

| Komponen | Fungsi |
|---|---|
| ESP32-S2 DevKitM-1 (simulasi Wokwi) | Mikrokontroler + WiFi |
| DHT22 | Sensor suhu dan kelembapan |
| PIR HC-SR501 | Sensor gerakan |

## Pengkabelan

| Dari | Ke |
|---|---|
| DHT22 VCC | ESP32 5V |
| DHT22 GND | ESP32 GND |
| DHT22 SDA (data) | ESP32 GPIO 15 |
| PIR VCC | ESP32 5V |
| PIR GND | ESP32 GND |
| PIR OUT | ESP32 GPIO 14 |

Detail lengkap ada di `diagram.json`.

## Cara menjalankan (simulasi)

1. **Buat template di Blynk** ([blynk.cloud](https://blynk.cloud)): hardware ESP32, koneksi WiFi.
2. Tambahkan 3 datastream:

   | Pin | Nama | Tipe | Min | Max | Satuan |
   |---|---|---|---|---|---|
   | V0 | Suhu | Double | -40 | 80 | °C |
   | V1 | Lembap | Double | 0 | 100 | % |
   | V2 | Gerak | Integer | 0 | 1 | - |

3. Buat **device** dari template itu, lalu salin **Template ID**, **Template Name**, dan **Auth Token**.
4. Buat project baru di Wokwi, salin `sketch.ino` dan `diagram.json` dari repo ini.
5. Buat file `libraries.txt` di Wokwi dengan isi:
   ```
   Blynk
   DHT sensor library
   Adafruit Unified Sensor
   ```
6. Isi tiga nilai `BLYNK_...` di bagian atas `sketch.ino` dengan data dari langkah 3.
7. Klik **Run**. Ubah nilai suhu/lembap lewat komponen DHT22 dan klik **Simulate motion** di PIR, lalu lihat dashboard Blynk berubah.

> **Jangan commit Auth Token asli.** Gunakan placeholder, dan buat token baru di Blynk kalau pernah terlanjur terunggah.

## Rencana pengembangan

- [ ] Uji di ESP32 DevKit fisik
- [ ] Notifikasi saat suhu melewati batas
- [ ] Riwayat data dan grafik di dashboard
- [ ] Web server mandiri tanpa cloud pihak ketiga

## Penulis

Muhammad Fiqri Suhanda, S1 Teknik Elektro
