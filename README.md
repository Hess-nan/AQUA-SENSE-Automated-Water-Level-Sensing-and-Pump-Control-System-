# ESP32-Based IoT Water Tank Monitoring and Automatic Pump Control System

Sistem monitoring ketinggian air dan pengendalian pompa otomatis berbasis ESP32 menggunakan sensor ultrasonik JSN-SR04T, relay, LED indikator, dan komunikasi MQTT.

## 1. Project Overview

### 1.1 Latar Belakang

Pengelolaan persediaan air dalam toren memerlukan pemantauan ketinggian air agar pengguna dapat mengetahui volume air yang tersedia. Pengisian air secara manual juga memerlukan perhatian untuk mencegah toren mengalami kekosongan atau meluap.

Proyek ini mengembangkan sistem monitoring dan pengendalian pompa air otomatis berbasis mikrokontroler ESP32. Sistem menggunakan sensor ultrasonik JSN-SR04T untuk mengukur jarak antara sensor dan permukaan air. Hasil pengukuran diproses untuk memperoleh estimasi tinggi air, volume air, dan persentase kapasitas toren.

Selain melakukan monitoring, ESP32 mengendalikan pompa melalui relay berdasarkan batas ketinggian air yang telah ditentukan. Sistem juga menyediakan indikator LED serta pengiriman data melalui protokol MQTT.

### 1.2 Tujuan Proyek

1. Mengembangkan sistem pengukuran ketinggian air menggunakan sensor ultrasonik.
2. Menghitung estimasi volume air dan persentase kapasitas toren.
3. Mengimplementasikan pengendalian pompa air secara otomatis.
4. Menyediakan indikator visual kondisi pengoperasian pompa.
5. Mengirimkan data pengukuran dan status sistem melalui Wi-Fi dan MQTT.
6. Membuat sistem yang dapat dikonfigurasi untuk berbagai ukuran toren.

### 1.3 Ruang Lingkup

Proyek berfokus pada pengembangan perangkat keras dan firmware, meliputi:
- Akuisisi data sensor.
- Pengolahan dan perhitungan volume air.
- Pengendalian pompa menggunakan relay.
- Indikator LED.
- Komunikasi data menggunakan MQTT.

Pembuatan dashboard, aplikasi pengguna, dan antarmuka visual berbasis web tidak termasuk dalam ruang lingkup pengembangan proyek ini.

---

## 2. System Features

| Fitur | Fungsi |
|---|---|
| Water Level Monitoring | Mengukur jarak permukaan air menggunakan JSN-SR04T. |
| Water Volume Calculation | Menghitung estimasi volume air berdasarkan geometri toren. |
| Water Level Percentage | Menghitung persentase kapasitas air yang terukur. |
| Automatic Pump Control | Mengendalikan pompa secara otomatis menggunakan relay. |
| Hysteresis Control | Mengurangi frekuensi perpindahan kondisi ON/OFF pompa. |
| LED Indicator | Memberikan informasi visual mengenai status pompa. |
| MQTT Communication | Mengirimkan hasil monitoring dalam format JSON. |

---

## 3. Hardware Components

### 3.1 ESP32-WROOM-32

ESP32-WROOM-32 merupakan mikrokontroler utama yang bertanggung jawab atas pemrosesan data dan pengendalian keseluruhan sistem.

Fungsi:
- Membaca data dari sensor JSN-SR04T.
- Mengolah hasil pengukuran jarak.
- Menghitung tinggi dan volume air.
- Menentukan kondisi pengoperasian pompa.
- Mengendalikan relay dan LED.
- Mengirimkan data melalui Wi-Fi dan MQTT.

### 3.2 Sensor Ultrasonik JSN-SR04T

JSN-SR04T merupakan sensor pengukur jarak ultrasonik yang dilengkapi transduser tahan air.

Sensor bekerja dengan mengirimkan gelombang ultrasonik melalui pin TRIG dan menerima gelombang pantul melalui pin ECHO.

Jarak dihitung berdasarkan waktu tempuh gelombang:

d = v × t / 2

