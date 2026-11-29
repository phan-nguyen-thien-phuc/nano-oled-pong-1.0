#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>

// _1_ saves RAM on the Arduino Nano
U8G2_SSD1306_128X64_NONAME_1_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);
// If your OLED Display use SH1106, comment out the line above and use this line:
// U8G2_SH1106_128X64_NONAME_1_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);

const uint8_t BTN_1 = 2;
const uint8_t BTN_2 = 3;
const uint8_t L_LED = LED_BUILTIN;

void setup() {
  pinMode(BTN_1, INPUT_PULLUP);
  pinMode(BTN_2, INPUT_PULLUP);
  pinMode(L_LED, OUTPUT);
  u8g2.begin();
}

void loop() {
  bool t1 = (digitalRead(BTN_1) == LOW);
  bool t2 = (digitalRead(BTN_2) == LOW);
  bool orActive = (t1 || t2);

  // Switching L-LED directly with OR-Logic
  digitalWrite(L_LED, orActive ? HIGH : LOW);

  // Update display
  u8g2.firstPage();
  do {
    if (orActive) {
      u8g2.setFont(u8g2_font_6x12_tf);
      u8g2.drawStr(28, 36, "Hello world");
    }
  } while (u8g2.nextPage());
}
