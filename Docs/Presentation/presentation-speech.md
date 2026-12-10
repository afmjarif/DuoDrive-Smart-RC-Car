# Presentation speech

Short speech for each slide of `DuoDrive_Smart_RC_Car_improved.pptx` (about 20 to 30 seconds each).

## Slide 1
Good morning, everyone. Today we present DuoDrive, a smart RC car built with an Arduino Uno. You can drive it from a phone, or it can drive itself and avoid obstacles. We built it for our Microprocessor, Microcontroller and Embedded Systems course.

## Slide 2
Let us start with the problem. A normal remote-control car cannot protect itself. The driver can react late or not see an obstacle, and the car crashes. Real vehicles face the same ideas on busy roads, so we asked: can a small car sense its surroundings and decide by itself?

## Slide 3
Our answer is one car with two modes. In manual mode you control it from your phone over Bluetooth: move, turn, horn and lights. In automatic mode it drives forward, and when something is in the way it stops, beeps, looks around and chooses a free direction. One button switches between the modes.

## Slide 4
This is the structure of every embedded system: sense, process, act. The sonar and the Bluetooth module sense. The Arduino processes, using a state machine. The motor driver, buzzer and LED act. One LiPo battery powers everything.

## Slide 5
These are the main parts and their jobs. The Arduino Uno is the brain. The HC-05 connects the phone. The L298N powers the two N20 motors that move the car. The HC-SR04 sonar on a servo measures distance in different directions. The LiPo battery gives power and the ball caster supports the front. We also have a buzzer as a horn and an LED as a headlight.

## Slide 6
This is the circuit. Each part connects to specific Arduino pins: D2 and D3 for Bluetooth, D5 and D9 to D13 for the motor driver, D6 for the servo, and D7 and D8 for the sonar. One detail: the HC-05 receive pin works at 3.3 volts, so we use a voltage divider. All grounds must be connected together.

## Slide 7
The sonar works like a bat. One cylinder, the transmitter, sends a sound we cannot hear. The other, the receiver, listens for the echo. The Arduino measures the time and calculates the distance: time times 0.0343, divided by two, because the sound goes and comes back. We take five readings and use the median, so one wrong reading cannot fool the car.

## Slide 8
This is the automatic logic. The car drives and checks the front. If an obstacle is closer than 30 centimetres, it stops, beeps and scans front, left and right. If there is space, it turns to the freer side. If all sides are blocked, it backs up and checks only left and right. Then it turns, or it turns 180 degrees if there is no space.

## Slide 9
These are the technologies and tools behind the project: embedded C++, PWM for motor speed, UART serial for Bluetooth, ultrasonic sensing and a state machine. We used the Arduino IDE, the Serial Monitor, a multimeter and GitHub. These are exactly the topics of our course.

## Slide 10
We had real problems. The car drifted, so we trimmed the motor speeds and are using a ball caster. The servo library disables PWM on pin 9, so we used software PWM. The sonar missed soft surfaces, so we use a median filter and treat no echo as blocked. Weak voltage made the motors slow and caused resets, so we plan a buck converter and a better driver.

## Slide 11
Now the future. Next we add two front sonars, a gyro and a buck converter. Mode three is line following with infrared sensors. Mode four is a flying mode for heavy traffic. This is a long-term vision: flying needs a different vehicle with propellers and a flight controller, and strict safety rules. We would start with research and a separate small drone.

## Slide 12
To finish: DuoDrive uses the same ideas as robot vacuums, warehouse robots, parking sensors and emergency braking. It is an educational model, not a certified product. We learned how a microcontroller senses, decides and acts, and how testing, fixing and upgrading improve a design. Thank you. We are happy to answer your questions.
