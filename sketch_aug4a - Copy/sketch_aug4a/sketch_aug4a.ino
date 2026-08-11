#define BUTTON_PIN1 D2
#define BUTTON_PIN2 D5
#define LED_PIN D1

bool lastButton1State = HIGH;
bool lastButton2State = HIGH;


void setup() {

  Serial.begin(115200);

  pinMode(BUTTON_PIN1, INPUT_PULLUP);
  pinMode(BUTTON_PIN2, INPUT_PULLUP);

  pinMode(LED_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);

  Serial.println("System Ready: Press Button 1 to ON, Button 2 to OFF");

}

void loop() {

  int currentButton1State = digitalRead(BUTTON_PIN1);
  int currentButton2State = digitalRead(BUTTON_PIN2);


  if (lastButton1State == HIGH && currentButton1State == LOW) {
    digitalWrite(LED_PIN, HIGH);
    Serial.println("LED STATUS: ON");
    delay(50); // ป้องกันปุ่มเด้ง (Debounce)
  }
  lastButton1State = currentButton1State; // อัปเดตสถานะปุ่ม 1

  // --- ปุ่มที่ 2: กดกี่ครั้งก็ "ดับ" ซ้ำได้ ---
  if (lastButton2State == HIGH && currentButton2State == LOW) {
    digitalWrite(LED_PIN, LOW);
    Serial.println("LED STATUS: OFF");
    delay(50); // ป้องกันปุ่มเด้ง (Debounce)
  }
  lastButton2State = currentButton2State; // อัปเดตสถานะปุ่ม 2
}
