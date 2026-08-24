#pragma once
#include <Arduino.h>

// Discrete events produced by a single active-low button.
//   TAP         quick press+release (< kHoldSelectMs)
//   HOLD_SELECT press held >= kHoldSelectMs but released before kHoldExitMs
//   HOLD_EXIT   press held >= kHoldExitMs — fires ONCE, immediately, while
//               still held (no need to release). Every game should treat
//               this as "go back to the menu now".
enum class ButtonEvent : uint8_t {
  NONE = 0,
  TAP,
  HOLD_SELECT,
  HOLD_EXIT
};

class ButtonInput {
public:
  explicit ButtonInput(uint8_t pin);

  void begin();

  // Call once per loop(). Returns at most one event per call.
  ButtonEvent update();

  // True while the button is currently held down (debounced).
  bool isPressed() const { return _stableState; }

private:
  static const unsigned long kDebounceMs   = 30;
  static const unsigned long kHoldSelectMs = 600;
  static const unsigned long kHoldExitMs   = 2200;

  uint8_t _pin;
  bool _stableState;            // debounced logical state (true = pressed)
  bool _lastRawState;
  unsigned long _lastDebounceTime;
  unsigned long _pressStartTime;
  bool _exitFired;              // guards against repeat HOLD_EXIT while held
};
