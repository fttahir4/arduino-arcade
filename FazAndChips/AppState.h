#pragma once
#include <stdint.h>

// Navigation states, plus one value per *implemented* game, plus a single
// shared GAME_STUB used by every not-yet-built catalog entry. We don't
// need a unique AppState per game (that wouldn't scale to 100) — which
// specific game is active is tracked separately by GameCatalog's
// "selected index," and GameStub / the confirm screen just read that.
enum class AppState : uint8_t {
  CATEGORY_MENU = 0,
  GAME_MENU,
  GAME_CONFIRM,
  BREAKOUT,
  SNAKE,
  SPACE_INVADERS,
  TRAFFIC_LIGHT,
  REACTION_TIMER,
  QUICK_DRAW,
  ONE_SECOND,
  COUNTDOWN,
  STOPWATCH,
  FASTEST_FINGER,
  DONT_TAP,
  COLOR_REACTION,
  QUICK_MATCH,
  PERFECT_TIMING,
  STOP_BAR,
  TARGET_SHOOTER,
  AVOID_RED,
  CATCH_GAME,
  FALLING_CATCH,
  WHACK_A_MOLE,
  BALANCE_GAME,
  PERFECT_LANDING,
  RHYTHM_TAP,
  GAME_STUB,
  PAUSE_MENU,
  PAUSE_CONFIRM_QUIT
};
