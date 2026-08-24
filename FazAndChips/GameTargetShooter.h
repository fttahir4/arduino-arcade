#pragma once
#include <U8g2lib.h>
#include "ButtonInput.h"

// Reflex #13: a target scrolls continuously left-to-right (wraps, not
// ping-pong) past a fixed reticle. Tap while it's inside the reticle's
// tolerance zone to score a hit; speed ramps up each hit. A miss (wrong
// tap, or the target passing through untapped) ends the streak.
namespace GameTargetShooter {
  void init();
  void update(ButtonEvent evt, float dt);
  void draw(U8G2 &u8g2);
}
