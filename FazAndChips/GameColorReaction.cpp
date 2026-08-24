#include "GameColorReaction.h"
#include "Config.h"
#include "UiText.h"
#include <Arduino.h>
#include <stdio.h>
#include <stdlib.h>

namespace {

enum class PatType : uint8_t { SOLID, OUTLINE, STRIPES, CHECKER, COUNT };
const char* kPatNames[] = { "SOLID", "OUTLINE", "STRIPES", "CHECKER" };

enum class State : uint8_t { READY, PLAYING, RESULT };

const int BOX_X = 10, BOX_Y = 40, BOX_W = 44, BOX_H = 44;
const float CYCLE_MS = 650.0f;

State state;
PatType target;
PatType current;
float cycleTimer;
float elapsedSinceCue; // reaction clock, valid only while current == target

float lastReactionMs = -1;
bool lastWasWrongTap = false;
bool lastWasMiss = false;
bool lastWasNewBest = false;
float bestMs = -1;

void drawPattern(U8G2 &u8g2, PatType t) {
  if (t == PatType::OUTLINE) {
    u8g2.setDrawColor(1);
    u8g2.drawFrame(BOX_X, BOX_Y, BOX_W, BOX_H);
    return;
  }
  for (int y = 0; y < BOX_H; y++) {
    for (int x = 0; x < BOX_W; x++) {
      bool on;
      switch (t) {
        case PatType::SOLID:   on = true; break;
        case PatType::STRIPES: on = (y / 4) % 2 == 0; break;
        case PatType::CHECKER: on = (x + y) % 2 == 0; break;
        default:                on = false; break;
      }
      u8g2.setDrawColor(on ? 1 : 0);
      u8g2.drawPixel(BOX_X + x, BOX_Y + y);
    }
  }
  u8g2.setDrawColor(1);
  u8g2.drawFrame(BOX_X, BOX_Y, BOX_W, BOX_H);
}

void nextCycle() {
  current = (PatType)(rand() % (int)PatType::COUNT);
  cycleTimer = CYCLE_MS;
  elapsedSinceCue = 0;
}

} // namespace

void GameColorReaction::init() {
  srand((unsigned)millis() ^ 0xC0107);
  bestMs = -1;
  state = State::READY;
}

void GameColorReaction::update(ButtonEvent evt, float dt) {
  switch (state) {
    case State::READY:
      if (evt == ButtonEvent::HOLD_SELECT) {
        target = (PatType)(rand() % (int)PatType::COUNT);
        nextCycle();
        state = State::PLAYING;
      }
      break;

    case State::PLAYING:
      cycleTimer -= dt * 1000.0f;
      elapsedSinceCue += dt * 1000.0f;
      if (evt == ButtonEvent::TAP) {
        if (current == target) {
          lastReactionMs = elapsedSinceCue;
          lastWasWrongTap = false;
          lastWasMiss = false;
          lastWasNewBest = (bestMs < 0 || lastReactionMs < bestMs);
          if (lastWasNewBest) bestMs = lastReactionMs;
        } else {
          lastWasWrongTap = true;
          lastWasMiss = false;
          lastWasNewBest = false;
        }
        state = State::RESULT;
      } else if (cycleTimer <= 0) {
        if (current == target) {
          // Target came up and nobody tapped in time.
          lastWasWrongTap = false;
          lastWasMiss = true;
          lastWasNewBest = false;
          state = State::RESULT;
        } else {
          nextCycle();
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

void GameColorReaction::draw(U8G2 &u8g2) {
  char buf[24];

  u8g2.setDrawColor(1);
  u8g2.setFont(u8g2_font_4x6_tr);
  if (bestMs < 0) {
    u8g2.drawStr(4, 8, "BEST: --");
  } else {
    snprintf(buf, sizeof(buf), "BEST: %dms", (int)bestMs);
    u8g2.drawStr(4, 8, buf);
  }

  if (state != State::READY) {
    snprintf(buf, sizeof(buf), "TARGET: %s", kPatNames[(int)target]);
    u8g2.drawStr(4, 16, buf);
  }

  if (state == State::PLAYING) {
    drawPattern(u8g2, current);
  } else {
    u8g2.setDrawColor(1);
    u8g2.drawFrame(BOX_X, BOX_Y, BOX_W, BOX_H);
  }

  u8g2.setDrawColor(1);
  u8g2.setFont(u8g2_font_4x6_tr);
  if (state == State::READY) {
    drawCentered(u8g2, 100, "tap only on the", 4);
    drawCentered(u8g2, 108, "target pattern", 4);
    drawCentered(u8g2, 120, "hold: start", 4);
  } else if (state == State::RESULT) {
    u8g2.setFont(u8g2_font_5x8_tr);
    if (lastWasWrongTap) {
      drawCentered(u8g2, 100, "WRONG TAP", 5);
    } else if (lastWasMiss) {
      drawCentered(u8g2, 100, "MISSED", 5);
    } else {
      snprintf(buf, sizeof(buf), "%d ms", (int)lastReactionMs);
      drawCentered(u8g2, 100, buf, 5);
    }
    u8g2.setFont(u8g2_font_4x6_tr);
    if (lastWasNewBest) drawCentered(u8g2, 112, "NEW BEST!", 4);
    drawCentered(u8g2, 122, "tap/hold: again", 4);
  }
}
