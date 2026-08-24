#pragma once
#include <U8g2lib.h>
#include "ButtonInput.h"

// Reflex #1: classic red -> yellow -> green light. Tap the instant it
// turns green; tapping during red or yellow is a false start. Tracks
// your best reaction time for the session (resets on power-cycle only,
// there's no persistent storage here).
namespace GameTrafficLight {
  void init();
  void update(ButtonEvent evt, float dt);
  void draw(U8G2 &u8g2);
}
