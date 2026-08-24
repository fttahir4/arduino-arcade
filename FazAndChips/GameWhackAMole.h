#pragma once
#include <U8g2lib.h>
#include "ButtonInput.h"

// Reflex #17: one button means one mole at a time (no picking a hole),
// so it's a straight go/no-go test — a mole randomly pops up in one of
// 3 holes for a fixed 15-second session. Tap while it's up to score;
// tapping while every hole is empty just whiffs, no penalty.
namespace GameWhackAMole {
  void init();
  void update(ButtonEvent evt, float dt);
  void draw(U8G2 &u8g2);
}
