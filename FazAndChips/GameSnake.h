#pragma once
#include <U8g2lib.h>
#include "ButtonInput.h"

// One-Button Snake: moves forward automatically on a grid; TAP rotates
// the heading 90 degrees clockwise (UP -> RIGHT -> DOWN -> LEFT -> UP).
// Because a single tap can only ever turn 90 degrees, you can never
// double back into your own neck with one tap — a second very-fast tap
// is still guarded against turning into an instant reversal.
namespace GameSnake {
  void init();
  // dt = seconds elapsed since the previous call (clamped by the caller).
  void update(ButtonEvent evt, float dt);
  void draw(U8G2 &u8g2);
}
