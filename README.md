# 🤖 MAN1 Robotics

Project ini berisi beberapa program robot berbasis **Arduino Mega 2560** untuk belajar dasar robotika.

Robot menggunakan **motor DC**, **motor driver L298N**, dan **sensor ultrasonik HC-SR04** untuk mendeteksi jarak dan mengatur gerakan robot secara otomatis.

Project ini memiliki 4 program utama:

1. Human Following Robot
2. Obstacle Avoidance Robot
3. PID Wall Follower
4. Robot Test Code

---

## 🎯 Tujuan Project

Project ini dibuat untuk mempelajari:

* Dasar Arduino
* Sensor ultrasonik HC-SR04
* Motor DC
* Motor driver L298N
* PWM untuk mengatur kecepatan motor
* Robot penghindar halangan
* Robot pengikut objek
* Dasar kontrol PID

---

# 🛠️ Komponen

| Komponen           |     Jumlah | Fungsi                              |
| ------------------ | ---------: | ----------------------------------- |
| Arduino Mega 2560  |          1 | Kontrol utama robot                 |
| L298N Motor Driver |          1 | Mengontrol arah dan kecepatan motor |
| Motor DC Gearbox   |          4 | Menggerakkan robot                  |
| HC-SR04            |          3 | Membaca jarak                       |
| Battery Pack       |          1 | Sumber daya robot                   |
| Chassis Robot      |          1 | Tempat pemasangan komponen          |
| Kabel Jumper       | Secukupnya | Menghubungkan komponen              |

---

# 📁 Struktur Folder

```text
MAN1-Robotics/
│
├── human_following_robot/
│   └── human_following_robot.ino
│
├── obstacle_avoidance_robot/
│   └── obstacle_avoidance_robot.ino
│
├── pid_wall_follower/
│   └── pid_wall_follower.ino
│
├── robot_test_code/
│   └── robot_test_code.ino
│
├── images/
│   ├── l298n_schematic.png
│   └── ultrasonic_schematic.png
│
└── README.md
```

---

# 🔌 Motor Driver L298N

Motor driver L298N digunakan karena Arduino tidak dapat langsung memberikan daya yang cukup untuk menggerakkan motor DC.

Arduino hanya memberikan sinyal kontrol ke L298N, sedangkan motor mendapatkan daya dari baterai melalui L298N.

## Pin Motor

| L298N | Arduino Mega | Fungsi           |
| ----- | -----------: | ---------------- |
| ENA   |            5 | PWM motor kanan  |
| IN1   |           22 | Arah motor kanan |
| IN2   |           23 | Arah motor kanan |
| IN3   |           24 | Arah motor kiri  |
| IN4   |           25 | Arah motor kiri  |
| ENB   |            6 | PWM motor kiri   |

Pin **ENA** dan **ENB** digunakan untuk mengatur kecepatan motor menggunakan PWM.

## Wiring Motor

![Wiring L298N](images/l298n_schematic.png)

---

# 📡 Sensor Ultrasonik HC-SR04

HC-SR04 digunakan untuk mengetahui jarak antara robot dan objek.

Sensor bekerja dengan cara mengirim gelombang ultrasonik melalui pin **TRIG**, kemudian menerima pantulan melalui pin **ECHO**.

## Pin Sensor

| Sensor | TRIG | ECHO |
| ------ | ---: | ---: |
| Depan  |   30 |   31 |
| Kiri   |   32 |   33 |
| Kanan  |   34 |   35 |

Semua sensor menggunakan:

```text
VCC -> 5V Arduino
GND -> GND Arduino
```

## Wiring Sensor

![Wiring HC-SR04](images/ultrasonic_schematic.png)

## Posisi dan Sudut Sensor

Agar robot lebih mudah membaca keadaan di sekitarnya, posisi sensor sebaiknya dipasang seperti berikut:

* **Sensor depan**: lurus ke depan
* **Sensor kiri**: menyerong ke kiri
* **Sensor kanan**: menyerong ke kanan

Sudut yang disarankan:

* **Sensor depan**: **0°**
* **Sensor kiri**: sekitar **30°–45° ke kiri**
* **Sensor kanan**: sekitar **30°–45° ke kanan**

Gambaran sederhananya:

```text
                 Sensor Depan
                      0°
                      |
                      |
        30°–45° \     |     / 30°–45°
                  \   |   /
                   \  |  /
         Sensor Kiri     Sensor Kanan

```

Atau bisa dibayangkan dari atas seperti ini:

```text
                  [ Depan ]
                      0°
                      |
                      |
     [ Kiri ]  |----ROBOT----|  [ Kanan ]
             30°–45°       30°–45°
```

### Kenapa sensor kiri dan kanan dibuat menyerong?

Karena dengan posisi menyerong:

