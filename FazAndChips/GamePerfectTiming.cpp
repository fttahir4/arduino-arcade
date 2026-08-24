#include "GamePerfectTiming.h"
#include "Config.h"
#include "UiText.h"
#include <Arduino.h>
#include <stdio.h>
#include <math.h>

namespace {

enum class State : uint8_t { READY, PLAYING, RESULT };

const int BAR_X_MIN = 8, BAR_X_MAX = 56, BAR_Y = 60;
const float PERIOD_MS = 1100.0f; // one full there-and-back cycle
const int ZONE_HALF_W = 5;
const float TIMEOUT_MS = 10000.0f;

State state;
float elapsedMs;

float lastDiffPx = -1;
bool lastWasTimeout = false;
bool lastWasNewBest = false;
float bestDiffPx = -1;

int markerX(float t) {
  float half = PERIOD_MS / 2.0f;
  float m = fmodf(t, PERIOD_MS);
  float frac;
  if (m < half) frac = m / half;
  else frac = 1.0f - (m - half) / half;
  return BAR_X_MIN + (int)(frac * (BAR_X_MAX - BAR_X_MIN));
}

} // namespace

void GamePerfectTiming::init() {
  bestDiffPx = -1;
  state = State::READY;
}

void GamePerfectTiming::update(ButtonEvent evt, float dt) {
  switch (state) {
    case State::READY:
      if (evt == ButtonEvent::HOLD_SELECT) {
        state = State::PLAYING;
        elapsedMs = 0;
      }
      break;

    case State::PLAYING:
      elapsedMs += dt * 1000.0f;
      if (evt == ButtonEvent::TAP) {
        int x = markerX(elapsedMs);
        int center = (BAR_X_MIN + BAR_X_MAX) / 2;
        lastDiffPx = fabsf((float)(x - center));
        lastWasTimeout = false;
        lastWasNewBest = (bestDiffPx < 0 || lastDiffPx < bestDiffPx);
        if (lastWasNewBest) bestDiffPx = lastDiffPx;
        state = State::RESULT;
      } else if (elapsedMs >= TIMEOUT_MS) {
        lastWasTimeout = true;
        lastWasNewBest = false;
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

void GamePerfectTiming::draw(U8G2 &u8g2) {
  char buf[24];

  u8g2.setFont(u8g2_font_4x6_tr);
  if (bestDiffPx < 0) {
    u8g2.drawStr(4, 8, "BEST: --");
  } else {
    snprintf(buf, sizeof(buf), "BEST: %dpx off", (int)bestDiffPx);
    u8g2.drawStr(4, 8, buf);
  }

  // Bar + sweet-spot zone (outline box) + marker (solid disc).
  u8g2.drawHLine(BAR_X_MIN, BAR_Y, BAR_X_MAX - BAR_X_MIN);
  int center = (BAR_X_MIN + BAR_X_MAX) / 2;
  u8g2.drawFrame(center - ZONE_HALF_W, BAR_Y - 6, ZONE_HALF_W * 2, 12);

  if (state == State::PLAYING) {
    int x = markerX(elapsedMs);
    u8g2.drawDisc(x, BAR_Y, 4);
  }

  u8g2.setFont(u8g2_font_4x6_tr);
  if (state == State::READY) {
    drawCentered(u8g2, 90, "hold: start", 4);
  } else if (state == State::PLAYING) {
    drawCentered(u8g2, 90, "tap in the box!", 4);
  } else { // RESULT
    if (lastWasTimeout) {
      u8g2.setFont(u8g2_font_5x8_tr);
      drawCentered(u8g2, 88, "TOO SLOW", 5);
    } else {
      snprintf(buf, sizeof(buf), "%dpx off", (int)lastDiffPx);
      u8g2.setFont(u8g2_font_5x8_tr);
      drawCentered(u8g2, 88, buf, 5);
      if (lastWasNewBest) {
        u8g2.setFont(u8g2_font_4x6_tr);
        drawCentered(u8g2, 100, "NEW BEST!", 4);
      }
    }
    u8g2.setFont(u8g2_font_4x6_tr);
    drawCentered(u8g2, DISPLAY_H - 4, "tap/hold: again", 4);
  }
}