Keterangan:
- d = jarak sensor ke permukaan air.
- v = kecepatan rambat suara di udara.
- t = waktu tempuh gelombang pergi dan kembali.

Sensor dipasang pada bagian atas toren dengan orientasi menghadap permukaan air. Posisi pemasangan perlu memastikan jalur pengukuran bebas dari penghalang dan tidak tepat berada di atas aliran masuk air.

### 3.3 Relay / Solid State Relay

Relay digunakan sebagai sakelar untuk mengendalikan suplai daya pompa berdasarkan sinyal dari ESP32.

Dalam rancangan skematik awal digunakan SSR dengan label 40 A. Pemilihan jenis relay final disesuaikan dengan:
- Tegangan kerja pompa.
- Arus nominal pompa.
- Arus awal atau starting current.
- Jenis beban AC atau DC.
- Karakteristik dan rating keluaran relay.

Spesifikasi relay final belum ditetapkan.

### 3.4 LED Indikator

Sistem menggunakan dua LED sebagai indikator visual.

- LED hijau: menunjukkan kondisi pompa ON berdasarkan logika firmware saat ini.
- LED merah: menunjukkan kondisi pompa OFF berdasarkan logika firmware saat ini.

Masing-masing LED menggunakan resistor pembatas arus.

### 3.5 Komponen Pendukung

- Resistor pembagi tegangan pada jalur ECHO sensor, jika diperlukan.
- Catu daya ESP32 dan rangkaian sensor.
- Catu daya rangkaian relay sesuai spesifikasinya.
- Kabel penghubung dan terminal rangkaian.

---

## 4. Pin Configuration

Konfigurasi GPIO berdasarkan firmware saat ini:

| Komponen | Pin | GPIO ESP32 | Mode |
|---|---|---:|---|
| JSN-SR04T | TRIG | GPIO 12 | OUTPUT |
| JSN-SR04T | ECHO | GPIO 13 | INPUT |
| Relay | Input kontrol | GPIO 32 | OUTPUT |
| LED merah | Anoda melalui resistor | GPIO 4 | OUTPUT |
| LED hijau | Anoda melalui resistor | GPIO 2 | OUTPUT |

### 4.1 Fungsi Pin Sensor

**TRIG (GPIO 12)**

Mengirimkan pulsa pemicu agar sensor memancarkan gelombang ultrasonik.

**ECHO (GPIO 13)**

Menerima sinyal pulsa yang durasinya digunakan untuk menghitung jarak.

Catatan: GPIO ESP32 menggunakan logika 3,3 V. Tegangan ECHO dari modul JSN-SR04T perlu diperiksa dan diturunkan jika mencapai 5 V. Jangan menghubungkan sinyal 5 V langsung ke GPIO ESP32.

### 4.2 Fungsi Pin Relay

**GPIO 32**

Mengirimkan sinyal digital untuk mengaktifkan atau menonaktifkan rangkaian relay.

Firmware saat ini menggunakan HIGH untuk mengaktifkan pompa dan LOW untuk menonaktifkan pompa. Logika tersebut harus disesuaikan dengan polaritas input modul relay yang digunakan.

### 4.3 Fungsi Pin LED

- GPIO 4: indikator merah.
- GPIO 2: indikator hijau.

Keduanya dikendalikan berdasarkan perubahan status pompa.

---

## 5. Wiring and Circuit

Bagian ini menjelaskan hubungan kelistrikan antara ESP32, sensor ultrasonik, relay, dan LED indikator.

### 5.1 Skematik Rangkaian

![Skematik rangkaian elektronik](images/skema-rangkaian.png)

### 5.2 Foto Implementasi Perangkat

![Implementasi perangkat keras](images/hardware-toren.jpg)

Gambar implementasi digunakan untuk memperlihatkan bentuk fisik rangkaian dan pemasangan komponen pada sistem.

---

## 6. System Architecture and Working Principle

### 6.1 Arsitektur Sistem

Sistem terdiri atas lima bagian utama:

1. Sensor sebagai perangkat akuisisi data.
2. ESP32 sebagai unit pemrosesan.
3. Relay sebagai aktuator pengendali pompa.
4. LED sebagai indikator kondisi.
5. MQTT sebagai media komunikasi data.

