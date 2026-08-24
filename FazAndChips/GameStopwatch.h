#pragma once
#include <U8g2lib.h>
#include "ButtonInput.h"

// Reflex #6: unlike One-Second/Countdown, the clock IS visible here —
// hold to start a live running stopwatch, tap to stop as close as
// possible to a randomized target time. Tests precise stop-reaction
// against a number you can actually see, rather than blind timing.
namespace GameStopwatch {
  void init();
  void update(ButtonEvent evt, float dt);
  void draw(U8G2 &u8g2);
}
