#include "ButtonInput.h"

ButtonInput::ButtonInput(uint8_t pin)
  : _pin(pin), _stableState(false), _lastRawState(false),
    _lastDebounceTime(0), _pressStartTime(0), _exitFired(false) {}

void ButtonInput::begin() {
  pinMode(_pin, INPUT_PULLUP);
  _stableState = false;
  _lastRawState = false;
  _lastDebounceTime = millis();
  _pressStartTime = 0;
  _exitFired = false;
}

ButtonEvent ButtonInput::update() {
  bool raw = (digitalRead(_pin) == LOW); // active low
  unsigned long now = millis();

  if (raw != _lastRawState) {
    _lastDebounceTime = now;
    _lastRawState = raw;
  }

  ButtonEvent evt = ButtonEvent::NONE;

  if ((now - _lastDebounceTime) > kDebounceMs) {
    if (raw != _stableState) {
      _stableState = raw;

      if (_stableState) {
        // Rising edge: press just started.
        _pressStartTime = now;
        _exitFired = false;
      } else {
        // Falling edge: press just ended — decide tap vs. hold-select.
        // (If HOLD_EXIT already fired for this press, stay silent so we
        // don't also emit a trailing TAP/HOLD_SELECT on release.)
        if (!_exitFired) {
          unsigned long heldFor = now - _pressStartTime;
          if (heldFor >= kHoldSelectMs) {
            evt = ButtonEvent::HOLD_SELECT;
          } else {
            evt = ButtonEvent::TAP;
          }
        }
      }
    }
  }

  // HOLD_EXIT fires immediately once the threshold is crossed, without
  // waiting for release, so "hold ~2-3s to exit" works mid-game.
  if (_stableState && !_exitFired && (now - _pressStartTime) >= kHoldExitMs) {
    _exitFired = true;
    evt = ButtonEvent::HOLD_EXIT;
  }

  return evt;
}
