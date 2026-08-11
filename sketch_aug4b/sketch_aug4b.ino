#define BUTTON_PIN1 D2  
#define LED_PIN1 D1     
#define LED_PIN2 D5      

bool ledState = false;       
int lastButton1State = HIGH; 

void setup() {
  Serial.begin(115200);
  
  pinMode(BUTTON_PIN1, INPUT_PULLUP);
  pinMode(LED_PIN1, OUTPUT);
  pinMode(LED_PIN2, OUTPUT); 
  
  digitalWrite(LED_PIN1, LOW);
  digitalWrite(LED_PIN2, LOW);
  Serial.println("System Ready: Press Button 1 to Toggle 2 LEDs");
}

void loop() {
  // อ่านค่าสถานะปุ่มปัจจุบัน
  int currentButton1State = digitalRead(BUTTON_PIN1);

  
  if (lastButton1State == HIGH && currentButton1State == LOW) {
    ledState = !ledState; 
    
    if (ledState == true) {
      
      digitalWrite(LED_PIN1, HIGH);
      digitalWrite(LED_PIN2, HIGH);
      Serial.println("2 LEDs: ON");
    } else {
      
      digitalWrite(LED_PIN1, LOW);
      digitalWrite(LED_PIN2, LOW);
      Serial.println("2 LEDs: OFF");
    }
    
    delay(50); 
  }
  
  lastButton1State = currentButton1State; 
}