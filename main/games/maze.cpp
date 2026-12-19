// ORBIT OS 2.0 - MAZE RUNNER
#include "orbit.h"
#include "games.h"

// =====================================================
// MAZE RUNNER - 8 LEVELS
// =====================================================

const char mazeLevels[8][7][17] = {
  {
    "################",
    "#P.............#",
    "#.####.#####...#",
    "#......#.......#",
    "######.#.#####.#",
    "#.............G#",
    "################"
  },
  {
    "################",
    "#P....#........#",
    "####..#.######.#",
    "#.....#........#",
    "#.##########.#.#",
    "#............G#",
    "################"
  },
  {
    "################",
    "#P.....#.......#",
    "#####..#.#####.#",
    "#......#.......#",
    "#.###########..#",
    "#.............G#",
    "################"
  },
  {
    "################",
    "#P....#........#",
    "#.##..#.######.#",
    "#..#..#........#",
    "##.#.#######.#.#",
    "#.............G#",
    "################"
  },
  {
    "################",
    "#P.............#",
    "#.###########..#",
    "#...........#..#",
    "#.#########.#..#",
    "#.............G#",
    "################"
  },
  {
    "################",
    "#P....#........#",
    "####..#.######.#",
    "#.....#......#.#",
    "#.##########.#.#",
    "#............G#",
    "################"
  },
  {
    "################",
    "#P.....#.......#",
    "#.###..#.#####.#",
    "#...#..#.......#",
    "###.########.#.#",
    "#.............G#",
    "################"
  },
  {
    "################",
    "#P...#.........#",
    "###..#.#########",
    "#....#.........#",
    "#.###########..#",
    "#.............G#",
    "################"
  }
};

#define MAZE_LEVEL_COUNT 8

int mazeX;
int mazeY;
int mazeLevel;

void initMaze() {
  mazeLevel = 0;
  mazeX = 1;
  mazeY = 1;
}

void updateMaze() {
  int nx = mazeX;
  int ny = mazeY;

  if (repeatPressed(0)) ny--;
  if (repeatPressed(2)) ny++;
  if (repeatPressed(1)) nx--;
  if (repeatPressed(3)) nx++;

  if (nx < 1 || nx > 14 || ny < 1 || ny > 5) return;

  if (mazeLevels[mazeLevel][ny][nx] != '#') {
    mazeX = nx;
    mazeY = ny;
  }

  if (mazeLevels[mazeLevel][mazeY][mazeX] == 'G') {
    gameScore += 100 + mazeLevel * 25;
    soundPoint();

    mazeLevel++;

    if (mazeLevel >= MAZE_LEVEL_COUNT) {
      finishWin();
      return;
    }

    mazeX = 1;
    mazeY = 1;
  }
}

void drawMaze() {
  // Levelanzeige in der gemeinsamen Kopfzeile.
  drawGameFrame(mazeLevel + 1);

  for (int y = 0; y < 7; y++) {
    for (int x = 0; x < 16; x++) {
      int px = 8 + x * 7;
      int py = 14 + y * 7;

      if (mazeLevels[mazeLevel][y][x] == '#') {
        display.fillRect(px, py, 6, 6, SH110X_WHITE);
      }

      if (mazeLevels[mazeLevel][y][x] == 'G') {
        display.drawRect(px, py, 6, 6, SH110X_WHITE);
      }
    }
  }

  display.fillCircle(
    8 + mazeX * 7 + 3,
    14 + mazeY * 7 + 3,
    2,
    SH110X_WHITE
  );

  display.display();
}
