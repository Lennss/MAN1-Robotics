// Robot Wall Follower PID + Adaptive Speed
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

// Jarak target dari dinding kiri
const float SETPOINT = 15.0;

// Konstanta PID
float Kp = 8.0;
float Ki = 0.05;
float Kd = 3.0;

// Kecepatan robot
const int SPEED_MIN = 90;
const int SPEED_MAX = 190;
const int SPEED_BELOK = 140;
const int SPEED_MUNDUR = 120;

// Jarak obstacle
const int OBSTACLE_STOP = 20;
const int OBSTACLE_SLOW = 45;

// Konfigurasi ultrasonic
const long TIMEOUT_ULTRASONIC = 25000;
const int JARAK_MAX = 250;

// Variabel sensor
long jarakDepan = 0;
long jarakKiri = 0;
long jarakKanan = 0;

// Filter sensor kiri
float jarakKiriFilter = 15.0;
const float ALPHA = 0.55;

// Variabel PID
float error = 0;
float previousError = 0;
float integral = 0;
float derivative = 0;
float pidOutput = 0;

unsigned long previousPIDTime = 0;

// Serial Monitor
unsigned long lastDebug = 0;
const unsigned long DEBUG_INTERVAL = 300;


// Menyiapkan motor, sensor, dan Serial Monitor
void setup() {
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

  Serial.begin(9600);

  stopMotor();

  Serial.println("Robot Wall Follower PID");
  Serial.println("Adaptive Speed");
  Serial.println("Robot siap...");

  delay(1000);

  resetPID();
}


// Menjalankan pembacaan sensor dan kontrol robot
void loop() {
  jarakDepan = bacaJarak(TRIG_DEPAN, ECHO_DEPAN);

  delay(8);

  long kiriBaru = bacaJarak(TRIG_KIRI, ECHO_KIRI);

  // Batasi input PID agar pembacaan ekstrem tidak mengganggu
  kiriBaru = constrain(kiriBaru, 2, 60);

  // Filter pembacaan sensor kiri
  jarakKiriFilter =
    (ALPHA * kiriBaru) +
    ((1.0 - ALPHA) * jarakKiriFilter);

  jarakKiri = (long)jarakKiriFilter;

  // Jika ada obstacle depan
  if (jarakDepan <= OBSTACLE_STOP) {
    hindariObstacle();
    resetPID();
  }

  // Kondisi normal wall follower
  else {
    hitungPID();
    kontrolMotorPID();
  }

  if (millis() - lastDebug >= DEBUG_INTERVAL) {
    tampilkanData();
    lastDebug = millis();
  }

  delay(20);
}


// Menghitung koreksi PID berdasarkan jarak dinding kiri
void hitungPID() {
  unsigned long currentTime = micros();

  float deltaTime =
    (currentTime - previousPIDTime) / 1000000.0;

  if (deltaTime <= 0 || deltaTime > 0.5) {
    deltaTime = 0.03;
  }

  error = jarakKiriFilter - SETPOINT;

  // Batasi error agar koreksi tidak terlalu ekstrem
  error = constrain(error, -20.0, 20.0);

  integral += error * deltaTime;

  // Anti-windup
  integral = constrain(
    integral,
    -100.0,
    100.0
  );

  derivative =
    (error - previousError) / deltaTime;

  pidOutput =
    (Kp * error) +
    (Ki * integral) +
    (Kd * derivative);

  // Batasi koreksi motor
  pidOutput = constrain(
    pidOutput,
    -90.0,
    90.0
  );

  previousError = error;
  previousPIDTime = currentTime;
}


// Mengatur kecepatan otomatis berdasarkan kondisi robot
int hitungKecepatanAdaptif() {
  float besarError = abs(error);

  // Semakin besar error, semakin lambat robot
  int speedMotor =
    SPEED_MAX - (besarError * 8);

  // Perlambat jika mendekati obstacle depan
  if (jarakDepan < OBSTACLE_SLOW) {
    speedMotor -=
      (OBSTACLE_SLOW - jarakDepan) * 3;
  }

  return constrain(
    speedMotor,
    SPEED_MIN,
    SPEED_MAX
  );
}


// Mengatur PWM kanan dan kiri menggunakan PID
void kontrolMotorPID() {
  int speedDasar =
    hitungKecepatanAdaptif();

  int pwmKanan =
    speedDasar + pidOutput;

  int pwmKiri =
    speedDasar - pidOutput;

  pwmKanan = constrain(
    pwmKanan,
    0,
    255
  );

  pwmKiri = constrain(
    pwmKiri,
    0,
    255
  );

  // Motor kanan maju
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, pwmKanan);

  // Motor kiri maju
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENB, pwmKiri);
}


// Menentukan arah ketika ada obstacle di depan
void hindariObstacle() {
  stopMotor();

  delay(100);

  // Sensor kanan hanya dibaca saat diperlukan
  jarakKanan =
    bacaJarak(TRIG_KANAN, ECHO_KANAN);

  delay(10);

  jarakKiri =
    bacaJarak(TRIG_KIRI, ECHO_KIRI);

  // Prioritas belok ke kanan
  if (jarakKanan > 25) {
    putarKanan(SPEED_BELOK);
    delay(450);
  }

  // Jika kanan tertutup, coba kiri
  else if (jarakKiri > 25) {
    putarKiri(SPEED_BELOK);
    delay(450);
  }

  // Jika semua arah tertutup
  else {
    mundur(SPEED_MUNDUR);
    delay(350);

    putarKanan(SPEED_BELOK);
    delay(550);
  }
}


// Membaca jarak sensor HC-SR04
long bacaJarak(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  long durasi =
    pulseIn(
      echoPin,
      HIGH,
      TIMEOUT_ULTRASONIC
    );

  if (durasi == 0) {
    return JARAK_MAX;
  }

  long jarak =
    durasi * 0.0343 / 2;

  return constrain(
    jarak,
    2,
    JARAK_MAX
  );
}


// Menggerakkan robot mundur
void mundur(int speedMotor) {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  analogWrite(ENA, speedMotor);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENB, speedMotor);
}


// Memutar robot ke kiri
void putarKiri(int speedMotor) {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, speedMotor);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENB, speedMotor);
}


// Memutar robot ke kanan
void putarKanan(int speedMotor) {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  analogWrite(ENA, speedMotor);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENB, speedMotor);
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


// Mengembalikan PID ke kondisi awal
void resetPID() {
  error = 0;
  integral = 0;
  derivative = 0;
  pidOutput = 0;

  previousError =
    jarakKiriFilter - SETPOINT;

  previousPIDTime = micros();
}


// Menampilkan sensor dan PID di Serial Monitor
void tampilkanData() {
  int speedDasar =
    hitungKecepatanAdaptif();

  Serial.print("Depan: ");
  Serial.print(jarakDepan);

  Serial.print(" cm | Kiri: ");
  Serial.print(jarakKiriFilter, 1);

  Serial.print(" cm | Error: ");
  Serial.print(error, 1);

  Serial.print(" | PID: ");
  Serial.print(pidOutput, 1);

  Serial.print(" | Speed: ");
  Serial.println(speedDasar);
}