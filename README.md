FoMon (Focus Monitor)

Concept
FoMon (short for Focus Monitor, named after Pokemon because I love Pokemon) is a desk monitor I made for myself because I easily lose track of time sitting in front of my screen all day. Using an ultrasonic distance sensor and a photoresistor it checks when I am sitting at my desk and whether my desk lighting is bright enough. It shows a live focus timer on an LCD screen and changes an RGB LED from green to yellow to blinking red with a buzzer alarm when I am been sitting too long. Everything is sent over USB to a Node-RED dashboard where I can  change the limits, mute or snooze from the screen or with an IR remote and even lock my laptop if I ignore the break alarm.

Target Tier
Tier 2 (max. 20/20)

Hardware Used

- Breadboard (830 tie-points) + jumper wires (Male-to-Male & Female-to-Male DuPont)

Inputs (3):

- HC-SR04 Ultrasonic Sensor (desk presence / distance)
- Photoresistor / LDR + 10k ohm resistor (desk light level, raw 0-1023 analog)
- IR Receiver Module + IR Remote (mute / snooze / reset from my desk - extra component not used in class)

Outputs (3):

- LCD1602 Display + 10k ohm Potentiometer + 220 ohm resistor (live timer & status)
- 4-pin RGB LED + 3x 220 ohm resistors (status color indicator)
- Active Buzzer (break alarm)
