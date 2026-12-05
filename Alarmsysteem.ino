const int  LED1= 13; // red LED
const int LED2= 8;// Green LED
const int button= 7;// Red Cable
const int buzzer = 6;
const int trigPin= 10;// TRIG connected to  10 white short cable
const int echoPin= 11;// Echo connected to 11 blue cable
int currentButtonState = HIGH;
int previousButtonState = HIGH;
bool turnedOn = LOW;
bool alarmTriggered = LOW;
long duration;
float distance;

void setup() {
  // put your setup code here, to run once:
  // LED 
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(button, INPUT_PULLUP);
  //distance sensor
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  // Initially the alarm is turned off
  digitalWrite(LED1, LOW);
  digitalWrite(LED2, HIGH);
  // Buzzer
  pinMode(buzzer, OUTPUT);
  digitalWrite(buzzer, LOW);
}

void loop() {
  // put your main code here, to run repeatedly:
  // LED
  currentButtonState = digitalRead(button);
  if (currentButtonState == HIGH &&  previousButtonState == LOW){
    if(turnedOn == LOW){
      digitalWrite(LED1, HIGH);
      digitalWrite(LED2, LOW);
      turnedOn = HIGH;
    }
    else{
      digitalWrite(LED1, LOW);
      digitalWrite(LED2, HIGH);
      turnedOn = LOW;
    }
  }
   previousButtonState = currentButtonState;

    // distance sensor
    if(turnedOn == HIGH && alarmTriggered == LOW) {
      digitalWrite(trigPin, LOW);
      delayMicroseconds(2);

      digitalWrite(trigPin, HIGH);
      delayMicroseconds(10);
      digitalWrite(trigPin, LOW);

     duration = pulseIn(echoPin, HIGH);
     distance = (duration* 0.0343)/2;

     Serial.print("Distance: ");
     Serial.print(distance);
     Serial.println(" cm");
      delay(500);

      if( distance< 20 && distance>0){
        alarmTriggered = HIGH;
      }
      delay(100);
    }

}