Alur kerja:

JSN-SR04T → ESP32 → Pengolahan Data → Perhitungan Volume dan Kontrol Pompa → LED dan Relay → MQTT Broker.

ESP32 menjadi pusat pengolahan dan pengendalian. Komunikasi MQTT digunakan untuk mengirimkan hasil pengukuran ke sistem eksternal.

### 6.2 Pengukuran Jarak

Sensor JSN-SR04T membaca jarak permukaan air berdasarkan waktu tempuh gelombang ultrasonik.

Pada firmware saat ini, pembacaan sensor dijadwalkan setiap 50 ms menggunakan fungsi millis().

Sinyal pemicu dikirimkan melalui TRIG, kemudian ESP32 membaca durasi pulsa ECHO menggunakan pulseIn().

Jarak dihitung menggunakan:

d = t × 0,034 / 2

Nilai 0,034 merupakan pendekatan kecepatan suara dalam satuan cm/µs.

### 6.3 Pengolahan Data Sensor

Pembacaan sensor yang memenuhi batas validasi program dikumpulkan untuk dihitung nilai rata-ratanya.

Pada firmware saat ini, pembacaan diterima apabila:

20 cm < jarak < 400 cm

Nilai rata-rata digunakan sebagai masukan perhitungan tinggi air dan kontrol pompa.

### 6.4 Perhitungan Tinggi Air

Toren diasumsikan memiliki bentuk silinder vertikal.

Parameter yang digunakan:

- `tinggiToren` = tinggi bagian dalam toren.
- `tinggiSensor` = tinggi transduser sensor dari dasar bagian dalam toren.
- `jarakRatarata` = jarak rata-rata sensor ke permukaan air.
- `tinggiAir` = tinggi air dari dasar toren.

Secara geometris, persamaan yang sesuai adalah:

tinggiAir = tinggiSensor - jarakRatarata

Pada firmware saat ini, persamaan yang digunakan masih:

tinggiAir = tinggiToren - jarakRatarata

Dengan demikian, kode saat ini mengasumsikan posisi sensor sama dengan tinggi toren. Jika posisi sensor berbeda, rumus tersebut perlu disesuaikan.

### 6.5 Perhitungan Kapasitas Maksimum Terukur

Kapasitas maksimum terukur merupakan volume air maksimum yang dapat dihitung berdasarkan batas minimum pengukuran sensor JSN-SR04T.

Pada program, luas alas toren dihitung menggunakan variabel `luasAlas`:

luasAlas = (PI × diameter²) / 4

Selanjutnya, kapasitas maksimum terukur dihitung menggunakan variabel `volumeTotal`:

volumeTotal = luasAlas × (tinggiToren - jarakMinSensor)

Ketinggian air dihitung menggunakan jarak rata-rata hasil pengukuran sensor:

tinggiAir = tinggiToren - jarakRatarata

Nilai `tinggiAir` kemudian dibatasi menggunakan fungsi `constrain()` agar berada dalam rentang 0 hingga `tinggiToren - jarakMinSensor`.

Volume air yang terukur dihitung menggunakan:

volumeTerukur = luasAlas × tinggiAir

Persentase kapasitas toren dihitung dengan membandingkan volume air terukur terhadap kapasitas maksimum terukur:

persentase = (volumeTerukur / volumeTotal) × 100%

**Keterangan variabel:**

| Variabel | Keterangan | Satuan |
|---|---|---|
| `diameter` | Diameter toren | cm |
| `tinggiToren` | Tinggi toren | cm |
| `jarakMinSensor` | Batas minimum pengukuran sensor | cm |
| `jarakRatarata` | Rata-rata jarak sensor ke permukaan air | cm |
| `luasAlas` | Luas alas toren | cm² |
| `tinggiAir` | Tinggi air hasil perhitungan | cm |
| `volumeTotal` | Kapasitas maksimum terukur | cm³ |
| `volumeTerukur` | Volume air yang terukur | cm³ |
| `persentase` | Persentase kapasitas terukur | % |

**Implementasi dalam program:**

