// ORBIT OS 2.0 - pantallas comunes: arranque, menus, puntuaciones, ajustes, pausa
#include "orbit.h"
#include "games.h"

// =====================================================
// BOOT SCREEN
// =====================================================

void drawBoot() {
  unsigned long elapsed = millis() - bootStart;

  display.clearDisplay();

  // Partikel bewegen sich während des kurzen Starts diagonal.
  for (int i = 0; i < 18; i++) {
    stars[i].x += stars[i].speed * 0.45f;
    stars[i].y -= stars[i].speed * 0.18f;
    if (stars[i].x > 128 || stars[i].y < 0) {
      stars[i].x = random(-12, 1);
      stars[i].y = random(8, 64);
      stars[i].speed = random(8, 24) / 10.0f;
    }
    display.drawPixel((int)stars[i].x, (int)stars[i].y, SH110X_WHITE);
  }

  display.setTextColor(SH110X_WHITE);
  // Logo-Block vertikal mittig ausrichten.
  display.setTextSize(2);
  display.setCursor(24, 19);
  display.print("ORBIT");

  display.setTextSize(1);
  display.setCursor(48, 39);
  display.print("OS 2.0");

  display.drawRect(8, 53, 112, 6, SH110X_WHITE);
  int progress = constrain((int)(elapsed * 108UL / 1000UL), 0, 108);
  display.fillRect(10, 55, progress, 2, SH110X_WHITE);
  display.display();

  if (elapsed >= 1000) {
    currentScreen = GAME_SELECTOR;
  }
}

// =====================================================
// COMMON DISPLAY
// =====================================================

void drawHeader() {
  display.clearDisplay();

  display.setTextColor(SH110X_WHITE);
  display.setTextSize(1);

  display.setCursor(3, 2);
  display.print("ORBIT OS");

  display.setCursor(95, 2);
  display.print("2.0");

  display.drawFastHLine(0, 11, 128, SH110X_WHITE);
}

/*
 * Einheitliche Spiel-Kopfzeile:
 * Score mittig
 * Level rechts oben bei x = 106
 *
 * level = 0 bedeutet: keine Levelanzeige.
 */
void drawGameFrame(int level, int lives) {
  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(SH110X_WHITE);

  char scoreText[12];
  sprintf(scoreText, "%d", gameScore);

  int width = strlen(scoreText) * 6;

  display.setCursor((128 - width) / 2, 2);
  display.print(scoreText);

  // Leben links in derselben Kopfzeile wie Score und Level.
  if (lives > 0) {
    display.setCursor(3, 2);
    display.print("HP");
    display.print(lives);
  }

  if (level > 0) {
    display.setCursor(106, 2);
    display.print("L");
    display.print(level);
  }

  display.drawFastHLine(0, 11, 128, SH110X_WHITE);
  display.drawRect(1, 13, 126, 49, SH110X_WHITE);
}

// =====================================================
// MAIN MENU
// =====================================================

// Kleine Pfeile im Stil des Handheld-Menues.
void drawSelectorArrow(int x, int y, bool left) {
  if (left) {
    display.drawLine(x + 7, y - 6, x, y, SH110X_WHITE);
    display.drawLine(x, y, x + 7, y + 6, SH110X_WHITE);
    display.drawLine(x, y, x + 12, y, SH110X_WHITE);
  } else {
    display.drawLine(x, y - 6, x + 7, y, SH110X_WHITE);
    display.drawLine(x + 7, y, x, y + 6, SH110X_WHITE);
    display.drawLine(x - 5, y, x + 7, y, SH110X_WHITE);
  }
}

void drawCarouselItem(const char *heading, const char *current,
                      const char *previous, const char *next,
                      int position, int total) {
  drawHeader();
  updateStars();
  drawStars();

  // Gleiche Statuszeile und monochrome Gestaltung wie bei der Spielauswahl.
  display.setTextColor(SH110X_WHITE);
  display.setTextSize(1);
  display.setCursor(4, 15);
  display.print(heading);

  // Kleine Positionspunkte.
  int dotsWidth = total * 5 - 1;
  int dotStart = (128 - dotsWidth) / 2;
  for (int i = 0; i < total; i++) {
    if (i == position) display.fillCircle(dotStart + i * 5, 25, 1, SH110X_WHITE);
    else display.drawPixel(dotStart + i * 5, 25, SH110X_WHITE);
  }

  // Vorheriger und nächster Eintrag bleiben als Orientierung sichtbar.
  display.setTextColor(SH110X_WHITE);
  display.setTextSize(1);
  display.setCursor(4, 34);
  display.print("<");
  display.setCursor(14, 34);
  display.print(previous);
  display.setCursor(4, 55);
  display.print(">");
  display.setCursor(14, 55);
  display.print(next);

  // Ausgewählter Menüpunkt als zentrale, invertierte Karte.
  display.fillRoundRect(7, 39, 114, 14, 3, SH110X_WHITE);
  display.setTextColor(SH110X_BLACK);
  int textWidth = (int)strlen(current) * 6;
  display.setCursor(max(10, (128 - textWidth) / 2), 43);
  display.print(current);

  display.setTextColor(SH110X_WHITE);
  display.display();
}

