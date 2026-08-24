#pragma once
#include <U8g2lib.h>
#include "ButtonInput.h"

// Reflex #14: two lanes. Tap to switch which one you're standing in.
// Hazards (drawn with the dashed-outline "hazard" pattern per the
// pattern-language convention — the "red" of the original pitch)
// scroll down one lane at a time; be in the OTHER lane when one lands
// or it's game over. Speed ramps up with each one dodged.
namespace GameAvoidRed {
  void init();
  void update(ButtonEvent evt, float dt);
  void draw(U8G2 &u8g2);
}
