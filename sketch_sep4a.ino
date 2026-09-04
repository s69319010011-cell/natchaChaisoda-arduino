#include <Servo.h>

// =====================================================
// ระบบราวตากผ้าอัตโนมัติ
// ESP8266 + Rain Sensor + Servo
// =====================================================

// -------------------------
// กำหนดขา
// -------------------------
const int rainSensorPin = D2;
const int servoPin = D5;


// -------------------------
// มุม Servo
// -------------------------

// ราวอยู่นอกบ้าน
const int clotheslineOutAngle = 0;

// ราวเก็บเข้าบ้าน
const int clotheslineInAngle = 180;


// -------------------------
// เวลา
// -------------------------

// ต้องไม่มีฝนนานเท่าไร ก่อนนำราวออก
const unsigned long returnDelay = 5000;


// -------------------------
// ตรวจฝน
// -------------------------

// ต้องตรวจพบฝนต่อเนื่องกี่ครั้ง
const int requiredHits = 3;


// -------------------------
// Servo
// -------------------------

Servo clotheslineServo;


// -------------------------
// สถานะราว
// -------------------------

// false = ราวอยู่นอกบ้าน
// true  = ราวอยู่ในบ้าน
bool clotheslineInside = false;


// -------------------------
// ตัวแปร
// -------------------------

int hitCount = 0;

unsigned long rainStoppedTime = 0;


// =====================================================
// ฟังก์ชันตรวจสอบฝน
// =====================================================

bool isRainDetected() {

  int lowCount = 0;

  // อ่าน Sensor 5 ครั้ง
  for (int i = 0; i < 5; i++) {

    if (digitalRead(rainSensorPin) == LOW) {
      lowCount++;
    }

    delay(20);
  }

  // ถ้าอ่าน LOW อย่างน้อย 3 ครั้ง
  // ถือว่ามีฝน/ความชื้น
  return (lowCount >= 3);
}


// =====================================================
// ฟังก์ชันเก็บราวเข้าบ้าน
// =====================================================

void moveClotheslineInside() {

  if (!clotheslineInside) {

    Serial.println();
    Serial.println("================================");
    Serial.println("🌧️ ตรวจพบฝน/ความชื้น");
    Serial.println("กำลังเก็บราวเข้าบ้าน...");
    Serial.println("================================");

    clotheslineServo.write(clotheslineInAngle);

    clotheslineInside = true;

    delay(1000);
  }
}


// =====================================================
// ฟังก์ชันเลื่อนราวออก
// =====================================================

void moveClotheslineOutside() {

  if (clotheslineInside) {

    Serial.println();
    Serial.println("================================");
    Serial.println("☀️ ฝนหยุดตก");
    Serial.println("กำลังเลื่อนราวออก...");
    Serial.println("================================");

    clotheslineServo.write(clotheslineOutAngle);

    clotheslineInside = false;

    delay(1000);
  }
}


// =====================================================
// SETUP
// =====================================================

void setup() {

  Serial.begin(115200);

  // Rain Sensor
  pinMode(rainSensorPin, INPUT);


  // Servo
  clotheslineServo.attach(servoPin, 500, 2400);


  // เริ่มต้นราวอยู่นอกบ้าน
  clotheslineServo.write(clotheslineOutAngle);

  clotheslineInside = false;


  delay(1000);


  Serial.println();
  Serial.println("====================================");
  Serial.println(" ระบบราวตากผ้าอัตโนมัติ");
  Serial.println(" ESP8266 + Rain Sensor + Servo");
  Serial.println("====================================");
  Serial.println("ระบบพร้อมทำงาน...");
}


// =====================================================
// LOOP
// =====================================================

void loop() {

  bool rainDetected = isRainDetected();


  // ===================================================
  // กรณีมีฝน / มีความชื้น
  // ===================================================

  if (rainDetected) {

    // นับจำนวนครั้ง
    hitCount++;

    Serial.print("🌧️ ตรวจพบความชื้น ครั้งที่ ");
    Serial.println(hitCount);


    // รีเซ็ตเวลาฝนหยุด
    rainStoppedTime = millis();


    // ถ้าพบรัวครบ 3 ครั้ง
    if (hitCount >= requiredHits) {

      hitCount = 0;

      // เก็บราวเข้าบ้าน
      moveClotheslineInside();
    }
  }


  // ===================================================
  // กรณีไม่มีฝน
  // ===================================================

  else {

    // รีเซ็ตตัวนับ
    hitCount = 0;


    // ถ้าราวอยู่ในบ้าน
    if (clotheslineInside) {

      // ตรวจว่าฝนหยุดครบ 5 วินาทีหรือยัง
      if (millis() - rainStoppedTime >= returnDelay) {

        // เลื่อนราวออก
        moveClotheslineOutside();
      }
    }
  }


  delay(200);
}