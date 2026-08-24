#pragma once
#include <U8g2lib.h>
#include "ButtonInput.h"

// Reflex #4: blind internal-clock test — hold to start, then tap when
// you THINK exactly 1.0 second has passed. No visible timer while
// running; score is how close (in ms) you landed to 1000ms.
namespace GameOneSecond {
  void init();
  void update(ButtonEvent evt, float dt);
  void draw(U8G2 &u8g2);
}
