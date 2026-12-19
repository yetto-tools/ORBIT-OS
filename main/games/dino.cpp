// ORBIT OS 2.0 - DINO RUNNER
#include "orbit.h"
#include "games.h"

// =====================================================
// DINO RUNNER - GEOMETRY DASH STYLE
// =====================================================

float dinoY;                 // Oberkante des Quadrats
float dinoVelocity;
float dinoSpeed;

struct SpikeGroup {
  float x;
  byte count;
  byte heights[3];
  float spacing;
  bool scored;
};

SpikeGroup spikeGroups[3];
const int DINO_X = 15;
const int DINO_SIZE = 7;
const int DINO_GROUND = 56;

unsigned long dinoTimer;
unsigned long dinoStartTime;

const float DINO_START_SPEED = 2.0f;
const float DINO_MAX_SPEED = 3.3f;
const float DINO_SPEED_INCREASE_PER_SECOND = 0.06f;

void createSpikeGroup(int index, float x) {
  spikeGroups[index].x = x;
  spikeGroups[index].count = random(1, 4);
  spikeGroups[index].spacing = random(7, 12);
  spikeGroups[index].scored = false;

  for (int i = 0; i < 3; i++) {
    spikeGroups[index].heights[i] =
      (i < spikeGroups[index].count) ? random(7, 14) : 0;
  }
}

void initDino() {
  dinoY = DINO_GROUND - DINO_SIZE;
  dinoVelocity = 0;
  dinoSpeed = DINO_START_SPEED;
  dinoStartTime = millis();

  createSpikeGroup(0, 132);
  createSpikeGroup(1, 132 + random(65, 90));
  createSpikeGroup(2, 132 + random(145, 185));

  dinoTimer = millis();
}

void updateDino() {
  // Kleiner, kontrollierter Sprung; erneutes Drücken in der Luft ignoriert.
  if (pressed(4) && dinoY >= DINO_GROUND - DINO_SIZE - 0.5f) {
    dinoVelocity = -2.65f;
    playSound(760, 35);
  }

  if (millis() - dinoTimer < 25) return;
  dinoTimer = millis();

  dinoVelocity += 0.17f;
  dinoY += dinoVelocity;

  if (dinoY >= DINO_GROUND - DINO_SIZE) {
    dinoY = DINO_GROUND - DINO_SIZE;
    dinoVelocity = 0;
  }

  // Die Laufgeschwindigkeit steigt anhand der Rundenzeit, nicht des Punktestands.
  float elapsedSeconds = (millis() - dinoStartTime) / 1000.0f;
  dinoSpeed = min(DINO_MAX_SPEED,
                  DINO_START_SPEED +
                  elapsedSeconds * DINO_SPEED_INCREASE_PER_SECOND);

  for (int i = 0; i < 3; i++) {
    SpikeGroup &g = spikeGroups[i];
    g.x -= dinoSpeed;

    float groupWidth = (g.count - 1) * g.spacing + 8;
    if (g.x + groupWidth < 0) {
      float rightmost = 0;
      for (int j = 0; j < 3; j++) {
        if (j != i) {
          float otherWidth = (spikeGroups[j].count - 1) *
                             spikeGroups[j].spacing + 8;
          rightmost = max(rightmost, spikeGroups[j].x + otherWidth);
        }
      }
      g.x = rightmost + random(48, 82);
      createSpikeGroup(i, g.x);
    }

    if (!g.scored && g.x + groupWidth < DINO_X) {
      g.scored = true;
      gameScore++;
      soundPoint();
    }

    // Näherungsweise Dreieckskollision: enger als die gesamte Spike-Gruppe.
    for (int k = 0; k < g.count; k++) {
      int sx = (int)(g.x + k * g.spacing);
      int h = g.heights[k];
      int playerLeft = DINO_X;
      int playerRight = DINO_X + DINO_SIZE - 1;
      int playerTop = (int)dinoY;
      int playerBottom = (int)dinoY + DINO_SIZE - 1;
      int spikeLeft = sx + 1;
      int spikeRight = sx + 6;
      int spikeTop = DINO_GROUND - h;

      if (playerRight > spikeLeft && playerLeft < spikeRight &&
          playerBottom >= spikeTop + 2 && playerTop < DINO_GROUND) {
        finishGame();
        return;
      }
    }
  }
}

void drawDino() {
  drawGameFrame();

  // Durchgehender weißer Bodenblock; die Oberkante bleibt bei DINO_GROUND.
  display.fillRect(3, DINO_GROUND, 122, 7, SH110X_WHITE);

  // Geometrische Spielfigur
  display.fillRect(DINO_X, (int)dinoY, DINO_SIZE, DINO_SIZE, SH110X_WHITE);
  display.drawPixel(DINO_X + 5, (int)dinoY + 2, SH110X_BLACK);

  // Zufällige Gruppen aus ein bis drei unterschiedlich hohen Spikes
  for (int i = 0; i < 3; i++) {
    SpikeGroup &g = spikeGroups[i];
    for (int k = 0; k < g.count; k++) {
      int sx = (int)(g.x + k * g.spacing);
      int h = g.heights[k];
      display.fillTriangle(
        sx, DINO_GROUND,
        sx + 4, DINO_GROUND - h,
        sx + 8, DINO_GROUND,
        SH110X_WHITE
      );
    }
  }

  display.display();
}
