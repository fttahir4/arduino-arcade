#pragma once
#include <U8g2lib.h>
#include "ButtonInput.h"

// Reflex #12: same ping-pong-marker idea as Perfect Timing, but run-based
// instead of single-shot — a vertical bar, tap to stop it in the zone,
// and the zone shrinks every round you clear. One miss ends the run;
// score is rounds survived.
namespace GameStopBar {
  void init();
  void update(ButtonEvent evt, float dt);
  void draw(U8G2 &u8g2);
}
