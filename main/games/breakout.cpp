// ORBIT OS 2.0 - BREAKOUT
#include "orbit.h"
#include "games.h"

// =====================================================
// BREAKOUT
// =====================================================

#define BRICK_ROWS 5
#define BRICK_COLS 8

bool bricks[BRICK_ROWS][BRICK_COLS];

float breakoutBallX;
float breakoutBallY;
float breakoutDX;
float breakoutDY;

int breakoutPaddle;
int breakoutLives;
int breakoutLevel;

unsigned long breakoutTimer;

void resetBricks() {
  memset(bricks, 0, sizeof(bricks));

  int rows = min(BRICK_ROWS, 2 + breakoutLevel);

  for (int y = 0; y < rows; y++) {
    for (int x = 0; x < BRICK_COLS; x++) {
      bricks[y][x] = true;
    }
  }
}

void resetBreakoutBall() {
  breakoutBallX = 64;
  breakoutBallY = 43;

  breakoutDX = random(0, 2) ? 1.3 : -1.3;
  breakoutDY = -1.5 - breakoutLevel * 0.1;
}

void initBreakout() {
  breakoutLevel = 1;
  breakoutLives = 3;
  breakoutPaddle = 64;

  resetBricks();
  resetBreakoutBall();

  breakoutTimer = millis();
  startBreakoutCountdown();
}

void updateBreakout() {
  if (held(1)) breakoutPaddle -= 2;
  if (held(3)) breakoutPaddle += 2;

  breakoutPaddle = constrain(breakoutPaddle, 9, 119);

  if (breakoutCountdown) {
    if (millis() - breakoutCountdownStart >= COUNTDOWN_DURATION) {
      breakoutCountdown = false;
      breakoutTimer = millis();
    } else {
      return;
    }
  }

  if (millis() - breakoutTimer < 15) return;
  breakoutTimer = millis();

  breakoutBallX += breakoutDX;
  breakoutBallY += breakoutDY;

  if (breakoutBallX < 3 || breakoutBallX > 124) {
    breakoutDX *= -1;
  }

  if (breakoutBallY < 14) {
    breakoutDY = abs(breakoutDY);
  }

  if (breakoutBallY >= 54 &&
      breakoutBallY <= 59 &&
      abs(breakoutBallX - breakoutPaddle) < 12) {

    breakoutDY = -abs(breakoutDY);

    breakoutDX += (breakoutBallX - breakoutPaddle) * 0.08;
    breakoutDX = constrain(breakoutDX, -2.8, 2.8);
  }

  if (breakoutBallY > 62) {
    breakoutLives--;

    if (breakoutLives <= 0) {
      finishGame();
      return;
    }

    resetBreakoutBall();
    startBreakoutCountdown();
    return;
  }

  for (int y = 0; y < BRICK_ROWS; y++) {
    for (int x = 0; x < BRICK_COLS; x++) {
      if (!bricks[y][x]) continue;

      int bx = 5 + x * 15;
      int by = 16 + y * 5;

      if (breakoutBallX >= bx &&
          breakoutBallX <= bx + 12 &&
          breakoutBallY >= by &&
          breakoutBallY <= by + 4) {

        bricks[y][x] = false;
        breakoutDY *= -1;
        gameScore += 10;
        soundHit();
      }
    }
  }

  bool remaining = false;

  for (int y = 0; y < BRICK_ROWS; y++) {
    for (int x = 0; x < BRICK_COLS; x++) {
      if (bricks[y][x]) remaining = true;
    }
  }

  if (!remaining) {
    breakoutLevel++;
    gameScore += 100;
    soundLevelUp();

    resetBricks();
    resetBreakoutBall();
    startBreakoutCountdown();
  }
}

void drawBreakout() {
  // Links Leben, mittig Score, rechts Level.
  drawGameFrame(breakoutLevel, breakoutLives);

  for (int y = 0; y < BRICK_ROWS; y++) {
    for (int x = 0; x < BRICK_COLS; x++) {
      if (bricks[y][x]) {
        display.fillRect(5 + x * 15, 16 + y * 5, 12, 3, SH110X_WHITE);
      }
    }
  }

  display.fillRect(breakoutPaddle - 9, 57, 18, 3, SH110X_WHITE);
  display.fillCircle(breakoutBallX, breakoutBallY, 2, SH110X_WHITE);

  if (breakoutCountdown) {
    drawTransparentCountdown(breakoutCountdownStart, breakoutDX, 19);
  }

  display.display();
}