* sensor kiri lebih mudah membaca ruang di sisi kiri depan,
* sensor kanan lebih mudah membaca ruang di sisi kanan depan,
* robot lebih cepat menentukan arah belok saat ada halangan di depan.

Jika sensor kiri dan kanan dipasang lurus ke samping, kadang robot kurang cepat membaca area depan samping.

> **Saran:** untuk robot obstacle avoidance, gunakan sudut sekitar **30° sampai 45°**.
> Jika ingin lebih fokus ke samping, bisa mendekati **45°**.
> Jika ingin lebih fokus ke depan samping, bisa sekitar **30°**.

---

# 👤 1. Human Following Robot

Folder:

```text
human_following_robot/
```

Program ini membuat robot mengikuti orang atau objek yang berada di depannya.

Mode ini hanya menggunakan **1 sensor HC-SR04 bagian depan**.

```text
TRIG = 30
ECHO = 31
```

## Cara Kerja

Robot membaca jarak objek di depannya.

```text
Objek terlalu jauh
       ↓
    Robot maju

Objek di jarak ideal
       ↓
    Robot berhenti

Objek terlalu dekat
       ↓
   Robot mundur
```

## Jarak Robot

| Jarak Objek | Gerakan                        |
| ----------- | ------------------------------ |
| > 150 cm    | Stop / target tidak terdeteksi |
| 101–150 cm  | Maju cepat                     |
| 71–100 cm   | Maju sedang                    |
| 59–70 cm    | Maju pelan                     |
| 42–58 cm    | Stop / jarak ideal             |
| 30–41 cm    | Mundur pelan                   |
| < 30 cm     | Mundur cepat                   |

Jarak ideal:

```text
42 - 58 cm
```

Jadi robot akan berusaha menjaga jarak sekitar **50 cm** dari objek di depannya.

> Mode ini sederhana karena robot hanya mengetahui jarak objek di depan. Robot belum dapat mengetahui apakah orang bergerak ke kiri atau ke kanan.

---

# 🚧 2. Obstacle Avoidance Robot

Folder:

```text
obstacle_avoidance_robot/
```

Program ini membuat robot berjalan otomatis sambil menghindari benda atau halangan.

Mode ini menggunakan:

* Sensor depan
* Sensor kiri
* Sensor kanan

## Cara Kerja

Jika tidak ada halangan di depan:

```text
DEPAN AMAN
    ↓
   MAJU
```

Jika terdapat halangan:

```text
Ada halangan di depan
        ↓
   Robot berhenti
        ↓
 Baca kiri dan kanan
        ↓
 Pilih jalan yang aman
```

Jika kiri lebih kosong:

```text
BELOK KIRI
```

Jika kanan lebih kosong:

```text
BELOK KANAN
```

Jika semua sisi tertutup:

```text
MUNDUR
   ↓
BELOK KANAN
```

## Parameter

```cpp
SPEED_MAJU   = 100;
SPEED_BELOK  = 110;
SPEED_MUNDUR = 90;

JARAK_AMAN = 25;
```

Artinya robot mulai menganggap ada halangan jika jarak depan sekitar:

```text
25 cm atau kurang
```

---

# 🧱 3. PID Wall Follower

Folder:

```text
pid_wall_follower/
```

Wall Follower adalah robot yang bergerak dengan mengikuti sisi dinding.

Program ini mengikuti:

```text
DINDING KIRI
```

Robot mencoba menjaga jarak:

```text
15 cm
```

dari dinding sebelah kiri.

---

## Apa Itu PID?

PID adalah metode kontrol yang digunakan untuk membuat gerakan robot lebih stabil.

PID terdiri dari:

```text
P = Proportional
I = Integral
D = Derivative
```

Pada robot ini, PID membandingkan:

```text
Jarak Sensor Kiri
        ↓
      dengan
        ↓
Target Jarak 15 cm
```

Selisih tersebut disebut **error**.

Contoh:

```text
Target = 15 cm
Sensor = 20 cm

Error = 20 - 15
Error = 5 cm
```

Robot kemudian mengubah kecepatan motor kanan dan kiri agar kembali mendekati jarak 15 cm.

---

## Nilai PID

Nilai awal yang digunakan:

```cpp
Kp = 8.0;
Ki = 0.05;
Kd = 3.0;
```

Nilai tersebut masih dapat diubah saat melakukan pengujian robot.

---

## Adaptive Speed

Wall follower ini juga menggunakan **Adaptive Speed**.

Artinya kecepatan robot tidak selalu sama.

```text
Error kecil
    ↓
Robot bisa bergerak lebih cepat

Error besar
    ↓
Robot memperlambat
```

Kecepatan:

```cpp
SPEED_MIN = 90;
SPEED_MAX = 190;
```

Robot juga mulai memperlambat ketika terdapat benda di depan dengan jarak sekitar:

