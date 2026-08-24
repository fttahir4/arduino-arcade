#include "GameCatch.h"
#include "Config.h"
#include "UiText.h"
#include <Arduino.h>
#include <stdio.h>
#include <stdlib.h>

namespace {

enum class State : uint8_t { READY, PLAYING, RESULT };

const int LANE_X[3] = { 12, 32, 52 };
const int CATCHER_Y = 112;
const int ROW_TOLERANCE = 6;
const float START_SPEED = 50.0f;
const float SPEED_MULT = 1.05f;
const float MAX_SPEED = 130.0f;
const int START_LIVES = 3;

State state;
int catcherLane;
int fallingLane;
float fallingY;
float speed;
int score;
int lives;

int lastScore = 0;
bool lastWasNewBest = false;
int bestScore = 0;

void spawnObject() {
  fallingLane = rand() % 3;
  fallingY = 6;
}

} // namespace

void GameCatch::init() {
  srand((unsigned)millis() ^ 0x1CA7C4);
  bestScore = 0;
  state = State::READY;
}

void GameCatch::update(ButtonEvent evt, float dt) {
  switch (state) {
    case State::READY:
      if (evt == ButtonEvent::HOLD_SELECT) {
        catcherLane = 1;
        speed = START_SPEED;
        score = 0;
        lives = START_LIVES;
        spawnObject();
        state = State::PLAYING;
      }
      break;

    case State::PLAYING:
      if (evt == ButtonEvent::TAP) {
        catcherLane = (catcherLane + 1) % 3;
      }
      fallingY += speed * dt;
      if (fallingY >= CATCHER_Y - ROW_TOLERANCE) {
        if (fallingLane == catcherLane) {
          score++;
          speed *= SPEED_MULT;
          if (speed > MAX_SPEED) speed = MAX_SPEED;
          spawnObject();
        } else {
          lives--;
          if (lives <= 0) {
            lastScore = score;
            lastWasNewBest = (lastScore > bestScore);
            if (lastWasNewBest) bestScore = lastScore;
            state = State::RESULT;
          } else {
            spawnObject();
          }
        }
      }
      break;

    case State::RESULT:
      if (evt == ButtonEvent::TAP || evt == ButtonEvent::HOLD_SELECT) {
        state = State::READY;
      }
      break;
  }
}

void GameCatch::draw(U8G2 &u8g2) {
  char buf[24];

  u8g2.setFont(u8g2_font_4x6_tr);
  snprintf(buf, sizeof(buf), "BEST: %d", bestScore);
  u8g2.drawStr(4, 8, buf);

  for (int i = 0; i < 4; i++) {
    int x = 2 + i * 20;
    u8g2.drawVLine(x, 16, 100);
  }

  if (state == State::PLAYING) {
    u8g2.drawBox(LANE_X[fallingLane] - 4, (int)fallingY - 4, 8, 8);
    u8g2.drawFrame(LANE_X[catcherLane] - 8, CATCHER_Y - 3, 16, 6);
    snprintf(buf, sizeof(buf), "score:%d lives:%d", score, lives);
    u8g2.drawStr(2, 16, buf);
  } else if (state == State::READY) {
    u8g2.drawFrame(LANE_X[1] - 8, CATCHER_Y - 3, 16, 6);
    u8g2.setFont(u8g2_font_4x6_tr);
    drawCentered(u8g2, 120, "hold: start", 4);
  } else { // RESULT
    u8g2.setFont(u8g2_font_5x8_tr);
    snprintf(buf, sizeof(buf), "score: %d", lastScore);
    drawCentered(u8g2, 60, buf, 5);
    if (lastWasNewBest) {
      u8g2.setFont(u8g2_font_4x6_tr);
      drawCentered(u8g2, 72, "NEW BEST!", 4);
    }
    u8g2.setFont(u8g2_font_4x6_tr);
    drawCentered(u8g2, 120, "tap/hold: again", 4);
  }
}