void drawSelector() {
  display.clearDisplay();
  updateStars();
  drawStars();

  // Statuszeile wie im Referenzvideo: Systemname links, Bestwert rechts.
  display.setTextColor(SH110X_WHITE);
  display.setTextSize(1);
  display.setCursor(3, 3);
  display.print("ORBIT.OS2");
  char bestText[16];
  snprintf(bestText, sizeof(bestText), "BEST %d", highScores[selectedGame]);
  int bestWidth = (int)strlen(bestText) * 6;
  display.setCursor(125 - bestWidth, 3);
  display.print(bestText);
  display.drawFastHLine(0, 12, 128, SH110X_WHITE);

  // Seitliche Pfeile und mittig ausgerichteter Spielname.

  drawSelectorArrow(5, 39, true);
  drawSelectorArrow(111, 39, false);

  const char *name = games[selectedGame];
  int nameLength = (int)strlen(name);
  uint8_t textSize = (nameLength > 9) ? 1 : 2;
  int textWidth = nameLength * 6 * textSize;
  int textX = (128 - textWidth) / 2;
  if (textX < 19) {
    textSize = 1;
    textWidth = nameLength * 6;
    textX = (128 - textWidth) / 2;
  }
  display.setTextSize(textSize);
  display.setCursor(textX, textSize == 2 ? 27 : 29);
  display.print(name);

  // Fortschrittspunkte am unteren Rand.
  int dotsWidth = GAME_COUNT * 7 - 1;
  int dotStart = (128 - dotsWidth) / 2;
  for (int i = 0; i < GAME_COUNT; i++) {
    int x = dotStart + i * 7;
    if (i == selectedGame) display.fillCircle(x, 51, 2, SH110X_WHITE);
    else display.drawPixel(x, 51, SH110X_WHITE);
  }

  display.setTextSize(1);
  display.setCursor(3, 57);
  display.print("L/R MOVE");
  display.setCursor(83, 57);
  display.print("OK PLAY");
  display.display();
}

const char *menuItems[] = {
  "HIGHSCORES",
  "SETTINGS",
  "CONTROLS",
  "ABOUT",
  "BACK TO GAMES"
};

void drawSystemMenu() {
  drawHeader();
  updateStars();
  drawStars();

  display.setTextSize(1);
  display.setTextColor(SH110X_WHITE);
  display.setCursor(4, 13);
  display.print("SYSTEM MENU");

  // Fünf Zeilen mit jeweils 8 Pixeln Höhe passen vollständig ins 128x64-Display.
  for (int i = 0; i < 5; i++) {
    int y = 22 + i * 8;

    if (i == menuSelection) {
      display.fillRect(2, y - 1, 124, 8, SH110X_WHITE);
      display.setTextColor(SH110X_BLACK);
    } else {
      display.setTextColor(SH110X_WHITE);
    }

    display.setCursor(7, y);
    display.print(menuItems[i]);
  }

  display.setTextColor(SH110X_WHITE);
  display.display();
}

// =====================================================
// HIGHSCORES
// =====================================================

void drawHighscores() {
  drawHeader();

  display.setCursor(4, 15);
  display.print("HIGH SCORES");

  for (int i = 0; i < 4; i++) {
    int index = highscorePage * 4 + i;
    int y = 26 + i * 8;

    display.setCursor(3, y);
    display.print(games[index]);

    display.setCursor(100, y);
    display.print(highScores[index]);
  }

  display.drawFastHLine(3, 59, 122, SH110X_WHITE);

  display.setCursor(43, 56);
  display.print(highscorePage == 0 ? "1 / 2" : "2 / 2");

  display.display();
}

