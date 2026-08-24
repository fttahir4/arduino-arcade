#include "GameReactionTimer.h"
#include "Config.h"
#include "UiText.h"
#include <Arduino.h>
#include <stdio.h>
#include <stdlib.h>

namespace {

enum class State : uint8_t { WAIT, GO, FALSE_START, RESULT };

const float GO_TIMEOUT_MS = 3000.0f;
const float FALSE_START_MESSAGE_SECONDS = 1.2f;

State state;
float timer;
float elapsedMs;

float lastReactionMs = -1;
bool lastWasMiss = false;
bool lastWasNewBest = false;
float bestMs = -1;

float randomWaitDuration() {
  return 1.2f + (rand() % 2800) / 1000.0f; // 1.2 - 3.999s
}

void startRound() {
  state = State::WAIT;
  timer = randomWaitDuration();
}

void falseStart() {
  state = State::FALSE_START;
  timer = FALSE_START_MESSAGE_SECONDS;
}

} // namespace

void GameReactionTimer::init() {
  srand((unsigned)millis());
  bestMs = -1;
  startRound();
}

void GameReactionTimer::update(ButtonEvent evt, float dt) {
  switch (state) {
    case State::WAIT:
      if (evt == ButtonEvent::TAP) { falseStart(); return; }
      timer -= dt;
      if (timer <= 0) { state = State::GO; elapsedMs = 0; }
      break;

    case State::GO:
      elapsedMs += dt * 1000.0f;
      if (evt == ButtonEvent::TAP) {
        lastReactionMs = elapsedMs;
        lastWasMiss = false;
        lastWasNewBest = (bestMs < 0 || lastReactionMs < bestMs);
        if (lastWasNewBest) bestMs = lastReactionMs;
        state = State::RESULT;
      } else if (elapsedMs >= GO_TIMEOUT_MS) {
        lastWasMiss = true;
        lastWasNewBest = false;
        state = State::RESULT;
      }
      break;

    case State::FALSE_START:
      timer -= dt;
      if (timer <= 0) startRound();
      break;

    case State::RESULT:
      if (evt == ButtonEvent::TAP || evt == ButtonEvent::HOLD_SELECT) {
        startRound();
      }
      break;
  }
}

void GameReactionTimer::draw(U8G2 &u8g2) {
  char buf[24];

  u8g2.setFont(u8g2_font_4x6_tr);
  if (bestMs < 0) {
    u8g2.drawStr(4, 8, "BEST: --");
  } else {
    snprintf(buf, sizeof(buf), "BEST: %dms", (int)bestMs);
    u8g2.drawStr(4, 8, buf);
  }

  u8g2.setFont(u8g2_font_6x10_tr);
  if (state == State::FALSE_START) {
    drawCentered(u8g2, 60, "TOO SOON!", 6);
    u8g2.setFont(u8g2_font_4x6_tr);
    drawCentered(u8g2, 76, "wait for it", 4);
  } else if (state == State::RESULT) {
    if (lastWasMiss) {
      drawCentered(u8g2, 60, "MISSED", 6);
    } else {
      snprintf(buf, sizeof(buf), "%d ms", (int)lastReactionMs);
      drawCentered(u8g2, 60, buf, 6);
      if (lastWasNewBest) {
        u8g2.setFont(u8g2_font_4x6_tr);
        drawCentered(u8g2, 72, "NEW BEST!", 4);
      }
    }
    u8g2.setFont(u8g2_font_4x6_tr);
    drawCentered(u8g2, DISPLAY_H - 4, "tap: again", 4);
  } else if (state == State::GO) {
    drawCentered(u8g2, 60, "GO!", 6);
  } else {
    drawCentered(u8g2, 60, "WAIT...", 6);
  }
}
