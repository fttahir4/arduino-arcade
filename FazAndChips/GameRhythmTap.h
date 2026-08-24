#pragma once
#include <U8g2lib.h>
#include "ButtonInput.h"

// Reflex #20 (finale): 8 beats at a fixed tempo. A sweep bar fills once
// per beat; tap while it's inside the marked window near the end of the
// sweep to score that beat. Final score is beats hit out of 8, best
// tracked across sessions — a fitting capstone that leans on every
// timing skill the rest of the category built up.
namespace GameRhythmTap {
  void init();
  void update(ButtonEvent evt, float dt);
  void draw(U8G2 &u8g2);
}
