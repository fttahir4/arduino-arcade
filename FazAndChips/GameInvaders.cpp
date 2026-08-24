#include "GameInvaders.h"
#include "Config.h"
#include "UiText.h"
#include <stdio.h>
#include <stdlib.h>

namespace {

// ---- Formation ----
const uint8_t ENEMY_COLS = 6;
const uint8_t ENEMY_ROWS = 5;
const uint8_t ENEMY_W = 8;
const uint8_t ENEMY_H = 6;
const uint8_t ENEMY_GAP_X = 2;
const uint8_t ENEMY_GAP_Y = 4;
const uint8_t FORMATION_MARGIN_X = 3;
const uint8_t FORMATION_BASE_Y = 12;
const float   FORMATION_STEP_DOWN = ENEMY_H + ENEMY_GAP_Y; // 10
const float   FORMATION_BASE_SPEED = 16.0f; // px/s, ramps up as enemies die/bounce

// ---- Player ----
const uint8_t SHIP_W = 10;
const uint8_t SHIP_H = 4;
const uint8_t SHIP_Y = DISPLAY_H - 10;
const float   SHIP_SPEED_PPS = 140.0f;

// ---- Bullets ----
const uint8_t BULLET_W = 2;
const uint8_t BULLET_H = 4;
const float   PLAYER_BULLET_SPEED = 170.0f; // px/s, upward
const float   ENEMY_BULLET_SPEED = 85.0f;   // px/s, downward
const uint8_t MAX_ENEMY_BULLETS = 3;

const int8_t  START_LIVES = 3;
const float   HIT_PAUSE_SECONDS = 1.0f;

enum class State : uint8_t { PLAYING, HIT_PAUSE, GAME_OVER, WIN };

bool alive[ENEMY_ROWS][ENEMY_COLS];
uint8_t enemiesRemaining;

float formationX;     // horizontal offset, oscillates between walls
float formationY;     // accumulated descent
float formationDir;   // +1 or -1
float formationSpeed; // current px/s, ramps up as the formation thins

float shipX;

struct Bullet { bool active; float x, y; };
Bullet playerBullet;
Bullet enemyBullets[MAX_ENEMY_BULLETS];
float enemyFireTimer;

int score;
int8_t lives;
uint8_t level;
float hitPauseTimer;

State state;

int gridWidth() { return ENEMY_COLS * ENEMY_W + (ENEMY_COLS - 1) * ENEMY_GAP_X; }
int enemyX(uint8_t col) { return FORMATION_MARGIN_X + (int)formationX + col * (ENEMY_W + ENEMY_GAP_X); }
int enemyY(uint8_t row) { return FORMATION_BASE_Y + (int)formationY + row * (ENEMY_H + ENEMY_GAP_Y); }

void rebuildFormation() {
  enemiesRemaining = 0;
  for (uint8_t r = 0; r < ENEMY_ROWS; r++) {
    for (uint8_t c = 0; c < ENEMY_COLS; c++) {
      alive[r][c] = true;
      enemiesRemaining++;
    }
  }
  formationX = 0;
  formationY = 0;
  formationDir = 1;
  formationSpeed = FORMATION_BASE_SPEED * (1.0f + (level - 1) * 0.2f);
}

void resetPlayer() {
  shipX = (DISPLAY_W - SHIP_W) / 2.0f;
  playerBullet.active = false;
  for (uint8_t i = 0; i < MAX_ENEMY_BULLETS; i++) enemyBullets[i].active = false;
  enemyFireTimer = 1.0f;
}

void newLevel() {
  rebuildFormation();
  resetPlayer();
  state = State::PLAYING;
}

void fullReset() {
  score = 0;
  lives = START_LIVES;
  level = 1;
  newLevel();
}

void stepPlayer(bool held, float dt) {
  float dir = held ? 1.0f : -1.0f;
  shipX += dir * SHIP_SPEED_PPS * dt;
  if (shipX < 0) shipX = 0;
  if (shipX > DISPLAY_W - SHIP_W) shipX = DISPLAY_W - SHIP_W;
}

void tryFire() {
  if (!playerBullet.active) {
    playerBullet.active = true;
    playerBullet.x = shipX + SHIP_W / 2.0f - BULLET_W / 2.0f;
    playerBullet.y = SHIP_Y - BULLET_H;
  }
}

void loseLife() {
  lives--;
  if (lives <= 0) {
    state = State::GAME_OVER;
  } else {
    hitPauseTimer = HIT_PAUSE_SECONDS;
    state = State::HIT_PAUSE;
  }
}

// Bottom-most alive enemy in a randomly chosen column that still has one
// — so enemy fire always looks like it comes from the front line, not
// from behind already-dead enemies.
bool pickFiringEnemy(uint8_t &outCol, uint8_t &outRow) {
  uint8_t candidates[ENEMY_COLS];
  uint8_t numCandidates = 0;
  for (uint8_t c = 0; c < ENEMY_COLS; c++) {
    for (int8_t r = ENEMY_ROWS - 1; r >= 0; r--) {
      if (alive[r][c]) {
        candidates[numCandidates++] = c;
        break;
      }
    }
  }
  if (numCandidates == 0) return false;
  uint8_t col = candidates[rand() % numCandidates];
  for (int8_t r = ENEMY_ROWS - 1; r >= 0; r--) {
    if (alive[r][col]) {
      outCol = col;
      outRow = (uint8_t)r;
      return true;
    }
  }
  return false;
}

void stepFormation(float dt) {
  formationX += formationDir * formationSpeed * dt;

  int left = FORMATION_MARGIN_X + (int)formationX;
  int right = left + gridWidth();
  bool hitWall = false;
  if (left <= 0) {
    formationX -= left;
    hitWall = true;
  } else if (right >= DISPLAY_W) {
    formationX -= (right - DISPLAY_W);
    hitWall = true;
  }

  if (hitWall) {
    formationDir = -formationDir;
    formationY += FORMATION_STEP_DOWN;
    formationSpeed += 3.0f; // closing stretch feels more urgent
  }

  // Invasion — any alive enemy reaching the player's row ends it
  // immediately, independent of remaining lives.
  for (uint8_t r = 0; r < ENEMY_ROWS && state == State::PLAYING; r++) {
    for (uint8_t c = 0; c < ENEMY_COLS; c++) {
      if (alive[r][c] && enemyY(r) + ENEMY_H >= SHIP_Y) {
        state = State::GAME_OVER;
        break;
      }
    }
  }
}

void stepBullets(float dt) {
  if (playerBullet.active) {
    playerBullet.y -= PLAYER_BULLET_SPEED * dt;
    if (playerBullet.y + BULLET_H < 0) {
      playerBullet.active = false;
    } else {
      bool hit = false;
      for (uint8_t r = 0; r < ENEMY_ROWS && !hit; r++) {
        for (uint8_t c = 0; c < ENEMY_COLS && !hit; c++) {
          if (!alive[r][c]) continue;
          int ex = enemyX(c), ey = enemyY(r);
          bool overlap = (playerBullet.x < ex + ENEMY_W) && (playerBullet.x + BULLET_W > ex) &&
                          (playerBullet.y < ey + ENEMY_H) && (playerBullet.y + BULLET_H > ey);
          if (overlap) {
            alive[r][c] = false;
            enemiesRemaining--;
            score += (ENEMY_ROWS - r) * 10;
            formationSpeed += 1.0f;
            playerBullet.active = false;
            hit = true;
          }
        }
      }
    }
  }

  if (enemiesRemaining == 0) {
    state = State::WIN;
    return;
  }

  enemyFireTimer -= dt;
  if (enemyFireTimer <= 0) {
    float interval = 1.6f - (float)(ENEMY_ROWS * ENEMY_COLS - enemiesRemaining) * 0.02f;
    if (interval < 0.5f) interval = 0.5f;
    enemyFireTimer = interval;

    for (uint8_t i = 0; i < MAX_ENEMY_BULLETS; i++) {
      if (!enemyBullets[i].active) {
        uint8_t col, row;
        if (pickFiringEnemy(col, row)) {
          enemyBullets[i].active = true;
          enemyBullets[i].x = enemyX(col) + ENEMY_W / 2.0f - BULLET_W / 2.0f;
          enemyBullets[i].y = enemyY(row) + ENEMY_H;
        }
        break;
      }
    }
  }

  for (uint8_t i = 0; i < MAX_ENEMY_BULLETS; i++) {
    if (!enemyBullets[i].active) continue;
    enemyBullets[i].y += ENEMY_BULLET_SPEED * dt;
    if (enemyBullets[i].y > DISPLAY_H) {
      enemyBullets[i].active = false;
      continue;
    }
    bool overlap = (enemyBullets[i].x < shipX + SHIP_W) && (enemyBullets[i].x + BULLET_W > shipX) &&
                    (enemyBullets[i].y < SHIP_Y + SHIP_H) && (enemyBullets[i].y + BULLET_H > SHIP_Y);
    if (overlap) {
      enemyBullets[i].active = false;
      loseLife();
      return; // state may now be HIT_PAUSE or GAME_OVER
    }
  }
}

} // namespace

