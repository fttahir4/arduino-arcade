#pragma once
#include <U8g2lib.h>
#include "ButtonInput.h"

// Space Invaders — reference build for the Action category's
// "auto-shooter" family (Missile Command, Laser Defender, Cannon
// Defense, Tank Battle, Pirate Battle, Galaga will reuse this shape).
//
// Controls: hold the button to drive the ship right, release and it
// drives left — same "hold to move" pattern as Breakout's paddle, which
// tested better than autonomous drift + tap-to-reverse. TAP fires a
// shot; only one player bullet is on screen at a time (matches the
// original arcade rule, and keeps collision checks cheap).
namespace GameInvaders {
  void init();
  void update(ButtonEvent evt, bool buttonHeld, float dt);
  void draw(U8G2 &u8g2);
}
