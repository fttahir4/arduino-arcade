#pragma once
#include <U8g2lib.h>
#include "ButtonInput.h"

// Reflex #3: duel-flavored reaction test — wait for "FIRE!", tap fast.
// Same shape as Reaction Timer, tighter timeout and a reticle motif to
// keep it visually distinct.
namespace GameQuickDraw {
  void init();
  void update(ButtonEvent evt, float dt);
  void draw(U8G2 &u8g2);
}