```cpp
float luasAlas = (PI * pow(diameter, 2)) / 4.0f;

// Kapasitas maksimum terukur
float volumeTotal = luasAlas * (tinggiToren - jarakMinSensor);

// Menghitung tinggi air
float tinggiAir = constrain(
    tinggiToren - jarakRatarata,
    0,
    tinggiToren - jarakMinSensor
);

// Menghitung volume air
float volumeTerukur = luasAlas * tinggiAir;

// Menghitung persentase kapasitas
float persentase = (volumeTerukur / volumeTotal) * 100.0;
```

Hasil `volumeTerukur` masih dalam satuan cm³. Pada proses pengiriman JSON dan Serial Monitor, nilai tersebut dikonversi menjadi liter dengan membaginya dengan 1000.

**Catatan:** Rumus di atas mengikuti implementasi firmware saat ini. `volumeTotal` merupakan kapasitas maksimum terukur, bukan selalu kapasitas fisik keseluruhan toren. Selain itu, penggunaan `tinggiToren` pada perhitungan tinggi air perlu disesuaikan apabila `tinggiSensor` berbeda dari `tinggiToren`.

### 6.6 Automatic Pump Control

Pengendalian pompa menggunakan metode hysteresis dengan setpoint dan threshold.

Parameter awal firmware:

- Setpoint = 30 cm.
- Error threshold = 5 cm.

Batas kendali:

| Kondisi jarak sensor | Perintah pompa |
|---|---|
| Lebih dari 35 cm | ON |
| Kurang dari 25 cm | OFF |
| Antara 25–35 cm | Mempertahankan status sebelumnya |

Logika ini menggunakan jarak sensor ke permukaan air. Semakin besar jarak, semakin rendah permukaan air.

Metode hysteresis digunakan untuk menghindari perpindahan kondisi pompa yang terlalu sering ketika pembacaan berada di sekitar nilai setpoint.

### 6.7 LED Indicator

Berdasarkan implementasi firmware:

| Status pompa | LED hijau | LED merah |
|---|---|---|
| ON | Menyala | Mati |
| OFF | Mati | Menyala |

Indikator dikendalikan ketika status pompa mengalami perubahan.

---

## 7. MQTT Communication

ESP32 menggunakan protokol MQTT untuk mengirimkan data monitoring ke broker.

Konfigurasi awal:

| Parameter | Nilai |
|---|---|
| Broker | broker.hivemq.com |
| Port | 1883 |
| Topic | toren/level |
| Interval pengiriman | 1000 ms |
| Format data | JSON |

### 7.1 Format Data JSON

Data yang dikirimkan:

```json
{
  "jarak": 100.0,
  "statusPompa": true,
  "volume": 373.93,
  "statusVolume": false,
  "persentase": 57.14
}
```

Nilai tersebut merupakan contoh ilustrasi, bukan hasil pengujian aktual.

Keterangan:

| Parameter | Keterangan |
|---|---|
| `jarak` | Jarak sensor ke permukaan air dalam cm |
| `statusPompa` | Status pompa ON atau OFF |
| `volume` | Estimasi volume air dalam liter |
| `statusVolume` | Status keterisian berdasarkan ambang 95% |
| `persentase` | Persentase kapasitas terukur |

Broker publik HiveMQ digunakan dalam konfigurasi awal. Penggunaan broker publik memerlukan perhatian terhadap privasi data dan kemungkinan konflik nama topic. Untuk penerapan nyata, disarankan menggunakan broker dengan autentikasi dan komunikasi yang lebih aman.

---

## 8. Software and Libraries

Firmware dikembangkan menggunakan lingkungan Arduino.

Library yang digunakan:

| Library | Fungsi |
|---|---|
| `Arduino.h` | Fungsi dasar pemrograman ESP32 |
| `WiFi.h` | Koneksi jaringan Wi-Fi |
| `PubSubClient.h` | Komunikasi MQTT |
| `ArduinoJson.h` | Membuat dan memproses data JSON |

Konfigurasi jaringan disimpan secara terpisah dalam file `secret.h` agar informasi Wi-Fi dan MQTT tidak tercampur dengan program utama.

---

## 9. Project Configuration

