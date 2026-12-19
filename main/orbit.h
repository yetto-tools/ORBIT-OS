/*
 * ORBIT OS 2.0
 * ESP32-C3 Handheld
 *
 * OLED: SSD1306 128x64 (o SH1106, ver OLED_CHIP), I2C 0x3C
 * SDA: GPIO 8 | SCL: GPIO 9
 *
 * UP: 21 | LEFT: 20 | DOWN: 10
 * RIGHT: 1 | CENTER: 2
 *
 * Framework: ESP-IDF (componente propio "oled" para el SH1106)
 */

// ORBIT OS 2.0: declaraciones compartidas por todos los archivos (pantalla, botones, sonido, estados y utilidades comunes).
#pragma once

#include "arduino_shim.h"
#include "oled.h"

// Controlador de la pantalla: OLED_SSD1306 (por defecto) u OLED_SH1106
#define OLED_CHIP OLED_SSD1306

// Reloj I2C. 400 kHz es el maximo del datasheet; 1 MHz suele funcionar en los modulos SSD1306 y acelera mucho el refresco.
#define OLED_I2C_HZ 1000000
#define OLED_SDA 8
#define OLED_SCL 9

#define BTN_UP 21
#define BTN_LEFT 20
#define BTN_DOWN 10
#define BTN_RIGHT 1
#define BTN_CENTER 2
#define BUZZER_PIN 5

// Periodo fijo de cada fotograma (ms). Antes era 25 ms de espera + el tiempo de dibujo/I2C (~25 ms): la velocidad de los juegos
// esta ajustada a ~20 fps, asi que se mantiene 50 ms exactos aunque ahora display() sea mas rapido.
#define FRAME_PERIOD_MS 50
#ifndef GAME_PERF
#define GAME_PERF 0  // 1: mide cada juego (solo para desarrollo)
#endif

// Modo de entrada: 0 = 5 botones (UP 21, LEFT 20, DOWN 10, RIGHT 1, CENTER 2)
//                  1 = keypad matricial 4x4: R1..R4 = GPIO6, 7, 10, 20 (salidas); C1..C4 = GPIO0, 1, 3, 4 (entradas con pull-up)
//                      teclas: 2 = UP, 4 = LEFT, 8 = DOWN, 6 = RIGHT, 5 = CENTER
#define USE_KEYPAD 1

struct Button {
  int pin;
  bool stable;
  bool lastReading;
  bool pressed;
  bool released;
  bool held;
  bool repeatEvent;
  bool longEvent;
  bool longHandled;
  unsigned long lastChange;
  unsigned long pressStart;
  unsigned long nextRepeat;
};

enum ScreenState {
  BOOT,
  GAME_SELECTOR,
  SYSTEM_MENU,
  HIGHSCORES,
  SETTINGS,
  CONTROLS,
  ABOUT,
  GAME_PLAYING,
  GAME_PAUSED,
  END_ANIMATION,
  GAME_OVER,
  YOU_WON
};

struct Star {
  float x;
  float y;
  float speed;
  float vx;
  float vy;
};

// ---- objetos y estado global (definidos en core.cpp)
extern Oled display;
extern Preferences prefs;
extern bool soundEnabled;
extern Button buttons[5];
extern Star stars[18];
extern ScreenState currentScreen;
extern const char *const games[];
extern const int GAME_COUNT;
extern int selectedGame, menuSelection, pauseSelection, highscorePage;
extern int gameScore;
extern int highScores[];
extern unsigned long bootStart;
extern ScreenState endTargetScreen;
extern unsigned long endAnimationStart;
extern const unsigned long END_ANIMATION_DURATION;

// ---- sonido
void playSound(unsigned int frequency, unsigned long duration);
void soundNavigate();
void soundSelect();
void soundStart();
void soundHit();
void soundPoint();
void soundLevelUp();
void soundLose();
void soundWin();

// ---- botones
void keypadInit();
int readButton(int i);
void updateButtons();
bool pressed(int id);
bool repeatPressed(int id);
bool held(int id);

// ---- fondo de estrellas y puntuaciones
void initStars();
void updateStars();
void drawStars();
void loadHighscores();
void saveHighscore();

// ---- pantallas comunes (ui.cpp)
void drawBoot();
void drawHeader();
void drawGameFrame(int level = 0, int lives = 0);
void drawSelector();
void drawSystemMenu();
void drawHighscores();
void drawControls();
void drawSettings();
void drawAbout();
void drawGameOver();
void drawYouWon();
void drawPause();

// ---- fin de partida y motor (orbit_os.cpp)
void finishGame();
void finishWin();
void startGame();
void updateGame();
