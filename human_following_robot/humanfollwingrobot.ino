// Human Following Robot - 1 Sensor HC-SR04
// Arduino Mega + L298N

#define ENA 5
#define IN1 22
#define IN2 23

#define ENB 6
#define IN3 24
#define IN4 25

#define TRIG_DEPAN 30
#define ECHO_DEPAN 31

// Pengaturan jarak
const int BATAS_DEKAT = 42;
const int BATAS_JAUH = 58;
const int TARGET_MAX = 150;

// Pengaturan kecepatan
const int SPEED_PELAN = 110;
const int SPEED_SEDANG = 150;
const int SPEED_CEPAT = 190;

const int SPEED_MUNDUR_PELAN = 100;
const int SPEED_MUNDUR_CEPAT = 140;

long jarakDepan = 0;

// Menyiapkan pin motor, sensor, dan Serial Monitor
void setup() {
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(TRIG_DEPAN, OUTPUT);
  pinMode(ECHO_DEPAN, INPUT);

  Serial.begin(9600);

  stopMotor();

  Serial.println("Robot Follower Siap");
}

// Membaca sensor dan menentukan gerakan robot
void loop() {
  jarakDepan = bacaJarak();

  Serial.print("Jarak: ");
  Serial.print(jarakDepan);
  Serial.print(" cm | ");

  // Target tidak terdeteksi
  if (jarakDepan > TARGET_MAX) {
    stopMotor();

    Serial.println("Target Hilang - STOP");
  }

  // Target sangat jauh
  else if (jarakDepan > 100) {
    maju(SPEED_CEPAT);

    Serial.println("Maju Cepat");
  }

  // Target cukup jauh
  else if (jarakDepan > 70) {
    maju(SPEED_SEDANG);

    Serial.println("Maju Sedang");
  }

  // Target mulai mendekat
  else if (jarakDepan > BATAS_JAUH) {
    maju(SPEED_PELAN);

    Serial.println("Maju Pelan");
  }

  // Jarak ideal
  else if (
    jarakDepan >= BATAS_DEKAT &&
    jarakDepan <= BATAS_JAUH
  ) {
    stopMotor();

    Serial.println("Jarak Ideal - STOP");
  }

  // Target agak terlalu dekat
  else if (jarakDepan >= 30) {
    mundur(SPEED_MUNDUR_PELAN);

    Serial.println("Mundur Pelan");
  }

  // Target sangat dekat
  else {
    mundur(SPEED_MUNDUR_CEPAT);

    Serial.println("Mundur Cepat");
  }

  delay(50);
}

// Membaca jarak dari sensor HC-SR04
long bacaJarak() {
  digitalWrite(TRIG_DEPAN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_DEPAN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_DEPAN, LOW);

  long durasi = pulseIn(
    ECHO_DEPAN,
    HIGH,
    25000
  );

  // Jika tidak ada pantulan
  if (durasi == 0) {
    return 250;
  }

  long jarak = durasi * 0.0343 / 2;

  // Batasi pembacaan minimum
  if (jarak < 2) {
    jarak = 2;
  }

  // Batasi pembacaan maksimum
  if (jarak > 250) {
    jarak = 250;
  }

  return jarak;
}

// Menggerakkan robot maju
void maju(int speedMotor) {
  speedMotor = constrain(
    speedMotor,
    0,
    255
  );

  // Motor kanan
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, speedMotor);

  // Motor kiri
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENB, speedMotor);
}

// Menggerakkan robot mundur
void mundur(int speedMotor) {
  speedMotor = constrain(
    speedMotor,
    0,
    255
  );

  // Motor kanan
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  analogWrite(ENA, speedMotor);

  // Motor kiri
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENB, speedMotor);
}

// Menghentikan seluruh motor
void stopMotor() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}