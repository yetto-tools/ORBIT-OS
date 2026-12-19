// ORBIT OS 2.0 - FLAPPY BIRD
#include "orbit.h"
#include "games.h"

// =====================================================
// FLAPPY BIRD
// =====================================================

float birdY;
float birdVelocity;

int pipeX[2];
int pipeGap[2];

unsigned long flappyTimer;

void resetPipe(int i) {
  pipeGap[i] = random(26, 44);
  pipeX[i] = 125;
}

void initFlappy() {
  birdY = 37;
  birdVelocity = 0;

  pipeX[0] = 90;
  pipeX[1] = 155;

  pipeGap[0] = 34;
  pipeGap[1] = 40;

  flappyTimer = millis();
}

void updateFlappy() {
  if (pressed(4)) {
    birdVelocity = -1.55;
  }

  if (millis() - flappyTimer < 20) return;
  flappyTimer = millis();

  birdVelocity += 0.16;
  birdY += birdVelocity;

  if (birdY < 14 || birdY > 60) {
    finishGame();
    return;
  }

  for (int i = 0; i < 2; i++) {
    pipeX[i] -= 1.8;

    if (pipeX[i] < -6) {
      resetPipe(i);
      gameScore++;
      soundPoint();
    }

    bool horizontal =
      24 + 3 > pipeX[i] &&
      24 - 3 < pipeX[i] + 6;

    if (horizontal) {
      if (birdY - 3 < pipeGap[i] - 10 ||
          birdY + 3 > pipeGap[i] + 10) {
        finishGame();
        return;
      }
    }
  }
}

void drawFlappy() {
  drawGameFrame();

  for (int i = 0; i < 2; i++) {
    display.fillRect(
      pipeX[i],
      14,
      6,
      max(0, pipeGap[i] - 24),
      SH110X_WHITE
    );

    display.fillRect(
      pipeX[i],
      pipeGap[i] + 10,
      6,
      max(0, 62 - pipeGap[i] - 10),
      SH110X_WHITE
    );
  }

  display.fillCircle(24, birdY, 3, SH110X_WHITE);

  display.display();
}
