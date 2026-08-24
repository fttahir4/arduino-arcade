#include "GameQuickDraw.h"
#include "Config.h"
#include "UiText.h"
#include <Arduino.h>
#include <stdio.h>
#include <stdlib.h>

namespace {

enum class State : uint8_t { WAIT, FIRE, FALSE_START, RESULT };

const float FIRE_TIMEOUT_MS = 1500.0f; // duels are fast — tighter than Reaction Timer
const float FALSE_START_MESSAGE_SECONDS = 1.0f;

State state;
float timer;
float elapsedMs;

float lastReactionMs = -1;
bool lastWasMiss = false;
bool lastWasNewBest = false;
float bestMs = -1;

float randomWaitDuration() {
  return 1.0f + (rand() % 2500) / 1000.0f; // 1.0 - 3.499s
}

void startRound() {
  state = State::WAIT;
  timer = randomWaitDuration();
}

void falseStart() {
  state = State::FALSE_START;
  timer = FALSE_START_MESSAGE_SECONDS;
}

// Reticle: an outline circle with a small solid dot in the middle,
// drawn while waiting/firing to give this some visual identity beyond
// text (per the pattern-language conventions: outline = neutral/idle).
void drawReticle(U8G2 &u8g2, int cy, bool armed) {
  const int cx = 32, r = 14;
  u8g2.drawCircle(cx, cy, r);
  if (armed) {
    u8g2.drawDisc(cx, cy, 3);
  } else {
    u8g2.drawCircle(cx, cy, 3);
  }
}

} // namespace

void GameQuickDraw::init() {
  srand((unsigned)millis() ^ 0xA5A5);
  bestMs = -1;
  startRound();
}

void GameQuickDraw::update(ButtonEvent evt, float dt) {
  switch (state) {
    case State::WAIT:
      if (evt == ButtonEvent::TAP) { falseStart(); return; }
      timer -= dt;
      if (timer <= 0) { state = State::FIRE; elapsedMs = 0; }
      break;

    case State::FIRE:
      elapsedMs += dt * 1000.0f;
      if (evt == ButtonEvent::TAP) {
        lastReactionMs = elapsedMs;
        lastWasMiss = false;
        lastWasNewBest = (bestMs < 0 || lastReactionMs < bestMs);
        if (lastWasNewBest) bestMs = lastReactionMs;
        state = State::RESULT;
      } else if (elapsedMs >= FIRE_TIMEOUT_MS) {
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

void GameQuickDraw::draw(U8G2 &u8g2) {
  char buf[24];

  u8g2.setFont(u8g2_font_4x6_tr);
  if (bestMs < 0) {
    u8g2.drawStr(4, 8, "BEST: --");
  } else {
    snprintf(buf, sizeof(buf), "BEST: %dms", (int)bestMs);
    u8g2.drawStr(4, 8, buf);
  }

  drawReticle(u8g2, 48, state == State::FIRE);

  u8g2.setFont(u8g2_font_6x10_tr);
  if (state == State::FALSE_START) {
    drawCentered(u8g2, 90, "TOO EARLY!", 6);
    u8g2.setFont(u8g2_font_4x6_tr);
    drawCentered(u8g2, 104, "wait for FIRE!", 4);
  } else if (state == State::RESULT) {
    if (lastWasMiss) {
      drawCentered(u8g2, 90, "TOO SLOW", 6);
    } else {
      snprintf(buf, sizeof(buf), "%d ms", (int)lastReactionMs);
      drawCentered(u8g2, 90, buf, 6);
      if (lastWasNewBest) {
        u8g2.setFont(u8g2_font_4x6_tr);
        drawCentered(u8g2, 102, "NEW BEST!", 4);
      }
    }
    u8g2.setFont(u8g2_font_4x6_tr);
    drawCentered(u8g2, DISPLAY_H - 4, "tap: again", 4);
  } else if (state == State::FIRE) {
    drawCentered(u8g2, 90, "FIRE!", 6);
  } else {
    u8g2.setFont(u8g2_font_4x6_tr);
    drawCentered(u8g2, 90, "wait...", 4);
  }
}
