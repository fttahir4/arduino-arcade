#pragma once
#include <U8g2lib.h>
#include "ButtonInput.h"

// Reflex #19: a lander falls under gravity; each tap fires a brief
// thrust burst that cuts descent speed. Land (reach the pad) below the
// safe-speed threshold for a soft landing; score is how soft (lower =
// better), tracked only for safe landings.
namespace GamePerfectLanding {
  void init();
  void update(ButtonEvent evt, float dt);
  void draw(U8G2 &u8g2);
}
