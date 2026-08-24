#pragma once
#include <U8g2lib.h>
#include <string.h>
#include "Config.h"

// Draws `text` horizontally centered on the 64px-wide display, given the
// fixed per-character pixel width of whichever font is currently set:
//   6  for u8g2_font_6x10_tr
//   5  for u8g2_font_5x8_tr
//   4  for u8g2_font_4x6_tr
// Used for short prompts/results/hints so they land dead-center instead
// of an eyeballed x that's slightly off or crowds an edge. Scrollable
// list rows (game/category lists) stay left-aligned on purpose — this
// is for one-off status lines, not for list content.
inline void drawCentered(U8G2 &u8g2, int y, const char* text, int charW) {
  int w = (int)strlen(text) * charW;
  int x = (DISPLAY_W - w) / 2;
  if (x < 2) x = 2;
  u8g2.drawStr(x, y, text);
}

// Draws a title that might be too wide for one line — tries a single
// centered line first, and if that would overflow, breaks it into two
// centered lines at whichever space sits closest to the middle (e.g.
// "One-Second Challenge" -> "One-Second" / "Challenge"). Falls back to
// drawing the whole thing as one (possibly clipped, if the caller set a
// clip window) line if there's no space to break on. y1/y2 are the
// baselines to use for line 1 and line 2; when everything fits on one
// line, only y1 is used.
inline void drawWrappedTitle(U8G2 &u8g2, const char* text, int y1, int y2, int charW) {
  int len = (int)strlen(text);
  int w = len * charW;
  if (w <= DISPLAY_W - 4) {
    drawCentered(u8g2, y1, text, charW);
    return;
  }

  int mid = len / 2;
  int bestSplit = -1, bestDist = 1000;
  for (int i = 0; i < len; i++) {
    if (text[i] == ' ') {
      int dist = mid - i;
      if (dist < 0) dist = -dist;
      if (dist < bestDist) { bestDist = dist; bestSplit = i; }
    }
  }

  if (bestSplit < 0) {
    // No space anywhere (single long word) — nothing sensible to break
    // on, so just draw it as one line; the caller's clip window (if
    // any) keeps it from drawing through the frame border.
    drawCentered(u8g2, y1, text, charW);
    return;
  }

  char line1[32], line2[32];
  int len1 = bestSplit;
  int len2 = len - bestSplit - 1;
  if (len1 > (int)sizeof(line1) - 1) len1 = sizeof(line1) - 1;
  if (len2 > (int)sizeof(line2) - 1) len2 = sizeof(line2) - 1;
  strncpy(line1, text, len1); line1[len1] = '\0';
  strncpy(line2, text + bestSplit + 1, len2); line2[len2] = '\0';

  drawCentered(u8g2, y1, line1, charW);
  drawCentered(u8g2, y2, line2, charW);
}
