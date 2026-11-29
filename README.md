Nano OLED Pong 1.0

Hello readers who are very potentially electrical and mechanical and mechatronics engineers/engineering enthusiasts!
This is my very first ever Arduino project that I finished so I am really stoked with this and making this fully open-source!
If you are an employer or a recruiter, please have fun looking around (consider hiring)! If you are a hobbyist or enthusiast like I am today (29.11.2026) and would also like to follow my build, please do, I would definitely love that!

Okay, talk aside, here are the components I used for this project:
1 standard breadboard
1 Arduino Nano
1 SSD1306 0.96 inch OLED Display with I2C module
2 tactile 4-pin pushbuttons 6 x 6 x 4.3 mm (I personally prefer small and compact buttons)
at least 10 male-to-male jumper cables or solid core cables

This is the finished build of the project:
<img width="1442" height="517" alt="image" src="https://github.com/user-attachments/assets/858548f6-e48d-46dc-8247-97681d044d46" />
please note that for the very initial testing I didn't plug in the display (see demo videos), but the code will still run fine even when the display is plugged in.

In words:
Nano:
Nano GND -> Breadboard minus -
Nano 5V -> Breadboard plus +
Buttons:
Bridge the 2 buttons in the middle canal of the breadboard
Left button top left leg -> Nano D2
Left button top right leg -> Breadboard minus -
Right button top left leg -> Nano D3
Right button top right leg -> Breadboard minus -
OLED Display:
OLED GND -> Breadboard minus -
OLED VCC -> Breadboard plus +
OLED SCL -> Nano A5
OLED SDA -> Nano A4
