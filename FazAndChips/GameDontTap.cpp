#include "GameDontTap.h"
#include "Config.h"
#include "UiText.h"
#include <Arduino.h>
#include <stdio.h>
#include <stdlib.h>

namespace {

enum class State : uint8_t { READY, PLAYING, RESULT };

const int BOX_X = 10, BOX_Y = 40, BOX_W = 44, BOX_H = 44;
const float CORRECT_CUE_MS = 900.0f;
const float DECOY_CUE_MS = 700.0f;

State state;
bool cueIsCorrect;
float cueTimer;
int streak;

int lastStreak = 0;
bool lastWasWrongTap = false; // vs. missed-a-correct-cue
bool lastWasNewBest = false;
int bestStreak = 0;

void drawCueBox(U8G2 &u8g2, bool solid) {
  if (solid) {
    u8g2.setDrawColor(1);
    u8g2.drawBox(BOX_X, BOX_Y, BOX_W, BOX_H);
    return;
  }
  // Diagonal-stripe fill, same formula as PatternTest's DIAG STRIPES.
  for (int y = 0; y < BOX_H; y++) {
    for (int x = 0; x < BOX_W; x++) {
      bool on = ((x + y) / 4) % 2 == 0;
      u8g2.setDrawColor(on ? 1 : 0);
      u8g2.drawPixel(BOX_X + x, BOX_Y + y);
    }
  }
  u8g2.setDrawColor(1);
  u8g2.drawFrame(BOX_X, BOX_Y, BOX_W, BOX_H);
}

void startCue() {
  cueIsCorrect = (rand() % 2) == 0;
  cueTimer = cueIsCorrect ? CORRECT_CUE_MS : DECOY_CUE_MS;
}

} // namespace

void GameDontTap::init() {
  srand((unsigned)millis() ^ 0xD07A);
  bestStreak = 0;
  streak = 0;
  state = State::READY;
}

void GameDontTap::update(ButtonEvent evt, float dt) {
  switch (state) {
    case State::READY:
      if (evt == ButtonEvent::HOLD_SELECT) {
        streak = 0;
        startCue();
        state = State::PLAYING;
      }
      break;

    case State::PLAYING:
      cueTimer -= dt * 1000.0f;
      if (evt == ButtonEvent::TAP) {
        if (cueIsCorrect) {
          streak++;
          startCue();
        } else {
          lastStreak = streak;
          lastWasWrongTap = true;
          lastWasNewBest = (lastStreak > bestStreak);
          if (lastWasNewBest) bestStreak = lastStreak;
          state = State::RESULT;
        }
      } else if (cueTimer <= 0) {
        if (cueIsCorrect) {
          lastStreak = streak;
          lastWasWrongTap = false;
          lastWasNewBest = (lastStreak > bestStreak);
          if (lastWasNewBest) bestStreak = lastStreak;
          state = State::RESULT;
        } else {
          startCue();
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

void GameDontTap::draw(U8G2 &u8g2) {
  char buf[24];

  u8g2.setDrawColor(1);
  u8g2.setFont(u8g2_font_4x6_tr);
  snprintf(buf, sizeof(buf), "BEST: %d", bestStreak);
  u8g2.drawStr(4, 8, buf);
  if (state == State::PLAYING) {
    snprintf(buf, sizeof(buf), "streak: %d", streak);
    u8g2.drawStr(4, 16, buf);
  }

  if (state == State::PLAYING) {
    drawCueBox(u8g2, cueIsCorrect);
  } else {
    u8g2.setDrawColor(1);
    u8g2.drawFrame(BOX_X, BOX_Y, BOX_W, BOX_H);
  }

  u8g2.setDrawColor(1);
  u8g2.setFont(u8g2_font_4x6_tr);
  if (state == State::READY) {
    drawCentered(u8g2, 100, "tap SOLID only", 4);
    drawCentered(u8g2, 108, "skip STRIPES", 4);
    drawCentered(u8g2, 120, "hold: start", 4);
  } else if (state == State::RESULT) {
    u8g2.setFont(u8g2_font_5x8_tr);
    snprintf(buf, sizeof(buf), "streak: %d", lastStreak);
    drawCentered(u8g2, 100, buf, 5);
    u8g2.setFont(u8g2_font_4x6_tr);
    drawCentered(u8g2, 110, lastWasWrongTap ? "wrong tap!" : "missed one!", 4);
    if (lastWasNewBest) drawCentered(u8g2, 120, "NEW BEST!", 4);
  }
}
