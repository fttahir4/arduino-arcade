#pragma once
#include <U8g2lib.h>
#include "ButtonInput.h"

// Reflex #18: a needle randomly drifts off-center; tap to nudge it back.
// Drift accelerates the longer you survive. Game over when it tips past
// the safe zone; score is how long (ms) you kept it balanced.
namespace GameBalance {
  void init();
  void update(ButtonEvent evt, float dt);
  void draw(U8G2 &u8g2);
}