Parameter dimensi toren dirancang agar dapat disesuaikan dengan kondisi instalasi.

| Parameter | Satuan | Fungsi |
|---|---|---|
| `diameter` | cm | Diameter dalam toren |
| `tinggiToren` | cm | Tinggi bagian dalam toren |
| `tinggiSensor` | cm | Tinggi transduser dari dasar toren |
| `jarakMinSensor` | cm | Batas minimum pengukuran |
| `setpoint` | cm | Setelan kendali pompa |
| `ERROR_THRESHOLD` | cm | Lebar hysteresis |

Nilai parameter tidak bersifat tetap dan harus disesuaikan dengan ukuran toren serta posisi pemasangan sensor.

---

## 10. Installation and Configuration

### 10.1 Persiapan Perangkat Lunak

1. Instal Visual Studio Code.
2. Instal ekstensi PlatformIO IDE.
3. Buka folder proyek.
4. Pastikan board ESP32 dan library yang diperlukan sudah dikonfigurasi.
5. Hubungkan ESP32 ke komputer melalui USB.

### 10.2 Konfigurasi Wi-Fi dan MQTT

Buat file `include/secret.h` berdasarkan template berikut:

```cpp
#ifndef SECRET_H
#define SECRET_H

#include <Arduino.h>

constexpr char WIFI_SSID[] = "Nama_Wifi";
constexpr char WIFI_PASSWORD[] = "Password_Wifi";

constexpr char MQTT_BROKER[] = "broker.hivemq.com";
constexpr uint16_t MQTT_PORT = 1883;
constexpr char MQTT_TOPIC[] = "toren/level";

#endif
```

Ganti nilai Wi-Fi sesuai jaringan yang digunakan.

Jangan mengunggah file `secret.h` yang berisi kredensial asli ke repository publik.

### 10.3 Upload Firmware

1. Hubungkan ESP32 ke komputer.
2. Pilih board dan port yang sesuai.
3. Kompilasi firmware.
4. Upload program ke ESP32.
5. Buka Serial Monitor untuk memeriksa hasil pengukuran dan koneksi MQTT.

---

## 11. Testing and Results

Pengujian sistem perlu dilakukan untuk memastikan:
- Sensor mampu mengukur jarak permukaan air.
- Perhitungan tinggi dan volume air sesuai dengan pengukuran aktual.
- Pompa ON dan OFF sesuai batas hysteresis.
- LED menunjukkan status pompa dengan benar.
- Data JSON berhasil dikirim ke broker MQTT.

Hasil pengujian aktual akan ditambahkan setelah proses pengujian perangkat keras selesai.

---

## 12. Limitations and Future Development

Beberapa aspek yang perlu diperhatikan dalam pengembangan selanjutnya:

1. Validasi pembacaan sensor ketika tidak memperoleh pantulan yang benar.
2. Penanganan kondisi ketika tidak terdapat sampel pengukuran valid.
3. Pemisahan proses kontrol pompa dan pengiriman MQTT agar gangguan jaringan tidak menghambat pengendalian.
4. Kalibrasi sensor terhadap permukaan air dan kondisi pemasangan.
5. Pengujian akurasi perhitungan volume terhadap volume air aktual.
6. Pemilihan relay berdasarkan karakteristik listrik pompa.
7. Pengembangan mekanisme keamanan ketika sensor mengalami gangguan.

---

## 13. Safety Considerations

- Pastikan tegangan sinyal sensor sesuai dengan batas input ESP32.
- Gunakan catu daya yang sesuai untuk ESP32, sensor, dan relay.
- Pastikan rating relay sesuai dengan tegangan, arus nominal, dan arus awal pompa.
- Untuk pompa AC, gunakan proteksi listrik dan enclosure yang sesuai.
- Pisahkan jalur tegangan rendah dan tegangan PLN.
- Pastikan instalasi listrik terlindungi dari air dan kelembapan.

---

## 14. Project Status

Proyek masih berada dalam tahap pengembangan.

Komponen dan konfigurasi yang masih memerlukan penetapan final:
- Dimensi toren.
- Posisi pemasangan sensor.
- Jenis relay.
- Spesifikasi pompa.


