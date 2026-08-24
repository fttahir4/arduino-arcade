#pragma once
#include <U8g2lib.h>
#include "ButtonInput.h"

// Reflex #16: single lane, pure vertical timing (no lane-switching,
// unlike Catch!) — an object drops straight down, tap it while it's
// inside the catch band near the bottom. Speed climbs with each catch;
// streak ends on the first miss.
namespace GameFallingCatch {
  void init();
  void update(ButtonEvent evt, float dt);
  void draw(U8G2 &u8g2);
}
