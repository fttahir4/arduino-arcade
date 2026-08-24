#pragma once
#include <U8g2lib.h>
#include "ButtonInput.h"

// Reflex #2: plain "wait for the cue, then tap" reaction timer — no
// traffic-light widget, just text. Simplest possible version of the
// shape Traffic Light established; the rest of the category riffs on it.
namespace GameReactionTimer {
  void init();
  void update(ButtonEvent evt, float dt);
  void draw(U8G2 &u8g2);
}
