// Robot Anti Tabrak
// Arduino Mega + L298N + 3 HC-SR04

// Pin motor L298N
#define ENA 5
#define IN1 22
#define IN2 23

#define ENB 6
#define IN3 24
#define IN4 25

// Pin sensor ultrasonic
#define TRIG_DEPAN 30
#define ECHO_DEPAN 31

#define TRIG_KIRI 32
#define ECHO_KIRI 33

#define TRIG_KANAN 34
#define ECHO_KANAN 35

// Pengaturan robot
const int SPEED_MAJU = 100;
const int SPEED_BELOK = 110;
const int SPEED_MUNDUR = 90;

const int JARAK_AMAN = 25;

const long TIMEOUT_SENSOR = 25000;
const int JARAK_MAX = 300;

long jarakDepan;
long jarakKiri;
long jarakKanan;

unsigned long lastDebug = 0;


// Menyiapkan motor, sensor, dan Serial Monitor
void setup() {
  Serial.begin(9600);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(TRIG_DEPAN, OUTPUT);
  pinMode(ECHO_DEPAN, INPUT);

  pinMode(TRIG_KIRI, OUTPUT);
  pinMode(ECHO_KIRI, INPUT);

  pinMode(TRIG_KANAN, OUTPUT);
  pinMode(ECHO_KANAN, INPUT);

  stopMotor();

  Serial.println("Robot Anti Tabrak Siap");

  delay(2000);
}


// Membaca sensor dan menentukan arah robot
void loop() {
  bacaSemuaSensor();

  // Jika depan aman, robot maju
  if (jarakDepan > JARAK_AMAN) {
    maju();
  }

  // Jika depan terhalang, cari jalan lain
  else {
    stopMotor();
    delay(300);

    // Baca ulang sensor saat robot berhenti
    bacaSemuaSensor();

    // Kiri dan kanan sama-sama aman
    if (
      jarakKiri > JARAK_AMAN &&
      jarakKanan > JARAK_AMAN
    ) {

      if (jarakKiri > jarakKanan) {
        belokKiri();
        delay(600);
      }

      else {
        belokKanan();
        delay(600);
      }
    }

    // Hanya kiri yang aman
    else if (jarakKiri > JARAK_AMAN) {
      belokKiri();
      delay(600);
    }

    // Hanya kanan yang aman
    else if (jarakKanan > JARAK_AMAN) {
      belokKanan();
      delay(600);
    }

    // Semua arah tertutup
    else {
      mundur();
      delay(500);

      stopMotor();
      delay(200);

      belokKanan();
      delay(700);
    }

    stopMotor();
    delay(100);
  }

  // Menampilkan data setiap 500 ms
  if (millis() - lastDebug >= 500) {
    tampilkanSensor();
    lastDebug = millis();
  }

  delay(50);
}


// Membaca ketiga sensor ultrasonic
void bacaSemuaSensor() {
  jarakDepan = bacaJarak(TRIG_DEPAN, ECHO_DEPAN);

  delay(20);

  jarakKiri = bacaJarak(TRIG_KIRI, ECHO_KIRI);

  delay(20);

  jarakKanan = bacaJarak(TRIG_KANAN, ECHO_KANAN);
}


// Membaca jarak dari satu sensor HC-SR04
long bacaJarak(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  long durasi = pulseIn(
    echoPin,
    HIGH,
    TIMEOUT_SENSOR
  );

  if (durasi == 0) {
    return JARAK_MAX;
  }

  long jarak = durasi * 0.0343 / 2;

  return constrain(
    jarak,
    2,
    JARAK_MAX
  );
}


// Menggerakkan robot maju
void maju() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, SPEED_MAJU);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENB, SPEED_MAJU);
}


// Menggerakkan robot mundur
void mundur() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  analogWrite(ENA, SPEED_MUNDUR);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENB, SPEED_MUNDUR);
}


// Memutar robot ke kiri
void belokKiri() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, SPEED_BELOK);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENB, SPEED_BELOK);
}


// Memutar robot ke kanan
void belokKanan() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  analogWrite(ENA, SPEED_BELOK);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENB, SPEED_BELOK);
}


// Menghentikan robot
void stopMotor() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}


// Menampilkan jarak sensor ke Serial Monitor
void tampilkanSensor() {
  Serial.print("Depan: ");
  Serial.print(jarakDepan);
  Serial.print(" cm");

  Serial.print(" | Kiri: ");
  Serial.print(jarakKiri);
  Serial.print(" cm");

  Serial.print(" | Kanan: ");
  Serial.print(jarakKanan);
  Serial.println(" cm");
}