#pragma once
#include <U8g2lib.h>
#include "ButtonInput.h"

// Reflex #10: a fixed reference pattern sits on top, a candidate swatch
// cycles below it — tap the instant the candidate matches the reference.
// Same pattern-language vocabulary as Color Reaction, but a side-by-side
// visual match instead of a remembered target label.
namespace GameQuickMatch {
  void init();
  void update(ButtonEvent evt, float dt);
  void draw(U8G2 &u8g2);
}
