#include "GameBreakout.h"
#include "Config.h"
#include "UiText.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

namespace {

// ---- Layout constants ----
const uint8_t  PLAY_TOP    = 10;   // ball/top-wall bounce line (below status bar)
const uint8_t  BRICK_COLS  = 5;
const uint8_t  BRICK_ROWS  = 4;
const uint8_t  BRICK_W     = 11;
const uint8_t  BRICK_H     = 6;
const uint8_t  BRICK_GAP   = 1;
const uint8_t  BRICK_MARGIN_X = 2;
const uint8_t  BRICK_TOP_Y = 12;

const uint8_t  PADDLE_W = 16;
const uint8_t  PADDLE_H = 4;
const uint8_t  PADDLE_Y = DISPLAY_H - 10;
const float    PADDLE_SPEED_PPS = 140.0f; // pixels/second while held

const uint8_t  BALL_SIZE = 2;
// Pixels/second, not pixels/frame — real elapsed time (dt) drives motion,
// so the ball moves at the same real-world speed regardless of how long
// the OLED's I2C buffer transfer actually takes each loop.
const float    BALL_BASE_SPEED_PPS = 100.0f;
const float    BALL_LAUNCH_ANGLE   = 0.4363f; // ~25 degrees off vertical

const int8_t   START_LIVES = 3;
const float    BALL_LOST_SECONDS = 1.0f;

enum class State : uint8_t { PLAYING, BALL_LOST, GAME_OVER, WIN };

bool bricks[BRICK_ROWS][BRICK_COLS];
uint8_t bricksRemaining;

float paddleX;
float paddleDir = 1.0f;  // +1 or -1, flips each time the button is released
bool paddleWasHeld = false;

float ballX, ballY;
float ballVX, ballVY; // px/second
bool launchRight = true; // alternates each reset for a bit of variety

int score;
int8_t lives;
uint8_t level;
float ballLostTimer;

State state;

int brickX(uint8_t col) { return BRICK_MARGIN_X + col * (BRICK_W + BRICK_GAP); }
int brickY(uint8_t row) { return BRICK_TOP_Y + row * (BRICK_H + BRICK_GAP); }

void rebuildBricks() {
  bricksRemaining = 0;
  for (uint8_t r = 0; r < BRICK_ROWS; r++) {
    for (uint8_t c = 0; c < BRICK_COLS; c++) {
      bricks[r][c] = true;
      bricksRemaining++;
    }
  }
}

void resetBall() {
  float speedMul = 1.0f + (level - 1) * 0.15f;
  float speed = BALL_BASE_SPEED_PPS * speedMul;
  float dirSign = launchRight ? 1.0f : -1.0f;
  launchRight = !launchRight;

  ballX = paddleX + (PADDLE_W / 2.0f) - (BALL_SIZE / 2.0f);
  ballY = PADDLE_Y - BALL_SIZE - 1;
  ballVX = speed * sinf(BALL_LAUNCH_ANGLE) * dirSign;
  ballVY = -speed * cosf(BALL_LAUNCH_ANGLE); // always launches upward
}

void resetPaddle() {
  paddleX = (DISPLAY_W - PADDLE_W) / 2.0f;
  paddleDir = 1.0f;
  paddleWasHeld = false;
}

void newLevel() {
  rebuildBricks();
  resetPaddle();
  resetBall();
  state = State::PLAYING;
}

void fullReset() {
  score = 0;
  lives = START_LIVES;
  level = 1;
  newLevel();
}

// Hold the button and the paddle moves in its current direction; let go
// and it stops dead where it is — no snapping back to center. Each fresh
// hold (a release followed by a new press) flips the direction, so
// alternating short holds walks the paddle left, then right, then left,
// while a single held press just keeps going until it hits a wall.
void stepPaddle(bool held, float dt) {
  if (held) {
    paddleX += paddleDir * PADDLE_SPEED_PPS * dt;
    if (paddleX < 0) paddleX = 0;
    if (paddleX > (DISPLAY_W - PADDLE_W)) paddleX = DISPLAY_W - PADDLE_W;
  } else if (paddleWasHeld) {
    // Just released — flip direction for the next hold. No movement here,
    // which is what makes the paddle stay put instead of drifting back.
    paddleDir = -paddleDir;
  }
  paddleWasHeld = held;
}

void loseLife() {
  lives--;
  if (lives <= 0) {
    state = State::GAME_OVER;
  } else {
    ballLostTimer = BALL_LOST_SECONDS;
    state = State::BALL_LOST;
  }
}

void stepBall(float dt) {
  float prevBallX = ballX;
  float prevBallY = ballY;
  (void)prevBallX;

  ballX += ballVX * dt;
  ballY += ballVY * dt;

  // Side walls
  if (ballX <= 0) {
    ballX = 0;
    ballVX = -ballVX;
  } else if (ballX >= (DISPLAY_W - BALL_SIZE)) {
    ballX = DISPLAY_W - BALL_SIZE;
    ballVX = -ballVX;
  }

  // Top wall
  if (ballY <= PLAY_TOP) {
    ballY = PLAY_TOP;
    ballVY = -ballVY;
  }

  // Brick collisions (stop after the first hit this frame; bricks are
  // thick enough relative to the per-frame travel distance — even with
  // dt spikes clamped by the caller — that a static overlap test here
  // won't tunnel).
  bool hitBrick = false;
  for (uint8_t r = 0; r < BRICK_ROWS && !hitBrick; r++) {
    for (uint8_t c = 0; c < BRICK_COLS && !hitBrick; c++) {
      if (!bricks[r][c]) continue;
      int bx = brickX(c);
      int by = brickY(r);
      bool overlap = (ballX < bx + BRICK_W) && (ballX + BALL_SIZE > bx) &&
                      (ballY < by + BRICK_H) && (ballY + BALL_SIZE > by);
      if (overlap) {
        bricks[r][c] = false;
        bricksRemaining--;
        score += (BRICK_ROWS - r) * 10;
        ballVY = -ballVY;
        hitBrick = true;
      }
    }
  }

  if (bricksRemaining == 0) {
    state = State::WIN;
    return;
  }

  // Paddle collision — a crossing test (did the ball's bottom edge pass
  // through the paddle's band THIS step, using its position before and
  // after moving) so a fast ball or a slow/hiccupy frame can't skip clean
  // through the thin paddle without ever being caught by a single-point
  // overlap check.
  if (ballVY > 0) {
    float prevBottom = prevBallY + BALL_SIZE;
    float newBottom = ballY + BALL_SIZE;
    bool crossedBand = (prevBottom <= PADDLE_Y + PADDLE_H) && (newBottom >= PADDLE_Y);
    if (crossedBand &&
        ballX + BALL_SIZE >= paddleX &&
        ballX <= paddleX + PADDLE_W) {
      float hitPos = ((ballX + BALL_SIZE / 2.0f) - (paddleX + PADDLE_W / 2.0f)) /
                      (PADDLE_W / 2.0f); // -1..1
      if (hitPos < -1) hitPos = -1;
      if (hitPos > 1) hitPos = 1;

      // Reflect at an angle proportional to hit position while conserving
      // total speed, so edge hits stay lively instead of nearly flatlining.
      float speed = sqrtf(ballVX * ballVX + ballVY * ballVY);
      float angle = hitPos * BALL_LAUNCH_ANGLE * 2.2f; // wider max angle off paddle
      ballVX = speed * sinf(angle);
      ballVY = -speed * cosf(angle);
      ballY = PADDLE_Y - BALL_SIZE;
    }
  }

  // Missed — ball fell past the paddle
  if (ballY > DISPLAY_H) {
    loseLife();
  }
}

} // namespace

