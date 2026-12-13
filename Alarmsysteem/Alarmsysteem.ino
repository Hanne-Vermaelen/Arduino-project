#include <AccelStepper.h>
#define IN1 5
#define IN2 4
#define IN3 3
#define IN4 2

// stepper motor
AccelStepper stepper(
  AccelStepper::HALF4WIRE,
  IN1, IN3, IN2, IN4
);

const long halfTurn = 1024;

 const long positions[] = {
  0,
  halfTurn, 
  0,
  -halfTurn

};

int  targetIndex = 0;
const int  LED1= 13; // red LED
const int LED2= 8;// Green LED
const int button= 7;// Red Cable
const int buzzer = 6;// short yellow cable
const int trigPin= 10;// TRIG connected to  10 white short cable
const int echoPin= 11;// Echo connected to 11 blue cable
float alarmDistance = 20.0;

int currentButtonState = HIGH;
int previousButtonState = HIGH;
//Alarm states
bool AlarmturnedOn = LOW;
bool alarmTriggered = LOW;

long duration;
float distance;

//millis 
unsigned long currentTime = 0;
unsigned long previousSensorTime = 0;
unsigned long sensorInterval = 100;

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

  //stepper motor settings
  stepper.setMaxSpeed(800); //steps per second
  stepper.setAcceleration(500); //increase steps per second
  stepper.moveTo(positions[targetIndex]);
}

void loop() {
  //current time
  currentTime = millis();

  Dashb_command_recv();// set threshold

  // Stepper driving ==============================================================
  stepper.run();

  if(AlarmturnedOn == HIGH) {
    stepper.run();

    if (stepper.distanceToGo() == 0) {

      targetIndex++;

      if (targetIndex >= 4) {
      targetIndex = 0;
      }
      stepper.moveTo(positions[targetIndex]);
    }

  } else {
    stepper.moveTo(0);
    stepper.run();
  }
  // End Stepper Driving ==========================================================

  
  // button =======================================================================
  currentButtonState = digitalRead(button);
  if (currentButtonState == HIGH && previousButtonState == LOW && 
    currentTime - previousButtonTime >= buttonInterval){

     previousButtonTime = currentTime;

    if(AlarmturnedOn == LOW){ 
      // arm alarm
      targetIndex = 0;
      stepper.moveTo(positions[targetIndex]);
      // arm the alarm
      digitalWrite(LED1, HIGH);
      digitalWrite(LED2, LOW);
      AlarmturnedOn = HIGH;

      Serial.println("STATUS: ARMED");
    }
    else{
      // disarm alarm
      digitalWrite(LED1, LOW);
      digitalWrite(LED2, HIGH);

      AlarmturnedOn = LOW;
      alarmTriggered = LOW;
      ledState = LOW;
      noTone(buzzer);
      Serial.println("STATUS: UNARMED");
    }
  }
   previousButtonState = currentButtonState;

   // ENd button =======================================================================

    // distance sensor =================================================================
    if(AlarmturnedOn == HIGH) {
      
      if(currentTime - previousSensorTime >= sensorInterval){
        previousSensorTime = currentTime;

       MeasureDistance();

       Serial.print("DISTANCE: ");
       Serial.print(distance);
       Serial.println(" cm");
        // calculates the angle
       float angle = stepper.currentPosition() * 90.0 / halfTurn;

       Serial.print("ANGLE: ");
       Serial.println(angle);

      

        if( distance < alarmDistance && distance > 0 && alarmTriggered == LOW){
        alarmTriggered = HIGH;
        previousBlinkTime = currentTime;
        Serial.println("STATUS: TRIGGERED");
        
        Serial.print("THRESHOLD: ");
        Serial.print(alarmDistance);
        Serial.println(" cm");
        }
      }
    }  
    // End Distance Sensor =====================================================================
      
    // alarm outputs ===========================================================================
      if( alarmTriggered == HIGH && AlarmturnedOn == HIGH){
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
    // End alarm outputs ===========================================================================
}

//threshold
void Dashb_command_recv() {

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
void MeasureDistance() {

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);   // echopin low to high, count the time 

  distance = (duration* 0.0343)/2;

}



