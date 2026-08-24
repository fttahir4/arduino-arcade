#pragma once
#include <U8g2lib.h>
#include "ButtonInput.h"
#include "Category.h"

// The 20-item, one-category-at-a-time game list. Same tap/double-tap/hold
// vocabulary as the old flat menu (tap scrolls, double-tap jumps a fixed
// 5-item page, hold selects), just scoped to whichever category the
// player picked.
namespace GameMenu {
  void init(Category cat);
  // Returns true when a game was chosen (hold-select) — GameCatalog's
  // selected() will already be set to the flat catalog index by then.
  bool update(ButtonEvent evt);
  void draw(U8G2 &u8g2);
}
