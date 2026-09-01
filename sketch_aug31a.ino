const int pingPin = 5; //D1
int inPin = 4; //D2
int led = 16; //D0
void setup() {
 pinMode(led, OUTPUT);
 digitalWrite(led, LOW);
Serial.begin(9600);
}
void loop()
{
long duration, cm;
pinMode(pingPin, OUTPUT);
digitalWrite(pingPin, LOW);
delayMicroseconds(2);
digitalWrite(pingPin, HIGH);
delayMicroseconds(5);
digitalWrite(pingPin, LOW);
pinMode(inPin, INPUT);
duration = pulseIn(inPin, HIGH);
cm = microsecondsToCentimeters(duration);
Serial.print(cm);
Serial.print("cm");
Serial.println();
if (cm < 10) {
   digitalWrite(led, HIGH);
 }
 else {
   digitalWrite(led, LOW);
 }
delay(100);


}
long microsecondsToCentimeters(long microseconds)
{
return microseconds / 29 / 2;
}

