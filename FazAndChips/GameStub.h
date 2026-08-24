#pragma once
#include <U8g2lib.h>
#include "ButtonInput.h"

// Placeholder screen shown for any catalog entry that isn't built yet.
// Reads which game via GameCatalog::selected() — set by GameMenu when
// the player chose it — so it doesn't need a name passed in.
// Holding the button (HOLD_EXIT) is handled globally in the .ino and
// always steps back to that category's game list.
namespace GameStub {
  void init();
  void update(ButtonEvent evt);
  void draw(U8G2 &u8g2);
}