// =====================================================
// CONTROLS
// =====================================================

void drawControls() {
  drawHeader();

  // Eine Spieleseite pro Bildschirm: genug Platz fuer klare Zeilen.
  const char *gameNames[] = {
    "SNAKE", "TETRIS", "INVADERS", "BREAKOUT",
    "MAZE", "FLAPPY BIRD", "DINO RUNNER", "PONG"
  };

  const char *controlLine1[] = {
    "Use arrow buttons", "LEFT / RIGHT: move", "LEFT / RIGHT: move",
    "LEFT / RIGHT: paddle", "Use arrow buttons", "CENTER: flap",
    "CENTER: jump", "UP / DOWN: paddle"
  };

  const char *controlLine2[] = {
    "to change direction", "UP: rotate", "CENTER: fire",
    "", "to change direction", "", "", ""
  };

  int page = highscorePage % 8;

  display.setCursor(4, 15);
  display.print("CONTROLS ");
  display.print(page + 1);
  display.print(" / 8");

  // Abschnitt: Spielname
  display.setCursor(4, 27);
  display.print(gameNames[page]);
  display.drawFastHLine(4, 38, 120, SH110X_WHITE);

  // Abschnitt: Tastenbelegung mit Abstand zwischen den Zeilen
  display.setCursor(4, 43);
  display.print(controlLine1[page]);

  if (controlLine2[page][0] != '\0') {
    display.setCursor(4, 52);
    display.print(controlLine2[page]);
  }

  // Bedienhinweis am unteren Rand
  display.setCursor(4, 59);
  display.print("R/C: NEXT  L: BACK");

  display.display();
}

// =====================================================
// SETTINGS
// =====================================================

void drawSettings() {
  drawHeader();

  display.setCursor(4, 17);
  display.print("SETTINGS");

  display.setCursor(5, 32);
  display.print("SOUND:");

  display.setCursor(75, 32);
  display.print(soundEnabled ? "ON" : "OFF");

  display.setCursor(5, 48);
  display.print("CENTER: TOGGLE");

  display.display();
}

// =====================================================
// ABOUT
// =====================================================

void drawAbout() {
  drawHeader();

  display.setCursor(4, 17);
  display.print("ORBIT OS 2.0");

  display.setCursor(4, 31);
  display.print("ESP32-C3");

  display.setCursor(4, 43);
  display.print("8 MINI GAMES");

  display.setCursor(4, 55);
  display.print("MADE FOR OLED");

  display.display();
}

// =====================================================
// GAME OVER
// =====================================================

void drawGameOver() {
  display.clearDisplay();
  display.setTextColor(SH110X_WHITE);

  display.setTextSize(1);
  display.setCursor(42, 9);
  display.print("GAME OVER");

  display.setTextSize(2);
  char scoreText[12];
  sprintf(scoreText, "%d", gameScore);
  display.setCursor((128 - strlen(scoreText) * 12) / 2, 23);
  display.print(scoreText);

  display.setTextSize(1);
  display.setCursor(28, 44);
  display.print("LEFT: MENU");
  display.setCursor(16, 55);
  display.print("CENTER: RETRY");

  display.display();
}

// =====================================================
// YOU WON
// =====================================================

void drawYouWon() {
  display.clearDisplay();
  display.setTextColor(SH110X_WHITE);

  display.setTextSize(2);
  display.setCursor(20, 8);
  display.print("YOU WON!");

  display.setTextSize(1);
  display.setCursor(35, 31);
  display.print("ALL LEVELS");
  display.setCursor(35, 41);
  display.print("COMPLETED");

  display.setCursor(48, 54);
  display.print("SCORE ");
  display.print(gameScore);

  display.display();
}

// =====================================================
// PAUSE
// =====================================================

void drawPause() {
  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(SH110X_WHITE);

  display.setCursor(48, 10);
  display.print("PAUSED");

  const char *items[] = {"RESUME", "QUIT"};

  for (int i = 0; i < 2; i++) {
    int y = 29 + i * 13;

    if (i == pauseSelection) {
      display.fillRect(25, y - 2, 78, 11, SH110X_WHITE);
      display.setTextColor(SH110X_BLACK);
    } else {
      display.setTextColor(SH110X_WHITE);
    }

    display.setCursor(47, y);
    display.print(items[i]);
  }

  display.setTextColor(SH110X_WHITE);
  display.display();
}
