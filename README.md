Arduino Alarm System

1. Concept

This project is an interactive alarm system designed for people who want to monitor a room or a specific area. It uses an Arduino Uno, an ultrasonic distance sensor and a rotating stepper motor to scan its surroundings. The user can set a detection threshold through a Node-RED dashboard. When an object or person breaches this threshold range, the alarm is triggered, a buzzer sounds and a red LED starts blinking. The dashboard displays live distance measurements, the sensor's angle and the alarm status. It also records triggered events in an alarm history.

2. Tier

Tier: 2

3. Live Statistics

The Node-RED dashboard contains two pages, both developed using HTML, CSS and JavaScript. Each page has a different purpose: the first page gives live information about the alarm system, while the second page lets the user review previous alarm events.

Page 1: Alarm Monitoring

The first page is the main monitoring interface. It displays the current system status, which indicates whether the alarm is UNARMED, ARMED or TRIGGERED. A distance gauge, that continuously updates with the measurements from the ultrasonic sensor, letting the user see how far an object is from the sensor.

The dashboard also has an adjustable distance threshold. This lets the user decide how close an object has to be before the alarm is triggered, instead of using a fixed value in the Arduino code.

Another important feature is the radar visualisation. It shows detected objects according to the angle of the stepper motor and the distance measured by the ultrasonic sensor. Green dots represent objects outside the selected threshold, while red dots represent objects inside the threshold. This gives the user a visual overview of the surroundings and makes it easier to identify where an object has been detected.

Together, these features allow the user to monitor the system in real time, adjust the detection range and immediately recognise when something enters the monitored area.

Page 2: Alarm History

The second page has the alarm history. When the alarm is triggered, information about the event is recorded. This includes the date and time, the event, the measured distance, the selected threshold and the angle of the sensor.

The history allows the user to look back at previous alarm events and understand when an object was detected, how close it was and from which direction it was detected. This provides additional information beyond the live monitoring page.

4. How to Run It

Hardware and Software Requirements

The physical project has an Arduino Uno connected to a 28BYJ-48 stepper motor with a ULN2003 driver, an HC-SR04 ultrasonic distance sensor, a red LED, a green LED, a buzzer and a push button. The components are connected using a breadboard and jumper wires.

The software used for the project consists of the Arduino IDE, Node.js version 24 and Node-RED. The Arduino code uses the AccelStepper library to control the stepper motor. Node-RED handles the serial communication and processes the incoming sensor information. The dashboard uses HTML, CSS and JavaScript, with Node-RED Dashboard template nodes to display the information.

Arduino Connections

The stepper motor driver is connected to pins 5, 4, 3 and 2 of the Arduino Uno through its IN1, IN2, IN3 and IN4 connections. The red LED is connected to pin 13 and the green LED to pin 8. The push button uses pin 7, while the buzzer is connected to pin 6. The ultrasonic sensor uses pin 10 for TRIG and pin 11 for ECHO.

A complete wiring diagram and photographs of the physical setup can be found in the docs folder. Power is also supplied to modules that need it.

Installation and Setup

First, install the Arduino IDE and Node.js version 24. Open the Arduino IDE and install the AccelStepper library through the Library Manager. Connect the Arduino Uno to the computer using a USB cable and open the Arduino code. Select Arduino Uno under Tools → Board and choose the correct COM port under Tools → Port. On Windows, the connected Arduino can be identified through Device Manager under Ports (COM & LPT). Upload the code to the Arduino.

Next, start Node-RED and make sure that the required serial communication nodes and Node-RED Dashboard nodes are installed. The serial communication nodes are provided by the node-red-node-serialport package, while the dashboard uses node-red-dashboard.

Import the Node-RED flow from the alarm_dashboard.json file using the Import option in Node-RED. Configure the serial connection to use the same COM port as the Arduino and set the baud rate to 115200. Deploy the flow and open the dashboard in your browser.

Before activating the alarm, set the desired distance threshold on the first dashboard page. Then press the physical push button to activate the system. The stepper motor starts rotating and the ultrasonic sensor begins scanning its surroundings. If an object enters the selected detection threshold range, the alarm is triggered, the buzzer sounds and the red LED starts blinking. Press the physical push button again to deactivate the alarm and return the stepper motor to its original position.

5. Process and Reflection

Process

I started by developing the basic alarm system using an Arduino Uno, two LEDs and a push button. My first goal was to create the different alarm states and make sure that the LEDs changed according to the system status. After getting this functionality working, I added the ultrasonic distance sensor. This allowed the system to measure distance in only one fixed direction. At the end i added the stepper motor so the ultrasonic sensor can scan the surroundings.

My original idea was to create an alarm system that could detect objects within a certain distance. During development, I expanded the project by adding a rotating sensor, an interactive radar and a second dashboard page containing the alarm history. I then connected the Arduino to Node-RED through a USB serial connection so that the measurements and sensor angle could be processed and displayed on the dashboard.

One of the biggest parts of the development was creating the dashboard using HTML, CSS and JavaScript. I wanted to create a clear interface with a consistent design, including the colours and layout. I used AI as a supporting tool to help with the visual design, particularly the colour scheme and overall appearance, and then adapted the code to achieve the functionality I wanted.

Challenges and Reflection

The biggest challenge was getting the HTML, CSS and JavaScript to work together correctly. Creating the different dashboard elements and making sure they displayed the correct information required a lot of testing and debugging.

Another major problem was the delay between the Arduino, Node-RED and the dashboard. The Arduino Serial Monitor showed the measurements correctly, but the dashboard displayed them several seconds later. After investigating the problem and finding similar reports on GitHub, There I was advised to downgrade Node.js from version 26 to version 24. This resolved the delay issue and improved the communication between the Arduino, Node-RED and the dashboard.

During this project, I learned how to work with different Arduino components, control a stepper motor and measure distances using an ultrasonic sensor. I also improved my programming skills in HTML, CSS and JavaScript and gained experience with serial communication and data visualisation in Node-RED.

If I were to start this project again, I would spend more time planning the dashboard structure before writing the code. I would test the communication between the Arduino and Node-RED earlier in the development process. I would also program the different elements separately and then put it together in a more logical way and not the way i did it now. This could help identify technical problems sooner and make the development process more efficient.

Sources and Tools

I used the Arduino IDE to write and upload the Arduino code and the AccelStepper library to control the stepper motor. Node-RED was used to process the sensor measurements and connect the Arduino to the dashboard. HTML, CSS and JavaScript were used to develop the dashboard interface. I also used Tinkercad to create the wiring diagram and GitHub to store the project and research technical problems. AI was used as a supporting tool for the visual design of the dashboard and during development for debugging. I also watched youtube video's to understand the stepper motor, how to program and connect it to the breadboard.

6. Documentation

The docs folder contains the wiring diagram and photographs of the physical project. The wiring diagram was created in Tinkercad, while the photographs show the complete physical setup and a closer view of the components and their connections.
