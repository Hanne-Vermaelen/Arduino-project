# Arduino-project
1. Alarmsystem
This project will be an interactive alarm system controlled by a push button. The user can activate the alarm by pressing the button once. A red LED and the display will indicate that the alarm is active. While activated, a ultrasonic distance sensor monitors the surroundings. If nothing is detected the user can deactivate the alarm by pressing the button again. However if something enters the sensor's detection range, the buzzer sounds and the red LED starts blinking to alert the user. The user can then deactivate the alarm by pressing the button. When the alarm is turned off, a green LED lights up. The system will provide both visual and sound notifications to make it easy for the user to understand the current state of the alarm
2. Tier
   Tier: 2
3. Live Statistics
   Alarm status: Indicates whether the alarm is turned ON, OFF or TRIGGERED
   Measured distance: Shows the distance measured by the distance sensor
   Detection status: Indicates whether an object has entered the sensor's detection range
4. How to run it
5. Process and reflection
   I started by making the basic alarm system using an Arduino Uno, two LED's and a push button. The first step was to create two states: an OFF state and an ARMED state. When the system is OFF, the green LED is on. When the button is pressed, the system switches to the ARMED state, the red LED turns on and the green LED turns OFF. After getting the basic functionality working, i added the ultrasonic distance sensor, that will measure the distance between the system and an object. When the alarm is armed and an object is detected within 20 cm, the system switches to TRIGGERED state. In this state, the red LED blinks and the buzzer sounds. During the development, i tested each component separately before combining everything into one system
Reflection
During this project, I learned how to work with different Arduino components and how to combine hardware with programming. I also learned more about variables, conditions and how to control the different states of a system. One of the challenges was getting the push button to work correctly. At first, the LED's did not always change states as i expected. I learned that i needed to compare the current button state with the previous button state to detect a button press correctly. 

test test tes te 