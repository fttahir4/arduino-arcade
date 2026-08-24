#pragma once
#include <U8g2lib.h>
#include "ButtonInput.h"
#include "Category.h"

namespace CategoryMenu {
  void init();
  // Returns true when a category was chosen (hold-select) — call
  // selected() to find out which.
  bool update(ButtonEvent evt);
  void draw(U8G2 &u8g2);
  Category selected();
}
