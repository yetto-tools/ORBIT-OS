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

#include "orbit.h"
#include "games.h"

// =====================================================
// GAME INITIALIZATION
// =====================================================

void startGame() 
{
  gameScore = 0;
  soundStart();

  breakoutCountdown = false;
  pongCountdown     = false;

  switch (selectedGame) 
  {
    case 0: initSnake();    break;
    case 1: initTetris();   break;
    case 2: initInvaders(); break;
    case 3: initBreakout(); break;
    case 4: initMaze();     break;
    case 5: initFlappy();   break;
    case 6: initDino();     break;
    case 7: initPong();     break;
  }

  currentScreen = GAME_PLAYING;
}

// =====================================================
// RESULT ANIMATION / GAME OVER / WIN
// =====================================================

void startEndAnimation(int target) 
{
  saveHighscore();

  breakoutCountdown = false;
  pongCountdown = false;

  endTargetScreen = (ScreenState)target;
  endAnimationStart = millis();

  currentScreen = END_ANIMATION;
}

void finishGame() 
{
  if (currentScreen != GAME_PLAYING) return;
  soundLose();
  startEndAnimation(GAME_OVER);
}

void finishWin() 
{
  if (currentScreen != GAME_PLAYING) return;
  soundWin();
  startEndAnimation(YOU_WON);
}

void drawEndAnimation() 
{
  unsigned long elapsed = millis() - endAnimationStart;
  float progress = min(1.0f, elapsed / (float)END_ANIMATION_DURATION);

  display.clearDisplay();

  // Eine schlichte Linie wächst von der Mitte nach außen.
  int halfWidth = (int)(progress * 60.0f);
  display.drawFastHLine(64 - halfWidth, 32, halfWidth * 2 + 1, SH110X_WHITE);

  display.display();

  if (elapsed >= END_ANIMATION_DURATION) currentScreen = endTargetScreen;
}

// =====================================================
// GAME UPDATE
// =====================================================

void updateGame() 
{
  switch (selectedGame) 
  {
    case 0:
      updateSnake();
      if (currentScreen == GAME_PLAYING) drawSnake();
      break;

    case 1:
      updateTetris();
      if (currentScreen == GAME_PLAYING) drawTetris();
      break;

    case 2:
      updateInvaders();
      if (currentScreen == GAME_PLAYING) drawInvaders();
      break;

    case 3:
      updateBreakout();
      if (currentScreen == GAME_PLAYING) drawBreakout();
      break;

    case 4:
      updateMaze();
      if (currentScreen == GAME_PLAYING) drawMaze();
      break;

    case 5:
      updateFlappy();
      if (currentScreen == GAME_PLAYING) drawFlappy();
      break;

    case 6:
      updateDino();
      if (currentScreen == GAME_PLAYING) drawDino();
      break;

    case 7:
      updatePong();
      if (currentScreen == GAME_PLAYING) drawPong();
      break;
  }
}

// =====================================================
// INPUT HANDLING
// =====================================================

void handleInput() 
{
  switch (currentScreen) 
  {

    case GAME_SELECTOR:
      // Links/Rechts wechseln durch die Spiele wie im Referenzvideo.
      if (repeatPressed(1)) {
        selectedGame = (selectedGame - 1 + GAME_COUNT) % GAME_COUNT;
        soundNavigate();
      }

      if (repeatPressed(3)) {
        selectedGame = (selectedGame + 1) % GAME_COUNT;
        soundNavigate();
      }

      if (pressed(4)) {
        soundSelect();
        startGame();
      }

      // UP öffnet das Systemmenue, damit LEFT/RIGHT fuer die Spiele frei bleiben.
      if (pressed(0)) {
        soundSelect();
        currentScreen = SYSTEM_MENU;
      }
      break;

    case SYSTEM_MENU:
      if (repeatPressed(0)) {
        menuSelection = (menuSelection + 4) % 5;
        soundNavigate();
      }

      if (repeatPressed(2)) {
        menuSelection = (menuSelection + 1) % 5;
        soundNavigate();
      }

      if (pressed(4)) {
        soundSelect();
        switch (menuSelection) {
          case 0:
            highscorePage = 0;
            currentScreen = HIGHSCORES;
            break;

          case 1:
            currentScreen = SETTINGS;
            break;

          case 2:
            highscorePage = 0;
            currentScreen = CONTROLS;
            break;

          case 3:
            currentScreen = ABOUT;
            break;

          case 4:
            currentScreen = GAME_SELECTOR;
            break;
        }
      }

      if (pressed(1)) {
        currentScreen = GAME_SELECTOR;
      }
      break;

    case HIGHSCORES:
      if (pressed(3) || pressed(4)) {
        highscorePage = 1 - highscorePage;
      }

      if (pressed(1)) {
        currentScreen = SYSTEM_MENU;
      }
      break;

    case CONTROLS:
      if (pressed(3) || pressed(4)) {
        highscorePage = (highscorePage + 1) % 8;
      }

      if (pressed(1)) {
        currentScreen = SYSTEM_MENU;
      }
      break;

    case SETTINGS:
      if (pressed(4)) {
        soundEnabled = !soundEnabled;
        prefs.putBool("sound", soundEnabled);

        if (soundEnabled) {
          soundSelect();
        } else {
          noTone();
        }
      }
      if (pressed(1)) currentScreen = SYSTEM_MENU;
      break;

    case ABOUT:
      if (pressed(1) || pressed(4)) {
        currentScreen = SYSTEM_MENU;
      }
      break;

    case GAME_PLAYING:
      if (buttons[4].longEvent) {
        playSound(440, 70);
        currentScreen = GAME_PAUSED;
        pauseSelection = 0;
      }
      break;

    case GAME_PAUSED:
      if (repeatPressed(0) || repeatPressed(2)) {
        pauseSelection = (pauseSelection + 1) % 2;
      }

      if (pressed(4)) {
        soundSelect();
        if (pauseSelection == 0) {
          currentScreen = GAME_PLAYING;
        } else {
          // QUIT beendet das Spiel direkt ohne YES/NO-Abfrage.
          currentScreen = GAME_SELECTOR;
        }
      }

      if (pressed(1)) {
        currentScreen = GAME_PLAYING;
      }
      break;

    case END_ANIMATION:
      // Absichtlich keine Eingaben während der einsekündigen Animation.
      break;

    case GAME_OVER:
    case YOU_WON:
      if (pressed(1)) {
        currentScreen = GAME_SELECTOR;
      }

      if (pressed(4)) {
        soundSelect();
        startGame();
      }
      break;

    default:
      break;
  }
}