void GameBreakout::init() {
  fullReset();
}

void GameBreakout::update(ButtonEvent evt, bool buttonHeld, float dt) {
  switch (state) {
    case State::PLAYING:
      stepPaddle(buttonHeld, dt);
      stepBall(dt);
      break;

    case State::BALL_LOST:
      ballLostTimer -= dt;
      if (ballLostTimer <= 0) {
        resetBall();
        state = State::PLAYING;
      }
      break;

    case State::GAME_OVER:
      if (evt == ButtonEvent::TAP || evt == ButtonEvent::HOLD_SELECT) {
        fullReset();
      }
      break;

    case State::WIN:
      if (evt == ButtonEvent::TAP || evt == ButtonEvent::HOLD_SELECT) {
        level++;
        newLevel();
      }
      break;
  }
}

void GameBreakout::draw(U8G2 &u8g2) {
  char buf[24];

  // Status bar
  u8g2.setFont(u8g2_font_5x8_tr);
  snprintf(buf, sizeof(buf), "L%d", (lives < 0) ? 0 : lives);
  u8g2.drawStr(2, 8, buf);
  snprintf(buf, sizeof(buf), "%04d", score);
  u8g2.drawStr(DISPLAY_W - 24, 8, buf);

  // Bricks
  for (uint8_t r = 0; r < BRICK_ROWS; r++) {
    for (uint8_t c = 0; c < BRICK_COLS; c++) {
      if (bricks[r][c]) {
        u8g2.drawBox(brickX(c), brickY(r), BRICK_W, BRICK_H);
      }
    }
  }

  // Paddle + ball
  u8g2.drawBox((int)paddleX, PADDLE_Y, PADDLE_W, PADDLE_H);
  if (state == State::PLAYING) {
    u8g2.drawBox((int)ballX, (int)ballY, BALL_SIZE, BALL_SIZE);
  }

  // Overlays
  if (state == State::BALL_LOST) {
    u8g2.setFont(u8g2_font_6x10_tr);
    drawCentered(u8g2, 70, "-1 LIFE", 6);
  } else if (state == State::GAME_OVER) {
    u8g2.setFont(u8g2_font_6x10_tr);
    drawCentered(u8g2, 64, "GAME OVER", 6);
    u8g2.setFont(u8g2_font_5x8_tr);
    snprintf(buf, sizeof(buf), "score %04d", score);
    drawCentered(u8g2, 78, buf, 5);
    drawCentered(u8g2, 92, "tap to retry", 5);
  } else if (state == State::WIN) {
    // "LEVEL CLEAR" is 66px at this font — 2px too wide for the 64px
    // screen even centered, so it's split across two lines instead.
    u8g2.setFont(u8g2_font_6x10_tr);
    drawCentered(u8g2, 58, "LEVEL", 6);
    drawCentered(u8g2, 70, "CLEAR", 6);
    u8g2.setFont(u8g2_font_5x8_tr);
    snprintf(buf, sizeof(buf), "score %04d", score);
    drawCentered(u8g2, 84, buf, 5);
    drawCentered(u8g2, 98, "tap: next", 5);
  }
}
