#include "GameRhythmTap.h"
#include "Config.h"
#include "UiText.h"
#include <Arduino.h>
#include <stdio.h>
#include <string.h>

namespace {

enum class State : uint8_t { READY, PLAYING, RESULT };

const int TOTAL_BEATS = 8;
const float BEAT_MS = 600.0f;
const float TOLERANCE_MS = 200.0f; // window opens this long before the beat

State state;
int beatIndex;
float phaseTimer; // 0..BEAT_MS within the current beat
bool hitThisBeat;
bool beatResult[TOTAL_BEATS]; // true = hit, false = miss, for the dot row
int hits;

int lastHits = 0;
bool lastWasNewBest = false;
int bestHits = 0;

} // namespace

void GameRhythmTap::init() {
  bestHits = 0;
  state = State::READY;
}

void GameRhythmTap::update(ButtonEvent evt, float dt) {
  switch (state) {
    case State::READY:
      if (evt == ButtonEvent::HOLD_SELECT) {
        beatIndex = 0;
        phaseTimer = 0;
        hitThisBeat = false;
        hits = 0;
        memset(beatResult, 0, sizeof(beatResult));
        state = State::PLAYING;
      }
      break;

    case State::PLAYING: {
      phaseTimer += dt * 1000.0f;
      float windowStart = BEAT_MS - TOLERANCE_MS;

      if (evt == ButtonEvent::TAP && !hitThisBeat &&
          phaseTimer >= windowStart && phaseTimer <= BEAT_MS) {
        hitThisBeat = true;
        hits++;
        beatResult[beatIndex] = true;
      }

      if (phaseTimer >= BEAT_MS) {
        beatIndex++;
        phaseTimer = 0;
        hitThisBeat = false;
        if (beatIndex >= TOTAL_BEATS) {
          lastHits = hits;
          lastWasNewBest = (lastHits > bestHits);
          if (lastWasNewBest) bestHits = lastHits;
          state = State::RESULT;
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

void GameRhythmTap::draw(U8G2 &u8g2) {
  char buf[24];

  u8g2.setFont(u8g2_font_4x6_tr);
  snprintf(buf, sizeof(buf), "BEST: %d/%d", bestHits, TOTAL_BEATS);
  u8g2.drawStr(4, 8, buf);

  // Beat progress dots.
  for (int i = 0; i < TOTAL_BEATS; i++) {
    int x = 6 + i * 7;
    bool showFilled = (state == State::PLAYING && i < beatIndex && beatResult[i]) ||
                       (state == State::RESULT && beatResult[i]);
    if (showFilled) {
      u8g2.drawDisc(x, 18, 2);
    } else {
      u8g2.drawCircle(x, 18, 2);
    }
  }

  const int barX = 8, barY = 60, barW = 48, barH = 14;
  u8g2.drawFrame(barX, barY, barW, barH);

  if (state == State::PLAYING) {
    float frac = phaseTimer / BEAT_MS;
    if (frac > 1) frac = 1;
    int fillW = (int)(frac * (barW - 2));
    if (fillW > 0) u8g2.drawBox(barX + 1, barY + 1, fillW, barH - 2);

    float windowStart = BEAT_MS - TOLERANCE_MS;
    int winX = barX + (int)((windowStart / BEAT_MS) * (barW - 2));
    u8g2.setDrawColor(0);
    u8g2.drawBox(winX, barY + 1, barX + barW - 1 - winX, barH - 2);
    u8g2.setDrawColor(1);
    u8g2.drawFrame(winX, barY, barX + barW - winX, barH);

    snprintf(buf, sizeof(buf), "beat %d/%d", beatIndex + 1, TOTAL_BEATS);
    drawCentered(u8g2, 28, buf, 4);
    drawCentered(u8g2, 100, "tap near", 4);
    drawCentered(u8g2, 108, "the bar's end", 4);
  } else if (state == State::READY) {
    drawCentered(u8g2, 100, "hold: start", 4);
  } else { // RESULT
    u8g2.setFont(u8g2_font_5x8_tr);
    snprintf(buf, sizeof(buf), "%d / %d beats", lastHits, TOTAL_BEATS);
    drawCentered(u8g2, 96, buf, 5);
    if (lastWasNewBest) {
      u8g2.setFont(u8g2_font_4x6_tr);
      drawCentered(u8g2, 108, "NEW BEST!", 4);
    }
    u8g2.setFont(u8g2_font_4x6_tr);
    drawCentered(u8g2, DISPLAY_H - 2, "tap/hold: again", 4);
  }
}
