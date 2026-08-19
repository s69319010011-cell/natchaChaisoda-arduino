#define LED_PIN1 D6  // ขาไฟ LED สีเขียว
#define LED_PIN2 D5  // ขาไฟ LED สีเหลือง
#define LED_PIN3 D2  // ขาไฟ LED สีแดง
#define buttonPin D1 // ขาปุ่มกด

int state = 1; // เปลี่ยนเป็น int และเริ่มที่ 1
bool lastButtonState = HIGH;

void setup() {
  pinMode(LED_PIN1, OUTPUT);
  pinMode(LED_PIN2, OUTPUT);
  pinMode(LED_PIN3, OUTPUT);

  pinMode(buttonPin, INPUT_PULLUP);
}

void loop() {
  int buttonState = digitalRead(buttonPin);

  // ตรวจจับการกดปุ่ม (Active LOW)
  if (buttonState == LOW && lastButtonState == HIGH) {
    state++;
    if (state > 3) { // แก้ไขเงื่อนไขตรงนี้
      state = 1;
    }
    delay(50); // Debounce ปุ่ม
  }

  lastButtonState = buttonState;

  // ควบคุม LED ตามสถานะ 1, 2, 3
  if (state == 1) { // ดวงที่ 1
    digitalWrite(LED_PIN1, HIGH);
    digitalWrite(LED_PIN2, LOW);
    digitalWrite(LED_PIN3, LOW);
  }
  else if (state == 2) { // ดวงที่ 2
    digitalWrite(LED_PIN1, LOW);
    digitalWrite(LED_PIN2, HIGH);
    digitalWrite(LED_PIN3, LOW);
  }
  else if (state == 3) { // ดวงที่ 3
    digitalWrite(LED_PIN1, LOW);
    digitalWrite(LED_PIN2, LOW);
    digitalWrite(LED_PIN3, HIGH);
  }
}