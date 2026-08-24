#pragma once
#include <U8g2lib.h>
#include "ButtonInput.h"

// Reflex #9: this is "Color Reaction" reworked for a monochrome screen
// per the pattern-language convention (see ROADMAP.md) — a target FILL
// PATTERN is shown at the top (solid / outline / stripes / checker),
// then a swatch box cycles through random patterns. Tap only when the
// swatch matches the target; tapping on any other pattern is a fail.
namespace GameColorReaction {
  void init();
  void update(ButtonEvent evt, float dt);
  void draw(U8G2 &u8g2);
}
