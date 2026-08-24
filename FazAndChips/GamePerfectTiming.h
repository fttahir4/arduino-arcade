#pragma once
#include <U8g2lib.h>
#include "ButtonInput.h"

// Reflex #11: a marker ping-pongs along a horizontal bar. Tap the
// instant it's inside the outlined "sweet spot" in the middle. One tap
// per round, scored by how many pixels off-center you were.
namespace GamePerfectTiming {
  void init();
  void update(ButtonEvent evt, float dt);
  void draw(U8G2 &u8g2);
}
