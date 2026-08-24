#include "GameFastestFinger.h"
#include "Config.h"
#include "UiText.h"
#include <Arduino.h>
#include <stdio.h>

namespace {

enum class State : uint8_t { READY, RUNNING, RESULT };

const float WINDOW_MS = 5000.0f;

State state;
float remainingMs;
int tapCount;
int lastCount = 0;
bool lastWasNewBest = false;
int bestCount = 0;

} // namespace

void GameFastestFinger::init() {
  bestCount = 0;
  state = State::READY;
}

void GameFastestFinger::update(ButtonEvent evt, float dt) {
  switch (state) {
    case State::READY:
      if (evt == ButtonEvent::HOLD_SELECT) {
        state = State::RUNNING;
        remainingMs = WINDOW_MS;
        tapCount = 0;
      }
      break;

    case State::RUNNING:
      remainingMs -= dt * 1000.0f;
      if (evt == ButtonEvent::TAP) {
        tapCount++;
      }
      if (remainingMs <= 0) {
        lastCount = tapCount;
        lastWasNewBest = (lastCount > bestCount);
        if (lastWasNewBest) bestCount = lastCount;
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

void GameFastestFinger::draw(U8G2 &u8g2) {
  char buf[24];

  u8g2.setFont(u8g2_font_4x6_tr);
  snprintf(buf, sizeof(buf), "BEST: %d taps", bestCount);
  u8g2.drawStr(4, 8, buf);

  u8g2.setFont(u8g2_font_6x10_tr);
  if (state == State::READY) {
    drawCentered(u8g2, 40, "TAP AS", 6);
    drawCentered(u8g2, 54, "FAST AS", 6);
    drawCentered(u8g2, 68, "YOU CAN", 6);
    u8g2.setFont(u8g2_font_4x6_tr);
    drawCentered(u8g2, 100, "5 seconds", 4);
    drawCentered(u8g2, 112, "hold: start", 4);
  } else if (state == State::RUNNING) {
    snprintf(buf, sizeof(buf), "%d", tapCount);
    drawCentered(u8g2, 55, buf, 6);
    u8g2.setFont(u8g2_font_4x6_tr);
    snprintf(buf, sizeof(buf), "%.1fs left", remainingMs / 1000.0f);
    drawCentered(u8g2, 75, buf, 4);
  } else { // RESULT
    snprintf(buf, sizeof(buf), "%d taps", lastCount);
    drawCentered(u8g2, 55, buf, 6);
    if (lastWasNewBest) {
      u8g2.setFont(u8g2_font_4x6_tr);
      drawCentered(u8g2, 68, "NEW BEST!", 4);
    }
    u8g2.setFont(u8g2_font_4x6_tr);
    drawCentered(u8g2, DISPLAY_H - 2, "tap/hold: again", 4);
  }
}
