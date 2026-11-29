#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>
#include <math.h>

// _1_ saves RAM on the Arduino Nano
U8G2_SSD1306_128X64_NONAME_1_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);
// If using SH1106, comment out the line above and uncomment this one:
// U8G2_SH1106_128X64_NONAME_1_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);

const uint8_t BTN_LEFT  = 2;
const uint8_t BTN_RIGHT = 3;

float ballX, ballY, prevBallY, vx, vy;
const float ballSpeed = 2.0;      // You can change ball speed based on your liking

float paddleX;
const float paddleW = 20.0;       // Same for the paddle width
const float paddleY = 59.0;       // I would recommend keeping the paddle at this height
const float paddleSpeed = 2.0;    // But you can change paddle speed based on your liking

int score = 0;
bool gameOver = false;

void resetGame() {
  ballX = 64.0;
  ballY = 18.0;
  prevBallY = 18.0;

  // Slight initial angle so it doesn't go straight vertical
  float startAngle = 0.35; // radians (~20 deg)
  vx = sin(startAngle) * ballSpeed;
  vy = cos(startAngle) * ballSpeed;

  paddleX = (128.0 - paddleW) * 0.5;
  score = 0;
  gameOver = false;
}

void setup() {
  pinMode(BTN_LEFT, INPUT_PULLUP);
  pinMode(BTN_RIGHT, INPUT_PULLUP);
  u8g2.begin();
  resetGame();
}

void loop() {
  bool left  = (digitalRead(BTN_LEFT) == LOW);
  bool right = (digitalRead(BTN_RIGHT) == LOW);

  if (!gameOver) {
    if (left) {
      paddleX -= paddleSpeed;
      if (paddleX < 2.0) paddleX = 2.0;
    }
    if (right) {
      paddleX += paddleSpeed;
      if (paddleX > 126.0 - paddleW) paddleX = 126.0 - paddleW;
    }

    prevBallY = ballY;
    ballX += vx;
    ballY += vy;

    // Left, right, and top walls
    if (ballX <= 2.0) {
      ballX = 2.0;
      vx = fabs(vx);
    } else if (ballX >= 125.0) {
      ballX = 125.0;
      vx = -fabs(vx);
    }

    if (ballY <= 12.0) {
      ballY = 12.0;
      vy = fabs(vy);
    }

    // Paddle collision (checks crossing paddle top to prevent phasing through)
    float hitTop = paddleY - 2.0;
    if (vy > 0.0 && prevBallY <= hitTop + 1.5 && ballY >= hitTop &&
        ballX >= paddleX - 2.0 && ballX <= paddleX + paddleW + 2.0) {
      float center = paddleX + (paddleW * 0.5);
      float hitPos = (ballX - center) / (paddleW * 0.5); // -1.0 (left) to +1.0 (right)
      if (hitPos < -1.0) hitPos = -1.0;
      if (hitPos > 1.0)  hitPos = 1.0;

      float maxAngle = 1.05; // ~60 deg max deflection
      float angle = hitPos * maxAngle;

      vx = sin(angle) * ballSpeed;
      vy = -cos(angle) * ballSpeed;
      ballY = hitTop - 0.5;
      score++;
    }

    if (ballY > 64.0) {
      gameOver = true;
    }
  } else {
    if (left && right) {
      resetGame();
    }
  }

  u8g2.firstPage();
  do {
    u8g2.setFont(u8g2_font_5x8_tf);
    u8g2.setCursor(2, 8);
    u8g2.print("Score: ");
    u8g2.print(score);
    u8g2.drawHLine(0, 10, 128);

    u8g2.drawBox((int)paddleX, (int)paddleY, (int)paddleW, 4);
    u8g2.drawDisc((int)ballX, (int)ballY, 2);

    if (gameOver) {
      u8g2.setFont(u8g2_font_6x12_tf);
      u8g2.drawStr(32, 32, "GAME OVER");
      u8g2.setFont(u8g2_font_5x8_tf);
      u8g2.drawStr(14, 46, "Both buttons = Retry");
    }
  } while (u8g2.nextPage());

  delay(15);
}
