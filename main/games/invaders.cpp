// ORBIT OS 2.0 - SPACE INVADERS
#include "orbit.h"
#include "games.h"

// =====================================================
// SPACE INVADERS - LEVEL SYSTEM
// =====================================================

#define INVADER_ROWS 4
#define INVADER_COLS 5

bool invaders[INVADER_ROWS][INVADER_COLS];

float invaderX[INVADER_ROWS][INVADER_COLS];
float invaderY[INVADER_ROWS][INVADER_COLS];
float invaderSpeed[INVADER_ROWS][INVADER_COLS];

int invaderDirection[INVADER_ROWS][INVADER_COLS];

int invaderLevel;
int invaderPlayerX;
int invaderBulletX;
int invaderBulletY;

bool invaderBulletActive;

unsigned long invaderTimer;

void resetInvaders() {
  for (int r = 0; r < INVADER_ROWS; r++) {
    for (int c = 0; c < INVADER_COLS; c++) {
      invaders[r][c] = true;

      invaderX[r][c] = 8 + c * 21;
      invaderY[r][c] = 19 + r * 7;

      float levelBoost = min(2.0f, (invaderLevel - 1) * 0.22f);
      invaderSpeed[r][c] = random(8, 20) / 10.0 + levelBoost;

      invaderDirection[r][c] = random(0, 2) ? 1 : -1;
    }
  }

  invaderBulletActive = false;
  invaderTimer = millis();
}

void initInvaders() {
  invaderLevel = 1;
  invaderPlayerX = 64;
  resetInvaders();
}

void updateInvaders() {
  if (held(1)) invaderPlayerX -= 2;
  if (held(3)) invaderPlayerX += 2;

  invaderPlayerX = constrain(invaderPlayerX, 5, 123);

  if (pressed(4) && !invaderBulletActive) {
    invaderBulletActive = true;
    invaderBulletX = invaderPlayerX;
    invaderBulletY = 53;
  }

  if (millis() - invaderTimer < 35) return;
  invaderTimer = millis();

  for (int r = 0; r < INVADER_ROWS; r++) {
    for (int c = 0; c < INVADER_COLS; c++) {
      if (!invaders[r][c]) continue;

      invaderX[r][c] += invaderDirection[r][c] * invaderSpeed[r][c] * 0.45;

      if (invaderX[r][c] < 3) {
        invaderX[r][c] = 3;
        invaderDirection[r][c] = 1;
        invaderY[r][c] += 2;
      }

      if (invaderX[r][c] > 120) {
        invaderX[r][c] = 120;
        invaderDirection[r][c] = -1;
        invaderY[r][c] += 2;
      }

      if (invaderY[r][c] > 49) {
        finishGame();
        return;
      }
    }
  }

  if (invaderBulletActive) {
    invaderBulletY -= 3;

    if (invaderBulletY < 14) {
      invaderBulletActive = false;
    }

    for (int r = 0; r < INVADER_ROWS; r++) {
      for (int c = 0; c < INVADER_COLS; c++) {
        if (!invaders[r][c]) continue;

        int ex = invaderX[r][c];
        int ey = invaderY[r][c];

        if (abs(invaderBulletX - ex) < 6 &&
            abs(invaderBulletY - ey) < 5) {
          invaders[r][c] = false;
          invaderBulletActive = false;
          gameScore += 10;
          soundHit();
          break;
        }
      }
    }
  }

  bool remaining = false;

  for (int r = 0; r < INVADER_ROWS; r++) {
    for (int c = 0; c < INVADER_COLS; c++) {
      if (invaders[r][c]) remaining = true;
    }
  }

  if (!remaining) {
    invaderLevel++;
    gameScore += 100;
    soundLevelUp();
    resetInvaders();
  }
}

void drawInvaders() {
  // Levelanzeige automatisch in der gemeinsamen Kopfzeile.
  drawGameFrame(invaderLevel);

  for (int r = 0; r < INVADER_ROWS; r++) {
    for (int c = 0; c < INVADER_COLS; c++) {
      if (invaders[r][c]) {
        int x = invaderX[r][c];
        int y = invaderY[r][c];

        display.fillRect(x, y, 5, 4, SH110X_WHITE);
        display.drawPixel(x + 1, y + 3, SH110X_BLACK);
        display.drawPixel(x + 3, y + 3, SH110X_BLACK);
      }
    }
  }

  display.fillTriangle(
    invaderPlayerX, 57,
    invaderPlayerX - 4, 62,
    invaderPlayerX + 4, 62,
    SH110X_WHITE
  );

  if (invaderBulletActive) {
    display.drawFastVLine(invaderBulletX, invaderBulletY, 4, SH110X_WHITE);
  }

  display.display();
}
