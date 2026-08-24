#include "BootSplash.h"
#include "Config.h"
#include "UiText.h"

void BootSplash::draw(U8G2 &u8g2) {
  u8g2.drawFrame(0, 0, DISPLAY_W, DISPLAY_H);
  u8g2.drawFrame(2, 2, DISPLAY_W - 4, DISPLAY_H - 4);

  // "FAZ N CHIPS" stacked across two lines (same reason as everywhere
  // else in this project — at 11 characters it's wider than the 64px
  // screen on one line).
  u8g2.setFont(u8g2_font_6x10_tr);
  drawCentered(u8g2, 50, "FAZ N", 6);
  drawCentered(u8g2, 62, "CHIPS", 6);

  u8g2.drawHLine(14, 68, DISPLAY_W - 28);

  u8g2.setFont(u8g2_font_5x8_tr);
  drawCentered(u8g2, 82, "100 GAMES", 5);
  drawCentered(u8g2, 92, "1 BUTTON", 5);
}
