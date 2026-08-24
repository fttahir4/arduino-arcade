#pragma once
#include <U8g2lib.h>
#include "ButtonInput.h"

// Reflex #7: raw tap-speed test — hold to start a 5 second window, tap
// as many times as possible before it ends. Best total tracked.
namespace GameFastestFinger {
  void init();
  void update(ButtonEvent evt, float dt);
  void draw(U8G2 &u8g2);
}
