#include "GameQuickMatch.h"
#include "Config.h"
#include "UiText.h"
#include <Arduino.h>
#include <stdio.h>
#include <stdlib.h>

namespace {

enum class PatType : uint8_t { SOLID, OUTLINE, STRIPES, CHECKER, COUNT };

enum class State : uint8_t { READY, PLAYING, RESULT };

const int REF_X = 10, REF_Y = 18, SW_W = 44, SW_H = 30;
const int CAND_X = 10, CAND_Y = 66;
const float CYCLE_MS = 500.0f;

State state;
PatType reference;
PatType candidate;
float cycleTimer;
float elapsedSinceCue;

float lastReactionMs = -1;
bool lastWasWrongTap = false;
bool lastWasNewBest = false;
float bestMs = -1;

void drawSwatch(U8G2 &u8g2, int x, int y, PatType t) {
  if (t == PatType::OUTLINE) {
    u8g2.setDrawColor(1);
    u8g2.drawFrame(x, y, SW_W, SW_H);
    return;
  }
  for (int j = 0; j < SW_H; j++) {
    for (int i = 0; i < SW_W; i++) {
      bool on;
      switch (t) {
        case PatType::SOLID:   on = true; break;
        case PatType::STRIPES: on = (j / 4) % 2 == 0; break;
        case PatType::CHECKER: on = (i + j) % 2 == 0; break;
        default:                on = false; break;
      }
      u8g2.setDrawColor(on ? 1 : 0);
      u8g2.drawPixel(x + i, y + j);
    }
  }
  u8g2.setDrawColor(1);
  u8g2.drawFrame(x, y, SW_W, SW_H);
}

void nextCandidate() {
  candidate = (PatType)(rand() % (int)PatType::COUNT);
  cycleTimer = CYCLE_MS;
  elapsedSinceCue = 0;
}

} // namespace

void GameQuickMatch::init() {
  srand((unsigned)millis() ^ 0x9A7C4);
  bestMs = -1;
  state = State::READY;
}

void GameQuickMatch::update(ButtonEvent evt, float dt) {
  switch (state) {
    case State::READY:
      if (evt == ButtonEvent::HOLD_SELECT) {
        reference = (PatType)(rand() % (int)PatType::COUNT);
        nextCandidate();
        state = State::PLAYING;
      }
      break;

    case State::PLAYING:
      cycleTimer -= dt * 1000.0f;
      elapsedSinceCue += dt * 1000.0f;
      if (evt == ButtonEvent::TAP) {
        if (candidate == reference) {
          lastReactionMs = elapsedSinceCue;
          lastWasWrongTap = false;
          lastWasNewBest = (bestMs < 0 || lastReactionMs < bestMs);
          if (lastWasNewBest) bestMs = lastReactionMs;
        } else {
          lastWasWrongTap = true;
          lastWasNewBest = false;
        }
        state = State::RESULT;
      } else if (cycleTimer <= 0) {
        nextCandidate();
      }
      break;

    case State::RESULT:
      if (evt == ButtonEvent::TAP || evt == ButtonEvent::HOLD_SELECT) {
        state = State::READY;
      }
      break;
  }
}

void GameQuickMatch::draw(U8G2 &u8g2) {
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
    drawSwatch(u8g2, REF_X, REF_Y, reference);
  } else {
    u8g2.setDrawColor(1);
    u8g2.drawFrame(REF_X, REF_Y, SW_W, SW_H);
  }

  if (state == State::PLAYING) {
    drawSwatch(u8g2, CAND_X, CAND_Y, candidate);
  } else {
    u8g2.setDrawColor(1);
    u8g2.drawFrame(CAND_X, CAND_Y, SW_W, SW_H);
  }

  u8g2.setDrawColor(1);
  u8g2.setFont(u8g2_font_4x6_tr);
  if (state == State::READY) {
    // Split across two short lines instead of one long one — the
    // original combined line ran past the 64px screen width.
    drawCentered(u8g2, 106, "tap on a match", 4);
    drawCentered(u8g2, 116, "hold: start", 4);
  } else if (state == State::RESULT) {
    u8g2.setFont(u8g2_font_5x8_tr);
    if (lastWasWrongTap) {
      drawCentered(u8g2, 110, "NO MATCH!", 5);
    } else {
      snprintf(buf, sizeof(buf), "%d ms", (int)lastReactionMs);
      drawCentered(u8g2, 110, buf, 5);
    }
    u8g2.setFont(u8g2_font_4x6_tr);
    if (lastWasNewBest) drawCentered(u8g2, 120, "NEW BEST!", 4);
  }
}
