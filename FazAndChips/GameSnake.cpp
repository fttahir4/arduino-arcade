#include "GameSnake.h"
#include "Config.h"
#include "UiText.h"
#include <Arduino.h>
#include <stdio.h>
#include <stdlib.h>

namespace {

const uint8_t CELL = 4;
const uint8_t GRID_COLS = DISPLAY_W / CELL;              // 16
const uint8_t TOP_OFFSET = 10;                            // status bar
const uint8_t GRID_ROWS = (DISPLAY_H - TOP_OFFSET) / CELL; // 29

const uint16_t MAX_LEN = (uint16_t)GRID_COLS * GRID_ROWS; // plenty of headroom

const float TICK_START = 0.16f;
const float TICK_MIN   = 0.07f;
const float TICK_STEP  = 0.006f; // speeds up this much per food eaten

enum class Dir : uint8_t { UP = 0, RIGHT, DOWN, LEFT };
enum class State : uint8_t { PLAYING, GAME_OVER };

int8_t dirDX(Dir d) { return (d == Dir::RIGHT) ? 1 : (d == Dir::LEFT) ? -1 : 0; }
int8_t dirDY(Dir d) { return (d == Dir::DOWN) ? 1 : (d == Dir::UP) ? -1 : 0; }
Dir opposite(Dir d) { return (Dir)(((uint8_t)d + 2) % 4); }
Dir clockwiseOf(Dir d) { return (Dir)(((uint8_t)d + 1) % 4); }

int8_t segX[MAX_LEN];
int8_t segY[MAX_LEN];
uint16_t length;

Dir heading;
Dir lastMoveDir; // heading actually used for the most recent step

int8_t foodX, foodY;

float tickTimer;
float tickInterval;

int score;
State state;

int px(int col) { return col * CELL; }
int py(int row) { return TOP_OFFSET + row * CELL; }

bool occupied(int8_t x, int8_t y, uint16_t count) {
  for (uint16_t i = 0; i < count; i++) {
    if (segX[i] == x && segY[i] == y) return true;
  }
  return false;
}

void placeFood() {
  // Grid is small enough that a bounded random-retry loop always
  // terminates quickly even when the snake is fairly long.
  for (uint16_t attempt = 0; attempt < 500; attempt++) {
    int8_t x = (int8_t)(rand() % GRID_COLS);
    int8_t y = (int8_t)(rand() % GRID_ROWS);
    if (!occupied(x, y, length)) {
      foodX = x;
      foodY = y;
      return;
    }
  }
  // Fallback (grid nearly full) — first free cell found by scan.
  for (int8_t y = 0; y < (int8_t)GRID_ROWS; y++) {
    for (int8_t x = 0; x < (int8_t)GRID_COLS; x++) {
      if (!occupied(x, y, length)) {
        foodX = x;
        foodY = y;
        return;
      }
    }
  }
}

void resetGame() {
  // Reseed from the current uptime so food placement varies between runs
  // (millis() is 0 on a cold boot, but differs by the time the player has
  // navigated the menu and any prior game, and again on every retry).
  srand((unsigned)millis());

  length = 3;
  int8_t startX = GRID_COLS / 2;
  int8_t startY = GRID_ROWS / 2;
  segX[0] = startX;     segY[0] = startY;
  segX[1] = startX - 1; segY[1] = startY;
  segX[2] = startX - 2; segY[2] = startY;

  heading = Dir::RIGHT;
  lastMoveDir = Dir::RIGHT;

  score = 0;
  tickTimer = 0;
  tickInterval = TICK_START;
  state = State::PLAYING;

  placeFood();
}

void stepSnake() {
  int8_t newX = segX[0] + dirDX(heading);
  int8_t newY = segY[0] + dirDY(heading);
  lastMoveDir = heading;

  // Wall collision
  if (newX < 0 || newX >= (int8_t)GRID_COLS || newY < 0 || newY >= (int8_t)GRID_ROWS) {
    state = State::GAME_OVER;
    return;
  }

  bool eating = (newX == foodX && newY == foodY);

  // Self collision — exclude the tail cell when not growing, since it
  // vacates as part of this same step (classic snake rule).
  uint16_t checkCount = eating ? length : (uint16_t)(length - 1);
  if (occupied(newX, newY, checkCount)) {
    state = State::GAME_OVER;
    return;
  }

  if (eating) {
    for (uint16_t i = length; i > 0; i--) {
      segX[i] = segX[i - 1];
      segY[i] = segY[i - 1];
    }
    length++;
    score += 10;
    if (tickInterval > TICK_MIN) {
      tickInterval -= TICK_STEP;
      if (tickInterval < TICK_MIN) tickInterval = TICK_MIN;
    }
    placeFood();
  } else {
    for (uint16_t i = length - 1; i > 0; i--) {
      segX[i] = segX[i - 1];
      segY[i] = segY[i - 1];
    }
  }
  segX[0] = newX;
  segY[0] = newY;
}

} // namespace

void GameSnake::init() {
  resetGame();
}

void GameSnake::update(ButtonEvent evt, float dt) {
  switch (state) {
    case State::PLAYING: {
      if (evt == ButtonEvent::TAP) {
        Dir wanted = clockwiseOf(heading);
        // Guard against an instant 180 if two taps land before the next
        // tick applies (heading would otherwise be free to spin twice).
        if (wanted != opposite(lastMoveDir)) {
          heading = wanted;
        }
      }

      tickTimer += dt;
      // Loop guards against a rare multi-tick catch-up; MAX_DT_SECONDS
      // keeps this to at most one or two iterations in practice.
      uint8_t safety = 0;
      while (tickTimer >= tickInterval && state == State::PLAYING && safety < 5) {
        tickTimer -= tickInterval;
        stepSnake();
        safety++;
      }
      break;
    }

    case State::GAME_OVER:
      if (evt == ButtonEvent::TAP || evt == ButtonEvent::HOLD_SELECT) {
        resetGame();
      }
      break;
  }
}

void GameSnake::draw(U8G2 &u8g2) {
  char buf[24];

  u8g2.setFont(u8g2_font_5x8_tr);
  snprintf(buf, sizeof(buf), "S:%04d", score);
  u8g2.drawStr(2, 8, buf);

  // Food
  u8g2.drawDisc(px(foodX) + CELL / 2, py(foodY) + CELL / 2, CELL / 2);

  // Snake — head drawn full-size, body segments slightly inset so
  // individual segments read clearly on a 4px grid.
  for (uint16_t i = 0; i < length; i++) {
    if (i == 0) {
      u8g2.drawBox(px(segX[i]), py(segY[i]), CELL, CELL);
    } else {
      u8g2.drawBox(px(segX[i]) + 1, py(segY[i]) + 1, CELL - 1, CELL - 1);
    }
  }

  if (state == State::GAME_OVER) {
    u8g2.setFont(u8g2_font_6x10_tr);
    drawCentered(u8g2, 64, "GAME OVER", 6);
    u8g2.setFont(u8g2_font_5x8_tr);
    snprintf(buf, sizeof(buf), "score %04d", score);
    drawCentered(u8g2, 78, buf, 5);
    drawCentered(u8g2, 92, "tap to retry", 5);
  }
}
