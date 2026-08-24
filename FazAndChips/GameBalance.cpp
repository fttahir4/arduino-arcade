#include "GameBalance.h"
#include "Config.h"
#include "UiText.h"
#include <Arduino.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

namespace {

enum class State : uint8_t { READY, PLAYING, RESULT };

const float LIMIT = 30.0f;      // value beyond this = tipped over
const float IMPULSE = 22.0f;    // velocity kick applied per tap
const float BASE_DRIFT_ACCEL = 18.0f;
const float DRIFT_RAMP_PER_SEC = 2.5f; // gets twitchier the longer you survive

State state;
float value;    // -LIMIT .. +LIMIT, 0 = centered
float velocity;
float survivedMs;

float lastSurvivedMs = -1;
bool lastWasNewBest = false;
float bestSurvivedMs = -1;

} // namespace

void GameBalance::init() {
  srand((unsigned)millis() ^ 0xBA1A);
  bestSurvivedMs = -1;
  state = State::READY;
}

void GameBalance::update(ButtonEvent evt, float dt) {
  switch (state) {
    case State::READY:
      if (evt == ButtonEvent::HOLD_SELECT) {
        value = 0;
        velocity = 0;
        survivedMs = 0;
        state = State::PLAYING;
      }
      break;

    case State::PLAYING: {
      survivedMs += dt * 1000.0f;

      float driftAccel = BASE_DRIFT_ACCEL + DRIFT_RAMP_PER_SEC * (survivedMs / 1000.0f);
      float randUnit = ((rand() % 2001) - 1000) / 1000.0f; // -1..1
      velocity += randUnit * driftAccel * dt;

      if (evt == ButtonEvent::TAP) {
        velocity += (value > 0) ? -IMPULSE : IMPULSE;
      }

      value += velocity * dt;

      if (value > LIMIT || value < -LIMIT) {
        if (value > LIMIT) value = LIMIT;
        if (value < -LIMIT) value = -LIMIT;
        lastSurvivedMs = survivedMs;
        lastWasNewBest = (bestSurvivedMs < 0 || lastSurvivedMs > bestSurvivedMs);
        if (lastWasNewBest) bestSurvivedMs = lastSurvivedMs;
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

void GameBalance::draw(U8G2 &u8g2) {
  char buf[24];

  u8g2.setFont(u8g2_font_4x6_tr);
  if (bestSurvivedMs < 0) {
    u8g2.drawStr(4, 8, "BEST: --");
  } else {
    snprintf(buf, sizeof(buf), "BEST: %.1fs", bestSurvivedMs / 1000.0f);
    u8g2.drawStr(4, 8, buf);
  }

  const int cx = 32, cy = 64;
  u8g2.drawHLine(cx - 28, cy, 56);
  u8g2.drawVLine(cx - 28, cy - 4, 8);
  u8g2.drawVLine(cx + 28, cy - 4, 8);

  if (state == State::PLAYING) {
    int nx = cx + (int)((value / LIMIT) * 28.0f);
    u8g2.drawBox(nx - 2, cy - 14, 4, 14);
    snprintf(buf, sizeof(buf), "%.1fs", survivedMs / 1000.0f);
    drawCentered(u8g2, 16, buf, 4);
    drawCentered(u8g2, 100, "tap to correct!", 4);
  } else if (state == State::READY) {
    u8g2.drawBox(cx - 2, cy - 14, 4, 14);
    u8g2.setFont(u8g2_font_4x6_tr);
    drawCentered(u8g2, 100, "hold: start", 4);
  } else { // RESULT
    u8g2.setFont(u8g2_font_5x8_tr);
    snprintf(buf, sizeof(buf), "%.1fs", lastSurvivedMs / 1000.0f);
    drawCentered(u8g2, 90, buf, 5);
    if (lastWasNewBest) {
      u8g2.setFont(u8g2_font_4x6_tr);
      drawCentered(u8g2, 102, "NEW BEST!", 4);
    }
    u8g2.setFont(u8g2_font_4x6_tr);
    drawCentered(u8g2, DISPLAY_H - 2, "tap/hold: again", 4);
  }
}
