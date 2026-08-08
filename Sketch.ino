/*
  تحكم بـ 4 محركات DC (2 يسار + 2 يمين) عبر شريحتين L293D
  + محرك سرفو + حساس ألتراسونيك لتفادي العوائق

  ملاحظة توصيل مهمة:
  الشريحتان تتشاركان نفس أطراف التحكم (IN1-IN4 و EN):
  - IN1/IN2 (D7/D8) + EN1,2 (D5)  -> يتحكمان بالمحركات اليسرى (Motor1 و Motor3)
  - IN3/IN4 (D9/D10) + EN3,4 (D6) -> يتحكمان بالمحركات اليمنى (Motor2 و Motor4)
  هذا يجعل كل المحركات اليسرى تتحرك معاً، وكل المحركات اليمنى تتحرك معاً
  (تصميم Tank Drive قياسي لعربة 4 عجلات)
*/

#include <Servo.h>

// ---------------- أطراف التحكم (مشتركة بين الشريحتين) ----------------
const int EN_LEFT   = 5;   // EN1,2 على الشريحتين -> سرعة المحركات اليسرى
const int EN_RIGHT  = 6;   // EN3,4 على الشريحتين -> سرعة المحركات اليمنى

const int IN1 = 7;   // اتجاه المحركات اليسرى (طرف أ)
const int IN2 = 8;   // اتجاه المحركات اليسرى (طرف ب)
const int IN3 = 9;   // اتجاه المحركات اليمنى (طرف أ)
const int IN4 = 10;  // اتجاه المحركات اليمنى (طرف ب)

// ---------------- السرفو والحساس ----------------
const int SERVO_PIN = A0;
const int TRIG_PIN  = A1;
const int ECHO_PIN  = A2;

Servo scannerServo;

const int MOTOR_SPEED = 200;   // سرعة المحركات (0-255)
const int OBSTACLE_CM = 10;    // مسافة التوقف بالسنتيمتر

// =========================================================
//                  دوال التحكم بالمحركات
// =========================================================
void stopAll() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  analogWrite(EN_LEFT, 0);
  analogWrite(EN_RIGHT, 0);
}

void moveForward(int speed) {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);   // يسار للأمام
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);   // يمين للأمام
  analogWrite(EN_LEFT, speed);
  analogWrite(EN_RIGHT, speed);
}

void moveBackward(int speed) {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);   // يسار للخلف
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);   // يمين للخلف
  analogWrite(EN_LEFT, speed);
  analogWrite(EN_RIGHT, speed);
}

// الدوران يمين: اليسار للأمام - اليمين للخلف
void turnRight(int speed) {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
  analogWrite(EN_LEFT, speed);
  analogWrite(EN_RIGHT, speed);
}

// الدوران يسار: اليمين للأمام - اليسار للخلف
void turnLeft(int speed) {
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  analogWrite(EN_LEFT, speed);
  analogWrite(EN_RIGHT, speed);
}

// =========================================================
//                  الحساس فوق الصوتي
// =========================================================
long getDistanceCM() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return 999;

  long distance = duration * 0.0343 / 2;
  return distance;
}

void handleObstacle() {
  stopAll();
  Serial.println("!! عائق تم رصده - إيقاف فوري !!");

  scannerServo.write(30);
  delay(400);
  long distRight = getDistanceCM();

  scannerServo.write(150);
  delay(400);
  long distLeft = getDistanceCM();

  scannerServo.write(90);
  delay(300);

  if (distLeft > distRight) {
    Serial.println("تغيير الاتجاه نحو اليسار");
    turnLeft(MOTOR_SPEED);
  } else {
    Serial.println("تغيير الاتجاه نحو اليمين");
    turnRight(MOTOR_SPEED);
  }
  delay(600);
  stopAll();
}

// =========================================================
void runActionFor(void (*action)(int), unsigned long durationMs, int speed) {
  unsigned long start = millis();
  while (millis() - start < durationMs) {
    long distance = getDistanceCM();
    if (distance <= OBSTACLE_CM) {
      handleObstacle();
      action(speed);
    } else {
      action(speed);
    }
    delay(50);
  }
  stopAll();
}

void alternateTurnsFor(unsigned long totalDurationMs, unsigned long stepMs, int speed) {
  unsigned long start = millis();
  bool goRight = true;
  while (millis() - start < totalDurationMs) {
    unsigned long stepStart = millis();
    while (millis() - stepStart < stepMs) {
      long distance = getDistanceCM();
      if (distance <= OBSTACLE_CM) {
        handleObstacle();
      } else {
        if (goRight) turnRight(speed);
        else turnLeft(speed);
      }
      delay(50);
    }
    goRight = !goRight;
  }
  stopAll();
}

// =========================================================
void setup() {
  Serial.begin(9600);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(EN_LEFT, OUTPUT);
  pinMode(EN_RIGHT, OUTPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  scannerServo.attach(SERVO_PIN);
  scannerServo.write(90);

  stopAll();
  Serial.println("بدء تشغيل النظام...");
}

// =========================================================
void loop() {
  Serial.println("=== الحركة للأمام (30 ثانية) ===");
  runActionFor(moveForward, 30000, MOTOR_SPEED);
  delay(500);

  Serial.println("=== الحركة للخلف (60 ثانية) ===");
  runActionFor(moveBackward, 60000, MOTOR_SPEED);
  delay(500);

  Serial.println("=== الانعطاف يمين/يسار بالتناوب (60 ثانية) ===");
  alternateTurnsFor(60000, 5000, MOTOR_SPEED);
  delay(500);

  Serial.println("=== انتهى التتابع الحركي الكامل ===");
  stopAll();
  while (true) { delay(1000); }
}
