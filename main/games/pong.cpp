// ORBIT OS 2.0 - PONG VS AI
#include "orbit.h"
#include "games.h"

// =====================================================
// PONG VS AI - PREDICTIVE OPPONENT
// =====================================================

float pongBallX;
float pongBallY;
float pongDX;
float pongDY;

int pongPlayerY;
float pongAIY;
float pongAIOffset = 0.0f;

int pongLives;

unsigned long pongTimer;

const float PONG_TOP = 15.0f;
const float PONG_BOTTOM = 61.0f;
const float PONG_AI_X = 120.0f;

float predictPongImpactY() {
  // Prognostiziert die Ballposition an der rechten Spielfeldseite
  // und berücksichtigt dabei Reflexionen an oberer/unterer Wand.
  if (pongDX <= 0.05f) return 38.0f;

  float frames = (PONG_AI_X - pongBallX) / pongDX;
  float projected = pongBallY + pongDY * frames;

  const float span = PONG_BOTTOM - PONG_TOP;
  float folded = fmod(projected - PONG_TOP, 2.0f * span);
  if (folded < 0) folded += 2.0f * span;
  if (folded > span) folded = 2.0f * span - folded;

  return PONG_TOP + folded;
}

void resetPongBall() {
  pongBallX = 64;
  pongBallY = 37;

  pongDX = random(0, 2) ? 2.0f : -2.0f;
  pongDY = random(-10, 11) / 10.0f;
  // Kleine Ungenauigkeit pro Ballwechsel, damit die KI schlagbar bleibt.
  pongAIOffset = random(-80, 81) / 10.0f;

  if (abs(pongDY) < 0.35f) {
    pongDY = pongDY < 0 ? -0.55f : 0.55f;
  }
}

void initPong() {
  pongPlayerY = 38;
  pongAIY = 38;
  pongLives = 3;

  resetPongBall();

  pongTimer = millis();
  startPongCountdown();
}

void updatePong() {
  // Spielersteuerung
  if (held(0)) pongPlayerY -= 2;
  if (held(2)) pongPlayerY += 2;
  pongPlayerY = constrain(pongPlayerY, 22, 55);

  if (pongCountdown) {
    if (millis() - pongCountdownStart >= COUNTDOWN_DURATION) {
      pongCountdown = false;
      pongTimer = millis();
    } else {
      return;
    }
  }

  if (millis() - pongTimer < 15) return;
  pongTimer = millis();

  // Mittlere Schwierigkeit:
  // Die KI verfolgt den Ball mit leichter Verzögerung statt den
  // exakten Auftreffpunkt vorauszuberechnen.
  float targetY = pongBallY;

  if (pongDX > 0) {
    targetY += pongDY * 6.0f;  // nur kurze, ungenaue Vorschau
    targetY += pongAIOffset;
  } else {
    // Wenn der Ball vom KI-Paddle wegfliegt, bewegt sie sich
    // etwas zurück zur Mitte statt dem Ball perfekt zu folgen.
    targetY = 38.0f + (pongBallY - 38.0f) * 0.25f;
  }

  targetY = constrain(targetY, 22.0f, 55.0f);

  const float aiSpeed = 0.72f;
  const float errorMargin = 4.5f;

  if (pongAIY < targetY - errorMargin) {
    pongAIY += min(aiSpeed, targetY - pongAIY);
  } else if (pongAIY > targetY + errorMargin) {
    pongAIY -= min(aiSpeed, pongAIY - targetY);
  }

  pongAIY = constrain(pongAIY, 22.0f, 55.0f);

  // Ball bewegen
  float oldX = pongBallX;
  pongBallX += pongDX;
  pongBallY += pongDY;

  // Wandreflexion
  if (pongBallY < PONG_TOP) {
    pongBallY = PONG_TOP;
    pongDY = abs(pongDY);
  } else if (pongBallY > PONG_BOTTOM) {
    pongBallY = PONG_BOTTOM;
    pongDY = -abs(pongDY);
  }

  // Kollision mit Spieler-Paddle (Ball fliegt nach links)
  if (pongDX < 0 &&
      pongBallX <= 9 &&
      oldX >= 7 &&
      abs(pongBallY - pongPlayerY) <= 9) {
    float hitOffset = (pongBallY - pongPlayerY) / 9.0f;
    pongBallX = 9;
    pongDX = abs(pongDX) + 0.08f;
    pongDY = constrain(pongDY + hitOffset * 0.75f, -2.3f, 2.3f);
  }

  // Kollision mit KI-Paddle
  if (pongDX > 0 &&
      pongBallX >= 118 &&
      oldX <= 121 &&
      abs(pongBallY - pongAIY) <= 9) {
    float hitOffset = (pongBallY - pongAIY) / 9.0f;
    pongBallX = 118;
    pongDX = -(abs(pongDX) + 0.04f);
    pongDY = constrain(pongDY + hitOffset * 0.55f, -2.2f, 2.2f);
  }

  pongDX = constrain(pongDX, -3.0f, 3.0f);

  // Spieler verfehlt den Ball
  if (pongBallX < 2) {
    pongLives--;

    if (pongLives <= 0) {
      finishGame();
      return;
    }

    resetPongBall();
    startPongCountdown();
    return;
  }

  // KI verfehlt den Ball: Punkt für den Spieler
  if (pongBallX > 126) {
    gameScore += 10;
    soundPoint();
    resetPongBall();
    startPongCountdown();
    return;
  }
}

void drawPong() {
  // Leben links und Score mittig in der gemeinsamen Kopfzeile.
  drawGameFrame(0, pongLives);

  display.fillRect(5, pongPlayerY - 7, 3, 14, SH110X_WHITE);
  display.fillRect(120, (int)pongAIY - 7, 3, 14, SH110X_WHITE);
  display.fillCircle((int)pongBallX, (int)pongBallY, 2, SH110X_WHITE);

  for (int y = 15; y < 62; y += 5) {
    display.drawPixel(64, y, SH110X_WHITE);
  }

  if (pongCountdown) {
    drawTransparentCountdown(pongCountdownStart, pongDX, 17);
  }

  display.display();
}
