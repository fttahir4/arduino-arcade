#include "GameTrafficLight.h"
#include "Config.h"
#include "UiText.h"
#include <Arduino.h>
#include <stdio.h>
#include <stdlib.h>

namespace {

enum class State : uint8_t { WAIT_RED, WAIT_YELLOW, GO, FALSE_START, RESULT };

const float YELLOW_DURATION = 0.7f;
const float GO_TIMEOUT_MS = 3000.0f;
const float FALSE_START_MESSAGE_SECONDS = 1.2f;

State state;
float timer;     // generic countdown for WAIT_RED / WAIT_YELLOW / FALSE_START
float elapsedMs; // time spent in GO, i.e. the reaction clock

float lastReactionMs = -1;
bool lastWasMiss = false;
bool lastWasNewBest = false;
float bestMs = -1; // -1 = no best yet this session; NOT reset by init(),
                    // so it survives replaying the game, only power-cycle
                    // clears it.

float randomRedDuration() {
  return 1.5f + (rand() % 2000) / 1000.0f; // 1.5 - 3.499s
}

void startRound() {
  state = State::WAIT_RED;
  timer = randomRedDuration();
}

void falseStart() {
  state = State::FALSE_START;
  timer = FALSE_START_MESSAGE_SECONDS;
}

} // namespace

void GameTrafficLight::init() {
  srand((unsigned)millis());
  bestMs = -1;
  startRound();
}

void GameTrafficLight::update(ButtonEvent evt, float dt) {
  switch (state) {
    case State::WAIT_RED:
      if (evt == ButtonEvent::TAP) { falseStart(); return; }
      timer -= dt;
      if (timer <= 0) { state = State::WAIT_YELLOW; timer = YELLOW_DURATION; }
      break;

    case State::WAIT_YELLOW:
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

void GameTrafficLight::draw(U8G2 &u8g2) {
  char buf[24];

  u8g2.setFont(u8g2_font_4x6_tr);
  if (bestMs < 0) {
    u8g2.drawStr(4, 8, "BEST: --");
  } else {
    snprintf(buf, sizeof(buf), "BEST: %dms", (int)bestMs);
    u8g2.drawStr(4, 8, buf);
  }

  // Three stacked lights — filled = lit, outline = off. A literal color
  // traffic light doesn't translate to a 1-bit display, so position +
  // fill state carries the meaning instead.
  const int cx = 32;
  const int ry = 34, yy = 58, gy = 82;
  const int r = 9;

  bool redOn = (state == State::WAIT_RED);
  bool yellowOn = (state == State::WAIT_YELLOW);
  bool greenOn = (state == State::GO);

  if (redOn) u8g2.drawDisc(cx, ry, r); else u8g2.drawCircle(cx, ry, r);
  if (yellowOn) u8g2.drawDisc(cx, yy, r); else u8g2.drawCircle(cx, yy, r);
  if (greenOn) u8g2.drawDisc(cx, gy, r); else u8g2.drawCircle(cx, gy, r);

  u8g2.setFont(u8g2_font_5x8_tr);
  if (state == State::FALSE_START) {
    drawCentered(u8g2, 104, "TOO SOON!", 5);
    u8g2.setFont(u8g2_font_4x6_tr);
    drawCentered(u8g2, 116, "wait for green", 4);
  } else if (state == State::RESULT) {
    if (lastWasMiss) {
      drawCentered(u8g2, 104, "MISSED", 5);
    } else {
      snprintf(buf, sizeof(buf), "%d ms", (int)lastReactionMs);
      drawCentered(u8g2, 104, buf, 5);
      if (lastWasNewBest) {
        u8g2.setFont(u8g2_font_4x6_tr);
        drawCentered(u8g2, 114, "NEW BEST!", 4);
      }
    }
    u8g2.setFont(u8g2_font_4x6_tr);
    drawCentered(u8g2, DISPLAY_H - 4, "tap: again", 4);
  } else if (state == State::GO) {
    drawCentered(u8g2, 104, "TAP NOW!", 5);
  } else {
    drawCentered(u8g2, 104, "WAIT...", 5);
  }
}
