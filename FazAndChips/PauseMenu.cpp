#include "PauseMenu.h"
#include "Config.h"
#include "UiText.h"
#include <stdio.h>

namespace {
  uint8_t selectedIndex = 0; // 0 = Unpause, 1 = Quit
  const char* kItems[2] = { "UNPAUSE", "QUIT" };
}

void PauseMenu::init() {
  selectedIndex = 0; // always reopen on the safe choice
}

PauseMenuResult PauseMenu::update(ButtonEvent evt) {
  if (evt == ButtonEvent::TAP) {
    selectedIndex = (selectedIndex + 1) % 2;
  } else if (evt == ButtonEvent::HOLD_SELECT) {
    return (selectedIndex == 0) ? PauseMenuResult::RESUME : PauseMenuResult::ASK_QUIT;
  }
  return PauseMenuResult::NONE;
}

void PauseMenu::draw(U8G2 &u8g2) {
  u8g2.drawFrame(0, 0, DISPLAY_W, DISPLAY_H);
  u8g2.drawFrame(2, 2, DISPLAY_W - 4, DISPLAY_H - 4);

  u8g2.setFont(u8g2_font_6x10_tr);
  drawCentered(u8g2, 44, "PAUSED", 6);

  u8g2.setFont(u8g2_font_5x8_tr);
  char rowBuf[16];
  for (uint8_t i = 0; i < 2; i++) {
    uint8_t y = 68 + i * 16;
    snprintf(rowBuf, sizeof(rowBuf), "%s%s", (i == selectedIndex) ? "> " : "  ", kItems[i]);
    drawCentered(u8g2, y, rowBuf, 5);
  }

  u8g2.setFont(u8g2_font_4x6_tr);
  drawCentered(u8g2, DISPLAY_H - 10, "tap: scroll", 4);
  drawCentered(u8g2, DISPLAY_H - 4, "hold: select", 4);
}
