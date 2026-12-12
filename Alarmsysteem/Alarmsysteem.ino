const int  LED1= 13; // red LED
const int LED2= 8;// Green LED
const int button= 7;// Red Cable
const int buzzer = 6;// short yellow cable
const int trigPin= 10;// TRIG connected to  10 white short cable
const int echoPin= 11;// Echo connected to 11 blue cable
float alarmDistance = 20.0;

int currentButtonState = HIGH;
int previousButtonState = HIGH;

bool turnedOn = LOW;
bool alarmTriggered = LOW;

long duration;
float distance;

//millis 
unsigned long previousSensorTime = 0;
unsigned long sensorInterval = 500;

unsigned long previousBlinkTime = 0;
unsigned long blinkInterval = 200;

unsigned long previousButtonTime = 0;
unsigned long buttonInterval = 50;

bool ledState = LOW;

void setup() {
  // put your setup code here, to run once:
  // LED 
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(button, INPUT_PULLUP);
  //distance sensor
  Serial.begin(115200);
  Serial.println("ARDUINO CONNECTED");
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  // Initially the alarm is turned off
  digitalWrite(LED1, LOW);
  digitalWrite(LED2, HIGH);
  // Buzzer
  pinMode(buzzer, OUTPUT);
  digitalWrite(buzzer, LOW);
  // the first status to node-red
  Serial.println("STATUS: UNARMED");
}

void loop() {

  checkSerialCommands();

  //current time
  unsigned long currentTime = millis();
  // button
  currentButtonState = digitalRead(button);
  if (currentButtonState == HIGH &&  previousButtonState == LOW && 
    currentTime - previousButtonTime >= buttonInterval){

     previousButtonTime = currentTime;

    if(turnedOn == LOW){
      
      // arm the alarm
      digitalWrite(LED1, HIGH);
      digitalWrite(LED2, LOW);
      turnedOn = HIGH;

      Serial.println("STATUS: ARMED");
    }
    else{
      // disarm alarm
      digitalWrite(LED1, LOW);
      digitalWrite(LED2, HIGH);

      turnedOn = LOW;
      alarmTriggered = LOW;
      ledState = LOW;
      noTone(buzzer);
      Serial.println("STATUS: UNARMED");
    }
  }
   previousButtonState = currentButtonState;

    // distance sensor
    if(turnedOn == HIGH && alarmTriggered == LOW) {
      
      if(currentTime - previousSensorTime >= sensorInterval){
        previousSensorTime = currentTime;

        digitalWrite(trigPin, LOW);
        delayMicroseconds(2);

        digitalWrite(trigPin, HIGH);
        delayMicroseconds(10);
        digitalWrite(trigPin, LOW);

        duration = pulseIn(echoPin, HIGH, 30000);
        distance = (duration* 0.0343)/2;

       Serial.print("DISTANCE: ");
       Serial.print(distance);
       Serial.println(" cm");

      

        if( distance < alarmDistance && distance > 0){
        alarmTriggered = HIGH;
        previousBlinkTime = currentTime;
        Serial.println("STATUS: TRIGGERED");
        
        Serial.print("CURRENT THRESHOLD: ");
        Serial.print(alarmDistance);
        Serial.println(" cm");
        }
      }
    }  
    
      
        // alarm
      if( alarmTriggered == HIGH && turnedOn == HIGH){
        if(currentTime - previousBlinkTime >= blinkInterval){
          previousBlinkTime = currentTime;

          //change ledstate
          ledState = !ledState;
          digitalWrite(LED1, ledState);

          //buzzer on and off
          if(ledState == HIGH){
            tone(buzzer, 1000);
          }
          else{
            noTone(buzzer);
          }
         }
        }

}

void checkSerialCommands() {

  if (Serial.available() > 0) {

    String command = Serial.readStringUntil('\n');
    command.trim();
    if (command.startsWith("THRESHOLD:")) {

      float newDistance =
        command.substring(10).toFloat();
      
      if(newDistance >= 1 && newDistance <= 100) {
        alarmDistance = newDistance;

        Serial.print("THRESHOLD: ");
        Serial.println(alarmDistance);
      }
    }
  }
}


