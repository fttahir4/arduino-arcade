#pragma once
#include <U8g2lib.h>
#include "ButtonInput.h"

// Reflex #8: a cue box flashes either a SOLID fill ("go", per the
// pattern-language convention — tap it) or a STRIPED fill (a decoy —
// don't tap it, let it pass). Streak of correct taps in a row is your
// score; a wrong tap or a missed solid cue ends the run.
namespace GameDontTap {
  void init();
  void update(ButtonEvent evt, float dt);
  void draw(U8G2 &u8g2);
}
