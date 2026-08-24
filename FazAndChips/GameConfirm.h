#pragma once
#include <U8g2lib.h>
#include "ButtonInput.h"
#include "AppState.h"

// The "PRESS HOLD TO START" title-card shown after picking a game from
// a GameMenu, before actually launching it.
namespace GameConfirm {
  void init();
  // Returns the AppState to launch into once the player holds to start
  // (BREAKOUT / SNAKE / GAME_STUB), or GAME_CONFIRM to keep waiting.
  AppState update(ButtonEvent evt);
  void draw(U8G2 &u8g2);
}
