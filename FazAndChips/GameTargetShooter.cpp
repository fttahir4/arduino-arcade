#include "GameTargetShooter.h"
#include "Config.h"
#include "UiText.h"
#include <Arduino.h>
#include <stdio.h>
#include <math.h>

namespace {

enum class State : uint8_t { READY, PLAYING, RESULT };

const int TRACK_Y = 60;
const int RETICLE_X = 32;
const float TOLERANCE = 5.0f;
const float START_SPEED = 40.0f;  // px/sec
const float MAX_SPEED = 140.0f;
const float SPEED_MULT = 1.15f;

State state;
float targetX;
float speed;
bool wasInZone;
int streak;

int lastStreak = 0;
bool lastWasWrongTap = false;
bool lastWasNewBest = false;
int bestStreak = 0;

} // namespace

void GameTargetShooter::init() {
  bestStreak = 0;
  state = State::READY;
}

void GameTargetShooter::update(ButtonEvent evt, float dt) {
  switch (state) {
    case State::READY:
      if (evt == ButtonEvent::HOLD_SELECT) {
        targetX = 0;
        speed = START_SPEED;
        streak = 0;
        wasInZone = false;
        state = State::PLAYING;
      }
      break;

    case State::PLAYING: {
      bool inZone = fabsf(targetX - RETICLE_X) <= TOLERANCE;

      if (evt == ButtonEvent::TAP) {
        if (inZone) {
          streak++;
          speed *= SPEED_MULT;
          if (speed > MAX_SPEED) speed = MAX_SPEED;
          wasInZone = false; // don't let this same pass score twice
        } else {
          lastStreak = streak;
          lastWasWrongTap = true;
          lastWasNewBest = (lastStreak > bestStreak);
          if (lastWasNewBest) bestStreak = lastStreak;
          state = State::RESULT;
        }
      } else if (wasInZone && !inZone) {
        // Just exited the zone without a tap during this pass.
        lastStreak = streak;
        lastWasWrongTap = false;
        lastWasNewBest = (lastStreak > bestStreak);
        if (lastWasNewBest) bestStreak = lastStreak;
        state = State::RESULT;
      } else {
        wasInZone = inZone;
      }

      if (state == State::PLAYING) {
        targetX += speed * dt;
        if (targetX > DISPLAY_W) targetX -= DISPLAY_W;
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

void GameTargetShooter::draw(U8G2 &u8g2) {
  char buf[24];

  u8g2.setFont(u8g2_font_4x6_tr);
  snprintf(buf, sizeof(buf), "BEST: %d", bestStreak);
  u8g2.drawStr(4, 8, buf);

  u8g2.drawHLine(0, TRACK_Y, DISPLAY_W);
  u8g2.drawFrame(RETICLE_X - (int)TOLERANCE, TRACK_Y - 8, (int)TOLERANCE * 2, 16);

  if (state == State::PLAYING) {
    u8g2.drawDisc((int)targetX, TRACK_Y, 3);
    snprintf(buf, sizeof(buf), "streak: %d", streak);
    u8g2.drawStr(4, 16, buf);
    drawCentered(u8g2, 100, "tap in the box!", 4);
  } else if (state == State::READY) {
    drawCentered(u8g2, 100, "hold: start", 4);
  } else { // RESULT
    u8g2.setFont(u8g2_font_5x8_tr);
    if (lastWasWrongTap) {
      drawCentered(u8g2, 90, "MISSED SHOT", 5);
    } else {
      drawCentered(u8g2, 90, "TOO LATE", 5);
    }
    snprintf(buf, sizeof(buf), "streak: %d", lastStreak);
    drawCentered(u8g2, 102, buf, 5);
    if (lastWasNewBest) {
      u8g2.setFont(u8g2_font_4x6_tr);
      drawCentered(u8g2, 112, "NEW BEST!", 4);
    }
    u8g2.setFont(u8g2_font_4x6_tr);
    drawCentered(u8g2, DISPLAY_H - 2, "tap/hold: again", 4);
  }
}
