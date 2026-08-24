#include "TripleTap.h"

namespace {
  const unsigned long WINDOW_MS = 900; // all 3 taps must land within this span
  unsigned long timestamps[3] = {0, 0, 0};
  uint8_t count = 0;
}

void TripleTap::reset() {
  count = 0;
  timestamps[0] = timestamps[1] = timestamps[2] = 0;
}

bool TripleTap::feed(unsigned long nowMs) {
  timestamps[0] = timestamps[1];
  timestamps[1] = timestamps[2];
  timestamps[2] = nowMs;
  if (count < 3) count++;

  if (count >= 3 && (timestamps[2] - timestamps[0]) <= WINDOW_MS) {
    reset();
    return true;
  }
  return false;
}
