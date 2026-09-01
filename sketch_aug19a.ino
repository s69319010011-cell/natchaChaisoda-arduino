#define SENSOR_PIN D2

#define BUZZER_PIN D1

void setup() {

Serial.begin(115200);

pinMode(SENSOR_PIN, INPUT);

pinMode(BUZZER_PIN, OUTPUT);

digitalWrite(BUZZER_PIN, LOW);

}

void loop() {

int sensorState = digitalRead(SENSOR_PIN);

Serial.println(sensorState);

if (sensorState == LOW) {

digitalWrite(BUZZER_PIN, HIGH);

} else {

digitalWrite(BUZZER_PIN, LOW);

}

delay(100);

}