void GameInvaders::init() {
  fullReset();
}

void GameInvaders::update(ButtonEvent evt, bool buttonHeld, float dt) {
  switch (state) {
    case State::PLAYING:
      if (evt == ButtonEvent::TAP) {
        tryFire();
      }
      stepPlayer(buttonHeld, dt);
      stepFormation(dt);
      if (state == State::PLAYING) stepBullets(dt);
      break;

    case State::HIT_PAUSE:
      hitPauseTimer -= dt;
      if (hitPauseTimer <= 0) {
        resetPlayer();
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

void GameInvaders::draw(U8G2 &u8g2) {
  char buf[24];

  u8g2.setFont(u8g2_font_5x8_tr);
  snprintf(buf, sizeof(buf), "L%d", (lives < 0) ? 0 : lives);
  u8g2.drawStr(2, 8, buf);
  snprintf(buf, sizeof(buf), "%04d", score);
  u8g2.drawStr(DISPLAY_W - 24, 8, buf);

  for (uint8_t r = 0; r < ENEMY_ROWS; r++) {
    for (uint8_t c = 0; c < ENEMY_COLS; c++) {
      if (alive[r][c]) {
        u8g2.drawBox(enemyX(c), enemyY(r), ENEMY_W, ENEMY_H);
      }
    }
  }

  u8g2.drawBox((int)shipX, SHIP_Y, SHIP_W, SHIP_H);

  if (state == State::PLAYING || state == State::HIT_PAUSE) {
    if (playerBullet.active) {
      u8g2.drawBox((int)playerBullet.x, (int)playerBullet.y, BULLET_W, BULLET_H);
    }
    for (uint8_t i = 0; i < MAX_ENEMY_BULLETS; i++) {
      if (enemyBullets[i].active) {
        u8g2.drawBox((int)enemyBullets[i].x, (int)enemyBullets[i].y, BULLET_W, BULLET_H);
      }
    }
  }

  if (state == State::HIT_PAUSE) {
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