// =====================================================
// SETUP
// =====================================================

static void setupOrbit() {
  toneInit(BUZZER_PIN);

#if USE_KEYPAD
  keypadInit();
#endif
  for (int i = 0; i < 5; i++) {
#if !USE_KEYPAD
    pinInputPullup(buttons[i].pin);
#endif
    buttons[i].stable = readButton(i);
    buttons[i].lastReading = buttons[i].stable;
    buttons[i].lastChange = millis();
    buttons[i].held = false;
  }

  if (!display.begin(OLED_SDA, OLED_SCL, OLED_CHIP, 0x3C, OLED_I2C_HZ)) {
    ESP_LOGE("orbit", "No se pudo iniciar la pantalla OLED");

    while (true) {
      delay(100);
    }
  }

  display.clearDisplay();
  display.setTextColor(SH110X_WHITE);
  display.display();

  initStars();
  loadHighscores();

  bootStart = millis();
  currentScreen = BOOT;

  selectedGame = 0;
}

// =====================================================
// MAIN LOOP
// =====================================================

static void loopOrbit() {
  updateButtons();
  handleInput();

  switch (currentScreen) {

    case BOOT:
      drawBoot();
      break;

    case GAME_SELECTOR:
      drawSelector();
      break;

    case SYSTEM_MENU:
      drawSystemMenu();
      break;

    case HIGHSCORES:
      drawHighscores();
      break;

    case SETTINGS:
      drawSettings();
      break;

    case CONTROLS:
      drawControls();
      break;

    case ABOUT:
      drawAbout();
      break;

    case GAME_PLAYING:
      updateGame();
      break;

    case GAME_PAUSED:
      drawPause();
      break;

    case END_ANIMATION:
      drawEndAnimation();
      break;

    case GAME_OVER:
      drawGameOver();
      break;

    case YOU_WON:
      drawYouWon();
      break;
  }

  static TickType_t ultimoFotograma = xTaskGetTickCount();
  vTaskDelayUntil(&ultimoFotograma, pdMS_TO_TICKS(FRAME_PERIOD_MS));
}

#if GAME_PERF
extern int64_t oled_perf_us;
extern int32_t oled_perf_pages;
// Medicion: cada juego se ejecuta SOLO (sin pulsar nada) 100 fotogramas al ritmo real y se mide cuanto tarda cada parte.
static void medirJuegos() {
  const char *nombres[] = {"SNAKE", "TETRIS", "INVADERS", "BREAKOUT", "MAZE", "FLAPPY", "DINO", "PONG"};
  vTaskDelay(pdMS_TO_TICKS(1500));
  for (int g = 0; g < 8; g++) {
    selectedGame = g;
    startGame();
    int64_t total = 0, maxT = 0, disp = 0;
    int32_t pages = 0, n = 0, reinicios = 0;
    TickType_t ult = xTaskGetTickCount();
    for (int f = 0; f < 100; f++) {
      if (currentScreen != GAME_PLAYING) { startGame(); reinicios++; }
      oled_perf_us = 0; oled_perf_pages = 0;
      int64_t t0 = esp_timer_get_time();
      updateGame();
      int64_t dt = esp_timer_get_time() - t0;
      total += dt; if (dt > maxT) maxT = dt;
      disp += oled_perf_us; pages += oled_perf_pages; n++;
      vTaskDelayUntil(&ult, pdMS_TO_TICKS(FRAME_PERIOD_MS));
    }
    printf("MEDIDA %-8s total=%5.2f ms (max %5.2f)  display=%5.2f ms  dibujo+logica=%5.2f ms  paginas=%.1f/8  reinicios=%d\n",
           nombres[g], total / 1000.0 / n, maxT / 1000.0, disp / 1000.0 / n, (total - disp) / 1000.0 / n, pages / (double)n, (int)reinicios);
  }
  printf("MEDIDA fin\n");
}
#endif

extern "C" void app_main(void) {
  setupOrbit();
#if GAME_PERF
  medirJuegos();
#endif
  while (true) {
    loopOrbit();
  }
}
