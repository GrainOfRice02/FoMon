FoMon (Focus Monitor)

Concept
FoMon (short for Focus Monitor, named after Pokemon because I love Pokemon) is a desk monitor I made for myself because I easily lose track of time sitting in front of my screen all day. Using an ultrasonic distance sensor and a photoresistor it checks when I am sitting at my desk and whether my desk lighting is bright enough. It shows a live focus timer on an LCD screen and changes an RGB LED from green to yellow to blinking red with a buzzer alarm when I am been sitting too long. Everything is sent over USB to a Node-RED dashboard where I can  change the limits, mute or snooze from the screen or with an IR remote and even lock my laptop if I ignore the break alarm.

Target Tier
Tier 2 (max. 20/20)

Hardware Used

- Breadboard (830 tie-points) + jumper wires (Male-to-Male & Female-to-Male DuPont)

Inputs (3):

- HC-SR04 Ultrasonic Sensor (desk presence / distance)
- Photoresistor  LDR + 10k ohm resistor (desk light level, raw 0-1023 analog)
- IR Receiver Module + IR Remote (mute / snooze / reset)

Outputs (3):

- LCD1602 Display + 10k ohm Potentiometer + 220 ohm resistor (live timer & status)
- 4-pin RGB LED + 3x 220 ohm resistors (status color indicator)
- Active Buzzer (break alarm)

---

LOG

Adding the LCD, RGB LED, buzzer and focus timer
Now that I know my ultrasonic sensor and photoresistor actually work and print values in the Serial Monitor the next step is adding the outputs (LCD1602, RGB LED and active buzzer) and building the actual focus timer ( FoMon). I want to test all of these together first before adding the IR remote and Node-RED because wiring everything at once gets confusing fast and it is easier to spot mistakes if I build it step by step.

I used millis() instead of delay() for the timers so the Arduino can read the sensors count the seconds blink the LED, buzzer and update the LCD screen at the same time without freezing. I set maxTime to 60 seconds for now just so I can test the green to yellow to blinking red alarm quickly without having to sit at my desk for an hour.

From where i got the Ideas and also what the notebook guide told me to maybe use or watch for the project:

- Arduino LiquidCrystal docs (how to wire and print to the 16x2 LCD): https://docs.arduino.cc/learn/electronics/lcd-displays/
- LCD1602 Display Wiring: https://www.youtube.com/watch?v=XkAUKbliHWY
- LCD Setup: https://www.youtube.com/watch?v=_6_F6B0rd6M
- HC-SR04 Ultrasonic Sensor : https://www.youtube.com/watch?v=M-UKXCUI0rE and https://www.youtube.com/watch?v=2hwrDSVHQ-E
- RGB LED : https://www.youtube.com/watch?v=qH9JqAYc2_g
- Pomodoro Timer and Alarm: https://projecthub.arduino.cc/subhan_khan/pomodoro-timer-and-alarm-b009a9

---

Arduino rig & full code done
I just completed the Arduino rig and the code for almost everything, including the IR remote controls. I already added the two-way serial code for Node-RED (I think so) in the Arduino code, so now I only have to do the Node-RED flow, build the dashboard look, and figure out how I will set this rig up so it can be fully tested.

Added photos of the full rig and the Tinkercad screenshot in the docs folder (plus a quick note about the wiring).

---

Working on Node-RED & fixing wiring
I am currently working on Node-RED and trying to get the data from the Arduino to show up on the dashboard. I ran into some problems with the wiring so I am trying to fix that while testing the flow.

Replaced the old saved webpage with the proper exported flows.json file in the node-red folder.

---

Almost done with Node-RED & cleaner rig update
I have almost finished the Node-RED flow though some of the data changes I added don't really work yet so I am still working on fixing them. In the next commit i will also fix the LED for focus mode so it actually turns green instead of staying red.

I added a new photo of my rig now that it is a little cleaner and i might add a small wall for the LDR so the LED light doesn't influence the light sensor data.

---

Final Node-RED dashboard done
I finally finished the Node-RED flow and dashboard. There is still a bit of a delay on the dashboard which is not very nice. I had to change the baud rate to try to make the delay better and I also changed some things in the Arduino code but it didn't really work. Everything works though and I don't have the time left to fix that so I am letting this be the final version.

---

Final Self Assessment
This project had its fun and bad moments. I think I could have done better if I started earlier but I did have to switch ideas and also got very badly sick. In the end I got it done. It was cool to make the Arduino rig and see the separate parts and sensors work. I had a lot of help from YouTube and forums and my notebook assistant and even after the project review tomorrow I will try to upgrade it and make it better.
