#include "GameStopBar.h"
#include "Config.h"
#include "UiText.h"
#include <Arduino.h>
#include <stdio.h>
#include <math.h>

namespace {

enum class State : uint8_t { READY, PLAYING, RESULT };

const int BAR_Y_MIN = 20, BAR_Y_MAX = 100, BAR_X = 32;
const float PERIOD_MS = 1000.0f;
const int START_ZONE_HALF_H = 10;
const int MIN_ZONE_HALF_H = 3;
const float TIMEOUT_MS = 10000.0f;

State state;
float elapsedMs;
int roundNum;
int zoneHalfH;

int lastRoundsCleared = 0;
bool lastWasNewBest = false;
int bestRoundsCleared = 0;

int markerY(float t) {
  float half = PERIOD_MS / 2.0f;
  float m = fmodf(t, PERIOD_MS);
  float frac;
  if (m < half) frac = m / half;
  else frac = 1.0f - (m - half) / half;
  return BAR_Y_MIN + (int)(frac * (BAR_Y_MAX - BAR_Y_MIN));
}

void startRound() {
  elapsedMs = 0;
}

} // namespace

void GameStopBar::init() {
  bestRoundsCleared = 0;
  state = State::READY;
}

void GameStopBar::update(ButtonEvent evt, float dt) {
  switch (state) {
    case State::READY:
      if (evt == ButtonEvent::HOLD_SELECT) {
        roundNum = 1;
        zoneHalfH = START_ZONE_HALF_H;
        startRound();
        state = State::PLAYING;
      }
      break;

    case State::PLAYING: {
      elapsedMs += dt * 1000.0f;
      int center = (BAR_Y_MIN + BAR_Y_MAX) / 2;
      if (evt == ButtonEvent::TAP) {
        int y = markerY(elapsedMs);
        int diffY = y - center;
        if (diffY < 0) diffY = -diffY;
        if (diffY <= zoneHalfH) {
          // Cleared this round — get a little harder and go again.
          roundNum++;
          zoneHalfH = zoneHalfH - 1;
          if (zoneHalfH < MIN_ZONE_HALF_H) zoneHalfH = MIN_ZONE_HALF_H;
          startRound();
        } else {
          lastRoundsCleared = roundNum - 1;
          lastWasNewBest = (lastRoundsCleared > bestRoundsCleared);
          if (lastWasNewBest) bestRoundsCleared = lastRoundsCleared;
          state = State::RESULT;
        }
      } else if (elapsedMs >= TIMEOUT_MS) {
        lastRoundsCleared = roundNum - 1;
        lastWasNewBest = (lastRoundsCleared > bestRoundsCleared);
        if (lastWasNewBest) bestRoundsCleared = lastRoundsCleared;
        state = State::RESULT;
      }
      break;
    }

    case State::RESULT:
      if (evt == ButtonEvent::TAP || evt == ButtonEvent::HOLD_SELECT) {
        state = State::READY;
      }
      break;
  }
}

void GameStopBar::draw(U8G2 &u8g2) {
  char buf[24];

  u8g2.setFont(u8g2_font_4x6_tr);
  snprintf(buf, sizeof(buf), "BEST: %d rounds", bestRoundsCleared);
  u8g2.drawStr(4, 8, buf);

  u8g2.drawVLine(BAR_X, BAR_Y_MIN, BAR_Y_MAX - BAR_Y_MIN);
  int center = (BAR_Y_MIN + BAR_Y_MAX) / 2;

  if (state == State::PLAYING) {
    u8g2.drawFrame(BAR_X - 6, center - zoneHalfH, 12, zoneHalfH * 2);
    int y = markerY(elapsedMs);
    u8g2.drawDisc(BAR_X, y, 4);
    u8g2.setFont(u8g2_font_4x6_tr);
    snprintf(buf, sizeof(buf), "round %d", roundNum);
    u8g2.drawStr(4, 16, buf);
    drawCentered(u8g2, 116, "tap in the box!", 4);
  } else if (state == State::READY) {
    u8g2.drawFrame(BAR_X - 6, center - START_ZONE_HALF_H, 12, START_ZONE_HALF_H * 2);
    u8g2.setFont(u8g2_font_4x6_tr);
    drawCentered(u8g2, 116, "hold: start", 4);
  } else { // RESULT
    u8g2.drawFrame(BAR_X - 6, center - zoneHalfH, 12, zoneHalfH * 2);
    u8g2.setFont(u8g2_font_5x8_tr);
    snprintf(buf, sizeof(buf), "%d rounds", lastRoundsCleared);
    drawCentered(u8g2, 60, buf, 5);
    if (lastWasNewBest) {
      u8g2.setFont(u8g2_font_4x6_tr);
      drawCentered(u8g2, 72, "NEW BEST!", 4);
    }
    u8g2.setFont(u8g2_font_4x6_tr);
    drawCentered(u8g2, 116, "tap/hold: again", 4);
  }
}
