// ORBIT OS 2.0 - nucleo: pantalla, sonido, botones, estrellas y puntuaciones
#include "orbit.h"
#include "games.h"


Oled display(128, 64);
Preferences prefs;
bool soundEnabled = true;

// =====================================================
// BUZZER / SOUND EFFECTS
// =====================================================

void playSound(unsigned int frequency, unsigned long duration) {
  if (!soundEnabled) return;
  tone(frequency, duration);
}

void soundNavigate() { playSound(880, 22); }
void soundSelect()   { playSound(1320, 55); }
void soundStart()    { playSound(660, 65); }
void soundHit()      { playSound(520, 28); }
void soundPoint()    { playSound(1040, 65); }
void soundLevelUp()  { playSound(1560, 110); }
void soundLose()     { playSound(190, 220); }
void soundWin()      { playSound(1320, 90); }

// =====================================================
// BUTTONS
// =====================================================


Button buttons[5] = {
  {BTN_UP, HIGH, HIGH},
  {BTN_LEFT, HIGH, HIGH},
  {BTN_DOWN, HIGH, HIGH},
  {BTN_RIGHT, HIGH, HIGH},
  {BTN_CENTER, HIGH, HIGH}
};

void updateButtons() {
  unsigned long now = millis();

  for (int i = 0; i < 5; i++) {
    Button &b = buttons[i];

    b.pressed = false;
    b.released = false;
    b.repeatEvent = false;
    b.longEvent = false;

    bool reading = digitalRead(b.pin);

    if (reading != b.lastReading) {
      b.lastChange = now;
      b.lastReading = reading;
    }

    if (now - b.lastChange > 25) {
      if (reading != b.stable) {
        b.stable = reading;

        if (reading == LOW) {
          b.pressed = true;
          b.held = true;
          b.pressStart = now;
          b.nextRepeat = now + 350;
          b.longHandled = false;
        } else {
          b.released = true;
          b.held = false;
        }
      }
    }

    if (b.held) {
      if (now - b.pressStart >= 1000 && !b.longHandled) {
        b.longEvent = true;
        b.longHandled = true;
      }

      if (now >= b.nextRepeat && i != 4) {
        b.repeatEvent = true;
        b.nextRepeat = now + 120;
      }
    }
  }
}

bool pressed(int id) {
  return buttons[id].pressed;
}

bool repeatPressed(int id) {
  return buttons[id].pressed || buttons[id].repeatEvent;
}

bool held(int id) {
  return buttons[id].held;
}

// =====================================================
// SCREEN STATES
// =====================================================


ScreenState currentScreen = BOOT;

const char *const games[] = {
  "SNAKE",
  "TETRIS",
  "SPACE INVADERS",
  "BREAKOUT",
  "MAZE RUNNER",
  "FLAPPY BIRD",
  "DINO RUNNER",
  "PONG VS AI"
};

extern const int GAME_COUNT = 8;

int selectedGame = 0;
int menuSelection = 0;
int pauseSelection = 0;
int highscorePage = 0;

int gameScore = 0;
int highScores[GAME_COUNT];

unsigned long bootStart;

// Ergebnisanimation: etwa eine Sekunde, ohne Eingaben.
ScreenState endTargetScreen = GAME_OVER;
unsigned long endAnimationStart = 0;
extern const unsigned long END_ANIMATION_DURATION = 1000;


// =====================================================
// GALAXY
// =====================================================


Star stars[18];

void initStars() {
  for (int i = 0; i < 18; i++) {
    stars[i].x = random(0, 128);
    stars[i].y = random(0, 64);
    stars[i].speed = random(5, 20) / 10.0;
    // Unabhängige horizontale und vertikale Drift, einschließlich Diagonalen.
    stars[i].vx = random(-20, 21) / 20.0f;
    stars[i].vy = random(-20, 21) / 20.0f;
    if (fabs(stars[i].vx) < 0.15f && fabs(stars[i].vy) < 0.15f) {
      stars[i].vy = 0.25f;
    }
  }
}

void updateStars() {
  for (int i = 0; i < 18; i++) {
    stars[i].x += stars[i].vx;
    stars[i].y += stars[i].vy;

    // Beim Verlassen des Displays an einer passenden Gegenseite neu erscheinen.
    if (stars[i].x < 0) stars[i].x = 127;
    else if (stars[i].x >= 128) stars[i].x = 0;

    if (stars[i].y < 0) stars[i].y = 63;
    else if (stars[i].y >= 64) stars[i].y = 0;
  }
}

void drawStars() {
  for (int i = 0; i < 18; i++) {
    display.drawPixel(
      (int)stars[i].x,
      (int)stars[i].y,
      SH110X_WHITE
    );
  }
}

// =====================================================
// HIGHSCORES
// =====================================================

void loadHighscores() {
  prefs.begin("orbit", false);

  // Sound-Einstellung bleibt auch nach Ausschalten/Neustart erhalten.
  soundEnabled = prefs.getBool("sound", true);

  for (int i = 0; i < GAME_COUNT; i++) {
    char key[12];
    sprintf(key, "score%d", i);
    highScores[i] = prefs.getInt(key, 0);
  }
}

void saveHighscore() {
  if (gameScore > highScores[selectedGame]) {
    highScores[selectedGame] = gameScore;

    char key[12];
    sprintf(key, "score%d", selectedGame);

    prefs.putInt(key, gameScore);
  }
}
