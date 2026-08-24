#include "GameAvoidRed.h"
#include "Config.h"
#include "UiText.h"
#include <Arduino.h>
#include <stdio.h>
#include <stdlib.h>

namespace {

enum class State : uint8_t { READY, PLAYING, RESULT };

const int LANE_X[2] = { 16, 48 };
const int PLAYER_Y = 112;
const int ROW_TOLERANCE = 6; // how close to PLAYER_Y counts as "arrived"
const float START_SPEED = 55.0f; // px/sec
const float SPEED_MULT = 1.08f;
const float MAX_SPEED = 160.0f;
const int DASH_LEN = 4;

State state;
int playerLane;
int hazardLane;
float hazardY;
float speed;
int score;

int lastScore = 0;
bool lastWasNewBest = false;
int bestScore = 0;

bool isDashMark(int x, int y) { return ((x + y) / DASH_LEN) % 2 == 0; }

void drawHazardBox(U8G2 &u8g2, int x, int y) {
  const int w = 20, h = 10;
  for (int j = 0; j < h; j++) {
    for (int i = 0; i < w; i++) {
      bool border = (i < 2 || i >= w - 2 || j < 2 || j >= h - 2);
      bool on = border && isDashMark(i, j);
      u8g2.setDrawColor(on ? 1 : 0);
      u8g2.drawPixel(x - w / 2 + i, y - h / 2 + j);
    }
  }
  u8g2.setDrawColor(1);
}

void spawnHazard() {
  hazardLane = rand() % 2;
  hazardY = 6;
}

} // namespace

void GameAvoidRed::init() {
  srand((unsigned)millis() ^ 0x4EDD);
  bestScore = 0;
  state = State::READY;
}

void GameAvoidRed::update(ButtonEvent evt, float dt) {
  switch (state) {
    case State::READY:
      if (evt == ButtonEvent::HOLD_SELECT) {
        playerLane = 0;
        speed = START_SPEED;
        score = 0;
        spawnHazard();
        state = State::PLAYING;
      }
      break;

    case State::PLAYING:
      if (evt == ButtonEvent::TAP) {
        playerLane = 1 - playerLane;
      }
      hazardY += speed * dt;
      if (hazardY >= PLAYER_Y - ROW_TOLERANCE) {
        if (hazardLane == playerLane) {
          lastScore = score;
          lastWasNewBest = (lastScore > bestScore);
          if (lastWasNewBest) bestScore = lastScore;
          state = State::RESULT;
        } else {
          score++;
          speed *= SPEED_MULT;
          if (speed > MAX_SPEED) speed = MAX_SPEED;
          spawnHazard();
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

void GameAvoidRed::draw(U8G2 &u8g2) {
  char buf[24];

  u8g2.setFont(u8g2_font_4x6_tr);
  snprintf(buf, sizeof(buf), "BEST: %d", bestScore);
  u8g2.drawStr(4, 8, buf);

  // Two lane guides.
  u8g2.drawVLine(LANE_X[0] - 12, 16, 100);
  u8g2.drawVLine(LANE_X[0] + 12, 16, 100);
  u8g2.drawVLine(LANE_X[1] + 12, 16, 100);

  if (state == State::PLAYING) {
    drawHazardBox(u8g2, LANE_X[hazardLane], (int)hazardY);
    u8g2.drawDisc(LANE_X[playerLane], PLAYER_Y, 5);
    snprintf(buf, sizeof(buf), "score: %d", score);
    u8g2.drawStr(4, 16, buf);
  } else if (state == State::READY) {
    u8g2.drawDisc(LANE_X[0], PLAYER_Y, 5);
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
