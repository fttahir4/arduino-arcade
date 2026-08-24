#pragma once
#include <Arduino.h>

// Detects three taps landing within a rolling time window — the pause
// gesture. Deliberately kept OUT of ButtonInput's own event set, same
// reasoning as GameMenu's local double-tap: if every TAP had to wait to
// see whether a 2nd and 3rd were coming, every game's ordinary tap (fire,
// turn, flap...) would feel delayed. Instead, taps 1 and 2 still reach
// the active game normally; only once a 3rd tap confirms the gesture
// does the caller intercept that one and route to the pause menu instead
// (see FazAndChips.ino) — so pausing costs the game one incidental tap
// input, but nothing is ever laggy.
namespace TripleTap {
  void reset();
  // Call once per TAP event while in a gameplay state. Returns true the
  // instant the 3rd tap of a window lands.
  bool feed(unsigned long nowMs);
}
