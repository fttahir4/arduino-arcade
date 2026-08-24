#pragma once
#include <U8g2lib.h>
#include "ButtonInput.h"

enum class ConfirmQuitResult : uint8_t { NONE, QUIT, CANCEL };

// "ARE YOU SURE?" YES / NO screen, reached from PauseMenu's QUIT option.
// Defaults to NO selected — quitting should take a deliberate extra
// scroll, not be the path of least resistance.
namespace PauseConfirmQuit {
  void init();
  ConfirmQuitResult update(ButtonEvent evt);
  void draw(U8G2 &u8g2);
}
