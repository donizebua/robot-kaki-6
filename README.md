# Hexapod Robot Simulation & Wireless Control

Proyek ini merupakan simulasi dan sistem kendali robot hexapod menggunakan **Webots**, **ESP32**, **NRF24L01**, dan **Joystick**.

Alur komunikasi sistem:

```
Joystick
    │
    ▼
send_joystick.py (PC)
    │ Serial
    ▼
ESP32 Transmitter (hexapod_tx.ino)
    │ NRF24L01
    ▼
ESP32 Receiver (Robot)
    │
    ▼
Hexapod Robot
```

---

## Repository Contents

Repository ini berisi tiga file utama:

```
.
├── hexapod_robotika_webots.zip
├── hexapod_tx/
│   └── hexapod_tx.ino
└── send_joystick.py
```

### 1. `hexapod_robotika_webots.zip`

Berisi proyek simulasi Webots.

Setelah diekstrak, di dalamnya terdapat file world (`.wbt`) yang digunakan untuk menjalankan simulasi robot hexapod.

---

### 2. `hexapod_tx`

Program Arduino untuk **ESP32 Transmitter**.

Fungsi program ini:

* menerima data dari komputer melalui Serial
* mengubah data menjadi paket komunikasi NRF24L01
* mengirimkan data ke robot secara wireless

---

### 3. `send_joystick.py`

Program Python untuk membaca input joystick.

Fungsi program ini:

* membaca seluruh input joystick
* mengirimkan data ke ESP32 melalui komunikasi Serial

---

# Cara Menjalankan

## 1. Jalankan Simulasi Webots

* Ekstrak file `hexapod_robotika_webots.zip`.
* Buka Webots.
* Buka file world (`.wbt`) yang terdapat pada folder hasil ekstraksi.
* Jalankan simulasi.

---

## 2. Upload Program ke ESP32

Buka:

```
hexapod_tx/hexapod_tx.ino
```

Kemudian:

* pilih board ESP32 yang sesuai
* pilih COM Port
* upload program ke ESP32

Pastikan modul **NRF24L01** telah terpasang pada ESP32.

---

## 3. Jalankan Program Python

Pastikan telah menginstal dependency yang diperlukan.

Contoh:

```bash
pip install pyserial pygame
```

Kemudian jalankan:

```bash
python send_joystick.py
```

Program akan:

1. membaca input joystick,
2. mengirim data melalui Serial,
3. ESP32 akan meneruskan data menggunakan NRF24L01.

---

## 4. Troubleshooting

Jika menemukan beberapa masalah dalam menjalankan program, mungkin ada kesalahan sebagai berikut:

### a. Alur jalan program
Program harus dijalankan dengan urutan sebagai berikut:
1. Buka webots terlebih dahulu, lalu jalankan simulasi. Robot akan mulai berdiri.
2. Hubungkan ESP32 Transmitter ke laptop, dan pastikan alamat serial bernama '/dev/ttyUSB0'. Jika nama berubah, maka alamat serial harus diubah pada program arduino ide dan python.
3. Jika esp32 sudah terkoneksi, baru jalankan program send_joystick.py

### b. next troubleshoot --

---

# Sistem Komunikasi

Alur komunikasi keseluruhan adalah:

```
Joystick
    │
    ▼
send_joystick.py
    │
    ▼
Serial USB
    │
    ▼
ESP32 Transmitter
    │
    ▼
NRF24L01
    │
    ▼
ESP32 Receiver
    │
    ▼
Robot Hexapod
```

---

# Requirements

### Hardware

* ESP32
* 2 × NRF24L01
* USB Cable
* Joystick/Gamepad

### Software

* Webots
* Arduino IDE
* Python 3
* pygame
* pyserial

---

# Notes

* Jalankan Webots terlebih dahulu sebelum mulai melakukan pengujian.
* Pastikan joystick telah terdeteksi oleh komputer.
* Pastikan COM Port pada `send_joystick.py` sesuai dengan ESP32 yang digunakan.
* Pastikan kedua modul NRF24L01 menggunakan alamat dan channel yang sama agar komunikasi dapat berlangsung dengan baik.

---

# License

Proyek ini dibuat untuk keperluan pembelajaran dan pengembangan robot hexapod.
