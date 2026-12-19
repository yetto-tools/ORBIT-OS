// ORBIT OS 2.0 - SNAKE
#include "orbit.h"
#include "games.h"

// =====================================================
// SNAKE
// =====================================================

#define SNAKE_W 30
#define SNAKE_H 11

int snakeX[330];
int snakeY[330];
int snakeLength;

int snakeDX;
int snakeDY;

int foodX;
int foodY;

unsigned long snakeTimer;

void spawnFood() {
  foodX = random(0, SNAKE_W);
  foodY = random(0, SNAKE_H);
}

void initSnake() {
  snakeLength = 3;

  snakeX[0] = 15;
  snakeY[0] = 5;

  snakeX[1] = 14;
  snakeY[1] = 5;

  snakeX[2] = 13;
  snakeY[2] = 5;

  snakeDX = 1;
  snakeDY = 0;

  spawnFood();
  snakeTimer = millis();
}

void updateSnake() {
  if (repeatPressed(0) && snakeDY != 1) {
    snakeDX = 0;
    snakeDY = -1;
  }

  if (repeatPressed(2) && snakeDY != -1) {
    snakeDX = 0;
    snakeDY = 1;
  }

  if (repeatPressed(1) && snakeDX != 1) {
    snakeDX = -1;
    snakeDY = 0;
  }

  if (repeatPressed(3) && snakeDX != -1) {
    snakeDX = 1;
    snakeDY = 0;
  }

  if (millis() - snakeTimer < 125) return;
  snakeTimer = millis();

  int nx = snakeX[0] + snakeDX;
  int ny = snakeY[0] + snakeDY;

  if (nx < 0 || nx >= SNAKE_W || ny < 0 || ny >= SNAKE_H) {
    finishGame();
    return;
  }

  for (int i = 0; i < snakeLength; i++) {
    if (snakeX[i] == nx && snakeY[i] == ny) {
      finishGame();
      return;
    }
  }

  for (int i = snakeLength; i > 0; i--) {
    snakeX[i] = snakeX[i - 1];
    snakeY[i] = snakeY[i - 1];
  }

  snakeX[0] = nx;
  snakeY[0] = ny;

  if (nx == foodX && ny == foodY) {
    if (snakeLength < 329) snakeLength++;
    gameScore += 10;
    soundPoint();
    spawnFood();
  }
}

void drawSnake() {
  drawGameFrame();

  display.fillRect(2 + foodX * 4, 15 + foodY * 4, 3, 3, SH110X_WHITE);

  for (int i = 0; i < snakeLength; i++) {
    display.fillRect(
      2 + snakeX[i] * 4,
      15 + snakeY[i] * 4,
      3, 3,
      SH110X_WHITE
    );
  }

  display.display();
}
