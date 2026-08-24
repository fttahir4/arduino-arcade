#include "PauseConfirmQuit.h"
#include "Config.h"
#include "UiText.h"
#include <stdio.h>

namespace {
  uint8_t selectedIndex = 1; // 0 = Yes, 1 = No — default to No
  const char* kItems[2] = { "YES", "NO" };
}

void PauseConfirmQuit::init() {
  selectedIndex = 1; // always reopen on the safe choice
}

ConfirmQuitResult PauseConfirmQuit::update(ButtonEvent evt) {
  if (evt == ButtonEvent::TAP) {
    selectedIndex = (selectedIndex + 1) % 2;
  } else if (evt == ButtonEvent::HOLD_SELECT) {
    return (selectedIndex == 0) ? ConfirmQuitResult::QUIT : ConfirmQuitResult::CANCEL;
  }
  return ConfirmQuitResult::NONE;
}

void PauseConfirmQuit::draw(U8G2 &u8g2) {
  u8g2.drawFrame(0, 0, DISPLAY_W, DISPLAY_H);
  u8g2.drawFrame(2, 2, DISPLAY_W - 4, DISPLAY_H - 4);

  u8g2.setFont(u8g2_font_5x8_tr);
  drawCentered(u8g2, 38, "ARE YOU", 5);
  drawCentered(u8g2, 48, "SURE?", 5);

  char rowBuf[16];
  for (uint8_t i = 0; i < 2; i++) {
    uint8_t y = 70 + i * 16;
    snprintf(rowBuf, sizeof(rowBuf), "%s%s", (i == selectedIndex) ? "> " : "  ", kItems[i]);
    drawCentered(u8g2, y, rowBuf, 5);
  }

  u8g2.setFont(u8g2_font_4x6_tr);
  drawCentered(u8g2, DISPLAY_H - 10, "tap: scroll", 4);
  drawCentered(u8g2, DISPLAY_H - 4, "hold: select", 4);
}
