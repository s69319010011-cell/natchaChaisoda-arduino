#define BUTTON_PIN D2
#define LED_PIN D1

bool ledState = false;

bool lastButtonState = HIGH;

bool currentButtonState;

void setup() {

  Serial.begin(115200);

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  pinMode(LED_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);

  Serial.println("Lab 3 : Toggle LED");

}

void loop() {

  currentButtonState = digitalRead(BUTTON_PIN);

  // ตรวจจับขอบขาลง Released -> Pressed

  if (lastButtonState == HIGH && currentButtonState == LOW) {

    ledState = !ledState;

    digitalWrite(LED_PIN, ledState);

    if (ledState == true) {

      Serial.println("LED ON");

    } else {

      Serial.println("LED OFF");

    }

    delay(200); // ลดการเด้งของปุ่มแบบง่าย

  }

  lastButtonState = currentButtonState;

}