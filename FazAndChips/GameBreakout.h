#pragma once
#include <U8g2lib.h>
#include "ButtonInput.h"

// Brick-breaker (iPod "Brick" style):
//  - Hold the button to move the paddle; release and it stops exactly
//    where it is (no snap-back to center). Each fresh hold flips
//    direction from the last one, so alternating short holds walk the
//    paddle back and forth, while one long hold just rides to a wall.
//  - Ball bounces off walls/paddle/bricks. Physics run on real elapsed
//    time (dt) rather than a fixed px/frame, so speed stays consistent
//    no matter how long the OLED's I2C refresh actually takes.
//  - 3 lives, score increases per brick (higher rows worth more).
//  - HOLD_EXIT (handled globally in the .ino) returns to the menu anytime.
namespace GameBreakout {
  void init();
  // dt = seconds elapsed since the previous call (clamped by the caller).
  void update(ButtonEvent evt, bool buttonHeld, float dt);
  void draw(U8G2 &u8g2);
}
