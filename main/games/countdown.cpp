// ORBIT OS 2.0 - cuenta atras compartida (Breakout y Pong)
#include "orbit.h"
#include "games.h"

// =====================================================
// COUNTDOWN SYSTEM
// =====================================================

extern const unsigned long COUNTDOWN_DURATION = 2000;

bool breakoutCountdown = false;
bool pongCountdown = false;

unsigned long breakoutCountdownStart = 0;
unsigned long pongCountdownStart = 0;

void startBreakoutCountdown() {
  breakoutCountdown = true;
  breakoutCountdownStart = millis();
}

void startPongCountdown() {
  pongCountdown = true;
  pongCountdownStart = millis();
}

void drawTransparentCountdown(unsigned long startTime, float dx, int y) {
  unsigned long elapsed = millis() - startTime;

  if (elapsed >= COUNTDOWN_DURATION) return;

  int remaining = 2 - (elapsed / 1000);

  display.setTextColor(SH110X_WHITE);
  display.setTextSize(2);

  char number[3];
  sprintf(number, "%d", remaining);

  int textWidth = strlen(number) * 12;
  display.setCursor((128 - textWidth) / 2, y);
  display.print(number);

  display.setTextSize(1);

  int arrowX = 64;
  int arrowY = y + 19;
  int direction = dx >= 0 ? 1 : -1;

  display.drawLine(
    arrowX, arrowY,
    arrowX + direction * 10, arrowY,
    SH110X_WHITE
  );

  display.drawLine(
    arrowX + direction * 10, arrowY,
    arrowX + direction * 6, arrowY - 3,
    SH110X_WHITE
  );

  display.drawLine(
    arrowX + direction * 10, arrowY,
    arrowX + direction * 6, arrowY + 3,
    SH110X_WHITE
  );
}
