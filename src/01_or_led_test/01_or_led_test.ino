const uint8_t BTN_1 = 2;
const uint8_t BTN_2 = 3;
const uint8_t L_LED = LED_BUILTIN;

void setup() {
  pinMode(BTN_1, INPUT_PULLUP);
  pinMode(BTN_2, INPUT_PULLUP);
  pinMode(L_LED, OUTPUT);
}

void loop() {
  bool t1Pressed = (digitalRead(BTN_1) == LOW);
  bool t2Pressed = (digitalRead(BTN_2) == LOW);

  // OR-Logic: At least one button is pressed
  if (t1Pressed || t2Pressed) {
    digitalWrite(L_LED, HIGH);
  } else {
    digitalWrite(L_LED, LOW);
  }
}
