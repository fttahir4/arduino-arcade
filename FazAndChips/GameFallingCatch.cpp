#include "GameFallingCatch.h"
#include "Config.h"
#include "UiText.h"
#include <Arduino.h>
#include <stdio.h>
#include <math.h>

namespace {

enum class State : uint8_t { READY, PLAYING, RESULT };

const int OBJ_X = 32;
const int ZONE_Y = 100;
const int ZONE_HALF_H = 10;
const float START_SPEED = 45.0f;
const float SPEED_MULT = 1.12f;
const float MAX_SPEED = 150.0f;

State state;
float objY;
float speed;
bool wasInZone;
int streak;

int lastStreak = 0;
bool lastWasWrongTap = false;
bool lastWasNewBest = false;
int bestStreak = 0;

} // namespace

void GameFallingCatch::init() {
  bestStreak = 0;
  state = State::READY;
}

void GameFallingCatch::update(ButtonEvent evt, float dt) {
  switch (state) {
    case State::READY:
      if (evt == ButtonEvent::HOLD_SELECT) {
        objY = 6;
        speed = START_SPEED;
        streak = 0;
        wasInZone = false;
        state = State::PLAYING;
      }
      break;

    case State::PLAYING: {
      bool inZone = fabsf(objY - ZONE_Y) <= ZONE_HALF_H;

      if (evt == ButtonEvent::TAP) {
        if (inZone) {
          streak++;
          speed *= SPEED_MULT;
          if (speed > MAX_SPEED) speed = MAX_SPEED;
          objY = 6;
          wasInZone = false;
        } else {
          lastStreak = streak;
          lastWasWrongTap = true;
          lastWasNewBest = (lastStreak > bestStreak);
          if (lastWasNewBest) bestStreak = lastStreak;
          state = State::RESULT;
        }
      } else {
        if (wasInZone && !inZone) {
          lastStreak = streak;
          lastWasWrongTap = false;
          lastWasNewBest = (lastStreak > bestStreak);
          if (lastWasNewBest) bestStreak = lastStreak;
          state = State::RESULT;
        } else {
          wasInZone = inZone;
          objY += speed * dt;
        }
      }
      break;
    }

    case State::RESULT:
      if (evt == ButtonEvent::TAP || evt == ButtonEvent::HOLD_SELECT) {
        state = State::READY;
      }
      break;
  }
}

void GameFallingCatch::draw(U8G2 &u8g2) {
  char buf[24];

  u8g2.setFont(u8g2_font_4x6_tr);
  snprintf(buf, sizeof(buf), "BEST: %d", bestStreak);
  u8g2.drawStr(4, 8, buf);

  u8g2.drawFrame(OBJ_X - 12, ZONE_Y - ZONE_HALF_H, 24, ZONE_HALF_H * 2);

  if (state == State::PLAYING) {
    u8g2.drawBox(OBJ_X - 4, (int)objY - 4, 8, 8);
    snprintf(buf, sizeof(buf), "streak: %d", streak);
    u8g2.drawStr(4, 16, buf);
  } else if (state == State::READY) {
    u8g2.setFont(u8g2_font_4x6_tr);
    drawCentered(u8g2, 60, "hold: start", 4);
  } else { // RESULT
    u8g2.setFont(u8g2_font_5x8_tr);
    drawCentered(u8g2, 60, lastWasWrongTap ? "TOO EARLY" : "MISSED IT", 5);
    snprintf(buf, sizeof(buf), "streak: %d", lastStreak);
    drawCentered(u8g2, 72, buf, 5);
    if (lastWasNewBest) {
      u8g2.setFont(u8g2_font_4x6_tr);
      drawCentered(u8g2, 84, "NEW BEST!", 4);
    }
    u8g2.setFont(u8g2_font_4x6_tr);
    drawCentered(u8g2, DISPLAY_H - 2, "tap/hold: again", 4);
  }
}
