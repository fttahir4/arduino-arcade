#pragma once
#include <U8g2lib.h>
#include "ButtonInput.h"

enum class PauseMenuResult : uint8_t { NONE, RESUME, ASK_QUIT };

// The "UNPAUSE / QUIT" screen shown after a triple-tap. Defaults to
// UNPAUSE selected, since that's the safer/likelier choice.
namespace PauseMenu {
  void init();
  PauseMenuResult update(ButtonEvent evt);
  void draw(U8G2 &u8g2);
}
