Arduino Human Following Robot

Project Description:
This project is an Arduino-based robot that follows a human using IR sensors and an ultrasonic sensor. The IR sensors detect direction (left/right), and the ultrasonic sensor measures distance to maintain a safe following range.

Features:
- Human following behavior
- Distance-based movement control
- Stops when too close
- Turns left or right based on IR sensors
- Simple and real-time operation

Components Used:
- Arduino Uno / NodeMCU
- L293D Motor Driver
- DC Motors
- Ultrasonic Sensor (HC-SR04)
- IR Sensors
- Robot chassis and wheels
- Battery

Pin Configuration:
IN1 - D7
IN2 - D8
IN3 - D5
IN4 - D6
TRIG - D3
ECHO - D4
IR Left - D1
IR Right - D2

Working:
The robot reads IR sensors to detect object direction and uses the ultrasonic sensor to measure distance. If the object is too close, the robot stops. If the object is within a safe range, the robot moves forward. If the IR sensors detect direction, the robot turns accordingly.

How to Run:
1. Connect all components properly
2. Open Arduino IDE
3. Upload the .ino file
4. Power the robot
5. The robot will start following

Author:
Parv Agrawal