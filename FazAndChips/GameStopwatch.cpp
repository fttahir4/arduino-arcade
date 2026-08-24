#include "GameStopwatch.h"
#include "Config.h"
#include "UiText.h"
#include <Arduino.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

namespace {

enum class State : uint8_t { READY, RUNNING, RESULT };

State state;
float elapsedMs;
float targetMs;

float lastDiffMs = -1;
bool lastWasNewBest = false;
float bestDiffMs = -1;

float randomTargetMs() {
  // A "nice" round target between 3.0s and 6.0s, in 500ms steps.
  int steps = rand() % 7; // 0..6 -> 3000..6000
  return 3000.0f + steps * 500.0f;
}

} // namespace

void GameStopwatch::init() {
  srand((unsigned)millis() ^ 0x5EED);
  bestDiffMs = -1;
  state = State::READY;
  targetMs = randomTargetMs();
}

void GameStopwatch::update(ButtonEvent evt, float dt) {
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
        lastDiffMs = fabsf(elapsedMs - targetMs);
        lastWasNewBest = (bestDiffMs < 0 || lastDiffMs < bestDiffMs);
        if (lastWasNewBest) bestDiffMs = lastDiffMs;
        state = State::RESULT;
      } else if (elapsedMs >= targetMs + 4000.0f) {
        // Ran way past target with no tap — call it and move on.
        lastDiffMs = fabsf(elapsedMs - targetMs);
        lastWasNewBest = false;
        state = State::RESULT;
      }
      break;

    case State::RESULT:
      if (evt == ButtonEvent::TAP || evt == ButtonEvent::HOLD_SELECT) {
        targetMs = randomTargetMs();
        state = State::READY;
      }
      break;
  }
}

void GameStopwatch::draw(U8G2 &u8g2) {
  char buf[24];

  u8g2.setFont(u8g2_font_4x6_tr);
  if (bestDiffMs < 0) {
    u8g2.drawStr(4, 8, "BEST: --");
  } else {
    snprintf(buf, sizeof(buf), "BEST: %dms off", (int)bestDiffMs);
    u8g2.drawStr(4, 8, buf);
  }

  snprintf(buf, sizeof(buf), "TARGET: %dms", (int)targetMs);
  u8g2.drawStr(4, 20, buf);

  u8g2.setFont(u8g2_font_6x10_tr);
  if (state == State::READY) {
    snprintf(buf, sizeof(buf), "%d", 0);
    drawCentered(u8g2, 60, buf, 6);
    u8g2.setFont(u8g2_font_4x6_tr);
    drawCentered(u8g2, 90, "hold: start", 4);
  } else if (state == State::RUNNING) {
    snprintf(buf, sizeof(buf), "%d", (int)elapsedMs);
    drawCentered(u8g2, 60, buf, 6);
    u8g2.setFont(u8g2_font_4x6_tr);
    drawCentered(u8g2, 90, "tap: stop", 4);
  } else { // RESULT
    // Kept short ("off:" not "off by") since this can reach 4 digits
    // (e.g. "off: 4000ms") and still needs to fit centered on 64px.
    snprintf(buf, sizeof(buf), "off: %dms", (int)lastDiffMs);
    u8g2.setFont(u8g2_font_5x8_tr);
    drawCentered(u8g2, 60, buf, 5);
    if (lastWasNewBest) {
      u8g2.setFont(u8g2_font_4x6_tr);
      drawCentered(u8g2, 72, "NEW BEST!", 4);
    }
    u8g2.setFont(u8g2_font_4x6_tr);
    drawCentered(u8g2, DISPLAY_H - 2, "tap/hold: again", 4);
  }
}
