#pragma once
#include <U8g2lib.h>

// One-shot title card shown for SPLASH_DURATION_MS at power-on, before
// the CategoryMenu takes over. Not part of the AppState hierarchy —
// it's drawn once from setup(), not something you can navigate back to.
namespace BootSplash {
  void draw(U8G2 &u8g2);
}
