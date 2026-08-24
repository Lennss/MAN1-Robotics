// Test Otomatis 3 Sensor HC-SR04 + Motor
// Arduino Mega + L298N

// Pin motor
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

// Kecepatan motor
const int SPEED_MOTOR = 150;

long jarakDepan;
long jarakKiri;
long jarakKanan;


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

  Serial.println("TEST OTOMATIS ROBOT");
  Serial.println("Mulai dalam 3 detik...");

  delay(3000);
}


// Menjalankan pengujian sensor dan motor secara otomatis
void loop() {

  bacaSemuaSensor();

  Serial.println();
  Serial.println("TEST MAJU");
  maju();
  tampilkanSensorSelama(2000);

  stopMotor();
  Serial.println("STOP");
  delay(1000);


  Serial.println();
  Serial.println("TEST MUNDUR");
  mundur();
  tampilkanSensorSelama(2000);

  stopMotor();
  Serial.println("STOP");
  delay(1000);


  Serial.println();
  Serial.println("TEST BELOK KIRI");
  belokKiri();
  tampilkanSensorSelama(2000);

  stopMotor();
  Serial.println("STOP");
  delay(1000);


  Serial.println();
  Serial.println("TEST BELOK KANAN");
  belokKanan();
  tampilkanSensorSelama(2000);

  stopMotor();
  Serial.println("STOP");
  delay(1000);


  Serial.println();
  Serial.println("TEST SELESAI");
  Serial.println("Mengulang dalam 3 detik...");
  Serial.println();

  delay(3000);
}


// Membaca ketiga sensor HC-SR04
void bacaSemuaSensor() {
  jarakDepan = bacaJarak(TRIG_DEPAN, ECHO_DEPAN);

  delay(20);

  jarakKiri = bacaJarak(TRIG_KIRI, ECHO_KIRI);

  delay(20);

  jarakKanan = bacaJarak(TRIG_KANAN, ECHO_KANAN);
}


// Membaca jarak satu sensor HC-SR04
long bacaJarak(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  long durasi = pulseIn(echoPin, HIGH, 30000);

  if (durasi == 0) {
    return 300;
  }

  long jarak = durasi * 0.0343 / 2;

  jarak = constrain(jarak, 2, 300);

  return jarak;
}


// Menampilkan pembacaan ketiga sensor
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


// Menampilkan sensor secara berkala saat motor bergerak
void tampilkanSensorSelama(unsigned long durasiTest) {
  unsigned long mulai = millis();

  while (millis() - mulai < durasiTest) {
    bacaSemuaSensor();
    tampilkanSensor();

    delay(250);
  }
}


// Menggerakkan robot maju
void maju() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, SPEED_MOTOR);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENB, SPEED_MOTOR);
}


// Menggerakkan robot mundur
void mundur() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  analogWrite(ENA, SPEED_MOTOR);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENB, SPEED_MOTOR);
}


// Memutar robot ke kiri
void belokKiri() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, SPEED_MOTOR);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENB, SPEED_MOTOR);
}


// Memutar robot ke kanan
void belokKanan() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  analogWrite(ENA, SPEED_MOTOR);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENB, SPEED_MOTOR);
}


// Menghentikan kedua motor
void stopMotor() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}