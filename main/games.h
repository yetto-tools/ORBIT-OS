// ORBIT OS 2.0: interfaz de cada juego (init / update / draw) y la cuenta atras compartida.
#pragma once

void initSnake();    void updateSnake();    void drawSnake();
void initTetris();   void updateTetris();   void drawTetris();
void initInvaders(); void updateInvaders(); void drawInvaders();
void initBreakout(); void updateBreakout(); void drawBreakout();
void initMaze();     void updateMaze();     void drawMaze();
void initFlappy();   void updateFlappy();   void drawFlappy();
void initDino();     void updateDino();     void drawDino();
void initPong();     void updatePong();     void drawPong();

// cuenta atras (countdown.cpp), usada por Breakout y Pong
extern const unsigned long COUNTDOWN_DURATION;
extern bool breakoutCountdown, pongCountdown;
extern unsigned long breakoutCountdownStart, pongCountdownStart;
void startBreakoutCountdown();
void startPongCountdown();
void drawTransparentCountdown(unsigned long startTime, float dx, int y);
