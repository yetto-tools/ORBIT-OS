// ORBIT OS 2.0 - TETRIS
#include "orbit.h"
#include "games.h"

// =====================================================
// TETRIS
// =====================================================

#define TETRIS_W 10
#define TETRIS_H 14

byte tetrisBoard[TETRIS_H][TETRIS_W];

const byte shapes[12][4][4] = {
  // I
  {{0,0,0,0},{1,1,1,1},{0,0,0,0},{0,0,0,0}},
  // O
  {{1,1,0,0},{1,1,0,0},{0,0,0,0},{0,0,0,0}},
  // T
  {{0,1,0,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}},
  // J
  {{1,0,0,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}},
  // L
  {{0,0,1,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}},
  // S
  {{1,1,0,0},{0,1,1,0},{0,0,0,0},{0,0,0,0}},
  // Z
  {{0,1,1,0},{1,1,0,0},{0,0,0,0},{0,0,0,0}},
  // U
  {{1,0,1,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}},
  // Plus
  {{0,1,0,0},{1,1,1,0},{0,1,0,0},{0,0,0,0}},
  // V
  {{1,0,0,0},{1,0,0,0},{1,1,1,0},{0,0,0,0}},
  // W
  {{1,0,0,0},{1,1,0,0},{0,1,1,0},{0,0,0,0}},
  // P
  {{1,1,0,0},{1,1,0,0},{1,0,0,0},{0,0,0,0}}
};

int tetrisPiece;
int tetrisX;
int tetrisY;
int tetrisRotation = 0;
unsigned long tetrisTimer;

bool tetrisCollision(int x, int y, int rotation) {
  for (int r = 0; r < 4; r++) {
    for (int c = 0; c < 4; c++) {
      if (!shapes[tetrisPiece][r][c]) continue;

      int px = r;
      int py = c;

      for (int k = 0; k < rotation; k++) {
        int temp = px;
        px = py;
        py = 3 - temp;
      }

      int bx = x + py;
      int by = y + px;

      if (bx < 0 || bx >= TETRIS_W || by >= TETRIS_H) return true;
      if (by >= 0 && tetrisBoard[by][bx]) return true;
    }
  }

  return false;
}

void newTetrisPiece() {
  tetrisPiece = random(0, 12);
  tetrisX = 3;
  tetrisY = 0;

  if (tetrisCollision(tetrisX, tetrisY, 0)) {
    finishGame();
  }
}

void initTetris() {
  memset(tetrisBoard, 0, sizeof(tetrisBoard));
  tetrisRotation = 0;
  tetrisTimer = millis();
  newTetrisPiece();
}

void lockTetris() {
  gameScore += 10;
  playSound(420, 65);
  for (int r = 0; r < 4; r++) {
    for (int c = 0; c < 4; c++) {
      if (!shapes[tetrisPiece][r][c]) continue;

      int px = r;
      int py = c;

      for (int k = 0; k < tetrisRotation; k++) {
        int temp = px;
        px = py;
        py = 3 - temp;
      }

      int bx = tetrisX + py;
      int by = tetrisY + px;

      if (by >= 0 && by < TETRIS_H && bx >= 0 && bx < TETRIS_W) {
        tetrisBoard[by][bx] = 1;
      }
    }
  }

  int lines = 0;

  for (int y = TETRIS_H - 1; y >= 0; y--) {
    bool full = true;

    for (int x = 0; x < TETRIS_W; x++) {
      if (!tetrisBoard[y][x]) full = false;
    }

    if (full) {
      lines++;

      for (int yy = y; yy > 0; yy--) {
        for (int x = 0; x < TETRIS_W; x++) {
          tetrisBoard[yy][x] = tetrisBoard[yy - 1][x];
        }
      }

      memset(tetrisBoard[0], 0, TETRIS_W);
      y++;
    }
  }

  gameScore += lines * 100;
  if (lines > 0) soundLevelUp();
  newTetrisPiece();
}

void updateTetris() {
  if (repeatPressed(1) &&
      !tetrisCollision(tetrisX - 1, tetrisY, tetrisRotation)) {
    tetrisX--;
  }

  if (repeatPressed(3) &&
      !tetrisCollision(tetrisX + 1, tetrisY, tetrisRotation)) {
    tetrisX++;
  }

  if (pressed(4)) {
    int next = (tetrisRotation + 1) % 4;

    if (!tetrisCollision(tetrisX, tetrisY, next)) {
      tetrisRotation = next;
    }
  }

  int speed = max(100, 500 - gameScore / 10);

  if (millis() - tetrisTimer >= (held(2) ? 60 : speed)) {
    tetrisTimer = millis();

    if (!tetrisCollision(tetrisX, tetrisY + 1, tetrisRotation)) {
      tetrisY++;
    } else {
      lockTetris();
    }
  }
}

void drawTetris() {
  drawGameFrame();

  display.drawRect(36, 14, 56, 49, SH110X_WHITE);

  for (int y = 0; y < TETRIS_H; y++) {
    for (int x = 0; x < TETRIS_W; x++) {
      if (tetrisBoard[y][x]) {
        display.fillRect(39 + x * 5, 17 + y * 3, 4, 2, SH110X_WHITE);
      }
    }
  }

  for (int r = 0; r < 4; r++) {
    for (int c = 0; c < 4; c++) {
      if (!shapes[tetrisPiece][r][c]) continue;

      int px = r;
      int py = c;

      for (int k = 0; k < tetrisRotation; k++) {
        int temp = px;
        px = py;
        py = 3 - temp;
      }

      int bx = tetrisX + py;
      int by = tetrisY + px;

      if (bx >= 0 && bx < TETRIS_W && by >= 0 && by < TETRIS_H) {
        display.fillRect(39 + bx * 5, 17 + by * 3, 4, 2, SH110X_WHITE);
      }
    }
  }

  display.display();
}
