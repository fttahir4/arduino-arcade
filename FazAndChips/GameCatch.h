#pragma once
#include <U8g2lib.h>
#include "ButtonInput.h"

// Reflex #15: 3-lane catcher. Tap cycles the catcher one lane to the
// right (wraps). Objects fall in a random lane; catch it by being in
// the right lane when it lands. 3 misses and it's over; score = catches.
namespace GameCatch {
  void init();
  void update(ButtonEvent evt, float dt);
  void draw(U8G2 &u8g2);
}
