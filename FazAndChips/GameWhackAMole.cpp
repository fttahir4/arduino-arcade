#include "GameWhackAMole.h"
#include "Config.h"
#include "UiText.h"
#include <Arduino.h>
#include <stdio.h>
#include <stdlib.h>

namespace {

enum class State : uint8_t { READY, PLAYING, RESULT };

const int HOLE_X[3] = { 14, 32, 50 };
const int HOLE_Y = 60;
const float SESSION_MS = 15000.0f;

State state;
float sessionRemainingMs;
bool moleUp;
int moleHole;
float phaseTimer;
int score;

int lastScore = 0;
bool lastWasNewBest = false;
int bestScore = 0;

float randomUpMs()   { return 500.0f + (rand() % 400); }   // 500-899ms
float randomDownMs() { return 400.0f + (rand() % 500); }   // 400-899ms

void popUp() {
  moleUp = true;
  moleHole = rand() % 3;
  phaseTimer = randomUpMs();
}

void goDown() {
  moleUp = false;
  phaseTimer = randomDownMs();
}

} // namespace

void GameWhackAMole::init() {
  srand((unsigned)millis() ^ 0xA0177);
  bestScore = 0;
  state = State::READY;
}

void GameWhackAMole::update(ButtonEvent evt, float dt) {
  switch (state) {
    case State::READY:
      if (evt == ButtonEvent::HOLD_SELECT) {
        sessionRemainingMs = SESSION_MS;
        score = 0;
        goDown();
        state = State::PLAYING;
      }
      break;

    case State::PLAYING:
      sessionRemainingMs -= dt * 1000.0f;
      phaseTimer -= dt * 1000.0f;

      if (evt == ButtonEvent::TAP && moleUp) {
        score++;
        goDown();
      } else if (phaseTimer <= 0) {
        if (moleUp) goDown(); else popUp();
      }

      if (sessionRemainingMs <= 0) {
        lastScore = score;
        lastWasNewBest = (lastScore > bestScore);
        if (lastWasNewBest) bestScore = lastScore;
        state = State::RESULT;
      }
      break;

    case State::RESULT:
      if (evt == ButtonEvent::TAP || evt == ButtonEvent::HOLD_SELECT) {
        state = State::READY;
      }
      break;
  }
}

void GameWhackAMole::draw(U8G2 &u8g2) {
  char buf[24];

  u8g2.setFont(u8g2_font_4x6_tr);
  snprintf(buf, sizeof(buf), "BEST: %d", bestScore);
  u8g2.drawStr(4, 8, buf);

  for (int i = 0; i < 3; i++) {
    bool up = (state == State::PLAYING) && moleUp && moleHole == i;
    if (up) {
      u8g2.drawDisc(HOLE_X[i], HOLE_Y, 8);
    } else {
      u8g2.drawCircle(HOLE_X[i], HOLE_Y, 8);
    }
  }

  u8g2.setFont(u8g2_font_4x6_tr);
  if (state == State::READY) {
    drawCentered(u8g2, 100, "hold: start", 4);
  } else if (state == State::PLAYING) {
    snprintf(buf, sizeof(buf), "score:%d  %.0fs", score, sessionRemainingMs / 1000.0f);
    drawCentered(u8g2, 16, buf, 4);
    drawCentered(u8g2, 100, "tap when up!", 4);
  } else { // RESULT
    u8g2.setFont(u8g2_font_5x8_tr);
    snprintf(buf, sizeof(buf), "score: %d", lastScore);
    drawCentered(u8g2, 90, buf, 5);
    if (lastWasNewBest) {
      u8g2.setFont(u8g2_font_4x6_tr);
      drawCentered(u8g2, 102, "NEW BEST!", 4);
    }
    u8g2.setFont(u8g2_font_4x6_tr);
    drawCentered(u8g2, DISPLAY_H - 2, "tap/hold: again", 4);
  }
}
