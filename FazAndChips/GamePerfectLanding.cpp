#include "GamePerfectLanding.h"
#include "Config.h"
#include "UiText.h"
#include <Arduino.h>
#include <stdio.h>

namespace {

enum class State : uint8_t { READY, PLAYING, RESULT };

const float GRAVITY = 60.0f;      // px/sec^2
const float THRUST_KICK = 24.0f;  // px/sec removed from descent per tap
const float PAD_Y = 108.0f;
const float SAFE_VY = 55.0f;      // px/sec or slower at touchdown = safe

State state;
float y;
float vy;
bool crashed;

float lastVy = -1;
bool lastCrashed = false;
bool lastWasNewBest = false;
float bestVy = -1; // lowest (softest) safe-landing speed this session

} // namespace

void GamePerfectLanding::init() {
  bestVy = -1;
  state = State::READY;
}

void GamePerfectLanding::update(ButtonEvent evt, float dt) {
  switch (state) {
    case State::READY:
      if (evt == ButtonEvent::HOLD_SELECT) {
        y = 10;
        vy = 0;
        state = State::PLAYING;
      }
      break;

    case State::PLAYING:
      vy += GRAVITY * dt;
      if (evt == ButtonEvent::TAP) {
        vy -= THRUST_KICK;
        if (vy < -20.0f) vy = -20.0f; // don't let a mash send it rocketing up
      }
      y += vy * dt;

      if (y >= PAD_Y) {
        y = PAD_Y;
        lastVy = vy;
        crashed = (vy > SAFE_VY);
        lastCrashed = crashed;
        lastWasNewBest = false;
        if (!crashed) {
          lastWasNewBest = (bestVy < 0 || lastVy < bestVy);
          if (lastWasNewBest) bestVy = lastVy;
        }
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

void GamePerfectLanding::draw(U8G2 &u8g2) {
  char buf[24];

  u8g2.setFont(u8g2_font_4x6_tr);
  if (bestVy < 0) {
    u8g2.drawStr(4, 8, "BEST: --");
  } else {
    snprintf(buf, sizeof(buf), "BEST: %d px/s", (int)bestVy);
    u8g2.drawStr(4, 8, buf);
  }

  // Landing pad.
  u8g2.drawHLine(12, (int)PAD_Y + 6, 40);
  u8g2.drawFrame(10, (int)PAD_Y + 4, 44, 3);

  if (state == State::PLAYING) {
    u8g2.drawDisc(32, (int)y, 5);
    snprintf(buf, sizeof(buf), "speed: %d", (int)vy);
    drawCentered(u8g2, 16, buf, 4);
    drawCentered(u8g2, 100, "tap: thrust", 4);
  } else if (state == State::READY) {
    u8g2.drawDisc(32, 10, 5);
    u8g2.setFont(u8g2_font_4x6_tr);
    drawCentered(u8g2, 100, "hold: start", 4);
  } else { // RESULT
    u8g2.drawDisc(32, (int)PAD_Y, 5);
    u8g2.setFont(u8g2_font_5x8_tr);
    if (lastCrashed) {
      drawCentered(u8g2, 40, "CRASHED!", 5);
    } else {
      drawCentered(u8g2, 40, "SOFT LANDING", 5);
    }
    snprintf(buf, sizeof(buf), "%d px/s", (int)lastVy);
    drawCentered(u8g2, 52, buf, 5);
    if (lastWasNewBest) {
      u8g2.setFont(u8g2_font_4x6_tr);
      drawCentered(u8g2, 64, "NEW BEST!", 4);
    }
    u8g2.setFont(u8g2_font_4x6_tr);
    drawCentered(u8g2, DISPLAY_H - 2, "tap/hold: again", 4);
  }
}