```text
45 cm
```

Jika benda sudah sangat dekat:

```text
20 cm atau kurang
```

robot akan menjalankan proses menghindari obstacle.

---

# 🧪 4. Robot Test Code

Folder:

```text
robot_test_code/
```

Program ini digunakan untuk mengecek apakah hardware robot bekerja dengan benar.

Sebaiknya program ini dijalankan **sebelum mencoba program robot lainnya**.

## Urutan Pengujian

Robot akan melakukan:

```text
MAJU
  ↓
STOP
  ↓
MUNDUR
  ↓
STOP
  ↓
BELOK KIRI
  ↓
STOP
  ↓
BELOK KANAN
  ↓
STOP
```

Setiap gerakan berjalan sekitar **2 detik**.

Program juga membaca ketiga sensor ultrasonik.

---

# 💻 Serial Monitor

Program menggunakan:

```cpp
Serial.begin(9600);
```

Jadi gunakan:

```text
Baud Rate : 9600
```

Contoh hasil pembacaan sensor:

```text
Depan: 40 cm | Kiri: 20 cm | Kanan: 35 cm
```

Pada program PID, Serial Monitor juga dapat menampilkan:

```text
Jarak Depan
Jarak Kiri
Error PID
Output PID
Speed Robot
```

Serial Monitor sangat membantu ketika melakukan pengecekan atau mencari masalah pada robot.

---

# 🚀 Cara Menggunakan

## 1. Hubungkan Arduino

Hubungkan Arduino Mega ke laptop menggunakan kabel USB.

---

## 2. Buka Arduino IDE

Pilih board:

```text
Tools
  ↓
Board
  ↓
Arduino Mega or Mega 2560
```

Kemudian pilih COM Port Arduino.

---

## 3. Test Robot

Upload program:

```text
robot_test_code/
```

Pastikan:

* Robot dapat maju
* Robot dapat mundur
* Robot dapat belok kiri
* Robot dapat belok kanan
* Sensor depan dapat membaca
* Sensor kiri dapat membaca
* Sensor kanan dapat membaca

---

## 4. Pilih Mode Robot

### Mengikuti orang atau objek

```text
human_following_robot/
```

### Menghindari halangan

```text
obstacle_avoidance_robot/
```

### Mengikuti dinding

```text
pid_wall_follower/
```

Setelah memilih program, klik:

```text
Upload
```

---

# 🔋 Power Supply

Motor sebaiknya tidak mengambil daya langsung dari Arduino.

Alur daya motor:

```text
BATTERY
   ↓
 L298N
   ↓
 MOTOR
```

Arduino digunakan sebagai kontrol:

```text
ARDUINO
   ↓
 L298N
   ↓
 MOTOR
```

Pastikan GND Arduino dan L298N terhubung:

```text
GND Arduino ---- GND L298N
```

Hubungan ini disebut **Common Ground**.

---

# ⚠️ Troubleshooting

## Motor tidak bergerak

Periksa:

* Kabel motor
* Sambungan L298N
* Tegangan baterai
* Pin ENA dan ENB
* Ground Arduino dan L298N

---

## Robot maju tetapi arah motor terbalik

Tukar kabel motor:

```text
Motor (+) ↔ Motor (-)
```

atau ubah logika pin IN pada program.

---

## Sensor selalu membaca jarak yang salah

Periksa:

* VCC
* GND
* TRIG
* ECHO
* Posisi sensor

Pastikan tidak ada benda yang terlalu dekat dengan sensor.

---

## Robot Wall Follower zig-zag

Nilai PID kemungkinan perlu disesuaikan.

Parameter yang dapat diubah:

```cpp
Kp
Ki
Kd
```

Lakukan perubahan sedikit demi sedikit, kemudian uji kembali robot.

---

# 📝 Parameter yang Bisa Dipelajari

Beberapa parameter yang dapat dicoba untuk eksperimen:

```text
Kecepatan Motor
Jarak Aman
Jarak Target
Kp
Ki
Kd
```

Contohnya:

* Ubah jarak aman obstacle dari 25 cm menjadi 30 cm
* Ubah target wall follower dari 15 cm menjadi 20 cm
* Ubah kecepatan motor
* Bandingkan gerakan robot dengan nilai PID yang berbeda

Dengan cara ini, project dapat digunakan untuk belajar melalui percobaan langsung.

---

# 📚 Materi yang Bisa Dipelajari

Dari project ini siswa dapat memahami:

```text
Arduino
   ↓
Input Sensor
   ↓
Pengolahan Data
   ↓
Keputusan Program
   ↓
Output Motor
```

Contohnya:

```text
HC-SR04 membaca jarak
        ↓
Arduino memproses data
        ↓
Program menentukan gerakan
        ↓
L298N mengontrol motor
        ↓
Robot bergerak
```

---
