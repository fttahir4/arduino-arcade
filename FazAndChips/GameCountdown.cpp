#include "GameCountdown.h"
#include "Config.h"
#include "UiText.h"
#include <Arduino.h>
#include <stdio.h>
#include <math.h>

namespace {

enum class State : uint8_t { READY, RUNNING, RESULT };

const float TARGET_MS = 3000.0f;
const float TIMEOUT_MS = 5000.0f; // total cap even for a very late tap

const int BAR_X = 22, BAR_Y = 26, BAR_W = 20, BAR_H = 70;

State state;
float elapsedMs;

float lastDiffMs = -1;
bool lastWasTimeout = false;
bool lastWasNewBest = false;
float bestDiffMs = -1;

} // namespace

void GameCountdown::init() {
  bestDiffMs = -1;
  state = State::READY;
}

void GameCountdown::update(ButtonEvent evt, float dt) {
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

void GameCountdown::draw(U8G2 &u8g2) {
  char buf[24];

  u8g2.setFont(u8g2_font_4x6_tr);
  if (bestDiffMs < 0) {
    u8g2.drawStr(4, 8, "BEST: --");
  } else {
    snprintf(buf, sizeof(buf), "BEST: %dms off", (int)bestDiffMs);
    u8g2.drawStr(4, 8, buf);
  }

  // Outline of the bar frame is always visible; solid fill drains from
  // the top down as elapsedMs approaches TARGET_MS, then stays empty.
  u8g2.drawFrame(BAR_X, BAR_Y, BAR_W, BAR_H);
  if (state == State::RUNNING || state == State::READY) {
    float frac = (state == State::READY) ? 1.0f : 1.0f - (elapsedMs / TARGET_MS);
    if (frac < 0) frac = 0;
    if (frac > 1) frac = 1;
    int fillH = (int)(frac * (BAR_H - 2));
    if (fillH > 0) {
      u8g2.drawBox(BAR_X + 1, BAR_Y + 1, BAR_W - 2, fillH);
    }
  }

  u8g2.setFont(u8g2_font_4x6_tr);
  if (state == State::READY) {
    drawCentered(u8g2, 112, "hold: start", 4);
  } else if (state == State::RUNNING) {
    drawCentered(u8g2, 112, "tap at empty!", 4);
  } else { // RESULT
    if (lastWasTimeout) {
      u8g2.setFont(u8g2_font_5x8_tr);
      drawCentered(u8g2, 106, "TOO LATE", 5);
    } else {
      // Kept short ("off:" not "off by") — can reach 4 digits and still
      // needs to fit centered on 64px.
      snprintf(buf, sizeof(buf), "off: %dms", (int)lastDiffMs);
      u8g2.setFont(u8g2_font_5x8_tr);
      drawCentered(u8g2, 106, buf, 5);
      if (lastWasNewBest) {
        u8g2.setFont(u8g2_font_4x6_tr);
        drawCentered(u8g2, 116, "NEW BEST!", 4);
      }
    }
    u8g2.setFont(u8g2_font_4x6_tr);
    drawCentered(u8g2, DISPLAY_H - 2, "tap/hold: again", 4);
  }
}
