#pragma once
#include <U8g2lib.h>
#include "ButtonInput.h"

// Reflex #5: a solid bar visibly drains over 3 seconds — tap the
// instant you think it hits empty. Unlike One-Second Challenge this one
// gives you a visual cue to track, just not a numeric one.
namespace GameCountdown {
  void init();
  void update(ButtonEvent evt, float dt);
  void draw(U8G2 &u8g2);
}
