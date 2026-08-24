#include "GameOneSecond.h"
#include "Config.h"
#include "UiText.h"
#include <Arduino.h>
#include <stdio.h>
#include <math.h>

namespace {

enum class State : uint8_t { READY, RUNNING, RESULT };

const float TARGET_MS = 1000.0f;
const float TIMEOUT_MS = 5000.0f; // auto-fail if nobody taps for way too long

State state;
float elapsedMs;

float lastDiffMs = -1;
bool lastWasTimeout = false;
bool lastWasNewBest = false;
float bestDiffMs = -1; // smallest |elapsed - 1000ms| this session

} // namespace

void GameOneSecond::init() {
  bestDiffMs = -1;
  state = State::READY;
}

void GameOneSecond::update(ButtonEvent evt, float dt) {
  switch (state) {
    case State::READY:
      if (evt == ButtonEvent::HOLD_SELECT) {
        state = State::RUNNING;
        elapsedMs = 0;
      }
      break;

    case State::RUNNING:
      elapsedMs += dt * 1000.0f;
      if (evt == ButtonEvent::TAP) {
        lastDiffMs = fabsf(elapsedMs - TARGET_MS);
        lastWasTimeout = false;
        lastWasNewBest = (bestDiffMs < 0 || lastDiffMs < bestDiffMs);
        if (lastWasNewBest) bestDiffMs = lastDiffMs;
        state = State::RESULT;
      } else if (elapsedMs >= TIMEOUT_MS) {
        lastWasTimeout = true;
        lastWasNewBest = false;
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

void GameOneSecond::draw(U8G2 &u8g2) {
  char buf[24];

  u8g2.setFont(u8g2_font_4x6_tr);
  if (bestDiffMs < 0) {
    u8g2.drawStr(4, 8, "BEST: --");
  } else {
    snprintf(buf, sizeof(buf), "BEST: %dms off", (int)bestDiffMs);
    u8g2.drawStr(4, 8, buf);
  }

  u8g2.setFont(u8g2_font_6x10_tr);
  drawCentered(u8g2, 40, "TAP AT", 6);
  drawCentered(u8g2, 54, "1.0 SEC", 6);

  if (state == State::READY) {
    u8g2.setFont(u8g2_font_4x6_tr);
    drawCentered(u8g2, 90, "hold: start", 4);
  } else if (state == State::RUNNING) {
    // Deliberately no visible timer here — that's the whole point.
    u8g2.setFont(u8g2_font_5x8_tr);
    drawCentered(u8g2, 90, "...", 5);
  } else { // RESULT
    if (lastWasTimeout) {
      u8g2.setFont(u8g2_font_5x8_tr);
      drawCentered(u8g2, 90, "TOO LATE", 5);
    } else {
      // Kept short ("off:" not "off by") — can reach 4 digits and still
      // needs to fit centered on 64px.
      snprintf(buf, sizeof(buf), "off: %dms", (int)lastDiffMs);
      u8g2.setFont(u8g2_font_5x8_tr);
      drawCentered(u8g2, 90, buf, 5);
      if (lastWasNewBest) {
        u8g2.setFont(u8g2_font_4x6_tr);
        drawCentered(u8g2, 102, "NEW BEST!", 4);
      }
    }
    u8g2.setFont(u8g2_font_4x6_tr);
    drawCentered(u8g2, DISPLAY_H - 4, "tap/hold: again", 4);
  }
}
