#include "CategoryMenu.h"
#include "Config.h"
#include "UiText.h"

namespace {
  uint8_t selectedIndex = 0;
}

void CategoryMenu::init() {
  // Deliberately don't reset selectedIndex — coming back "up" from a
  // game menu should land on the category you were just in.
}

bool CategoryMenu::update(ButtonEvent evt) {
  if (evt == ButtonEvent::TAP) {
    selectedIndex = (selectedIndex + 1) % (uint8_t)Category::COUNT;
  } else if (evt == ButtonEvent::HOLD_SELECT) {
    return true;
  }
  return false;
}

Category CategoryMenu::selected() {
  return (Category)selectedIndex;
}

void CategoryMenu::draw(U8G2 &u8g2) {
  u8g2.drawFrame(0, 0, DISPLAY_W, DISPLAY_H);
  u8g2.drawFrame(2, 2, DISPLAY_W - 4, DISPLAY_H - 4);

  u8g2.setFont(u8g2_font_5x8_tr);
  drawCentered(u8g2, 12, "FAZ N CHIPS", 5);

  u8g2.setFont(u8g2_font_4x6_tr);
  drawCentered(u8g2, 22, "100 GAMES", 4);
  drawCentered(u8g2, 29, "1 BUTTON", 4);

  // Rows are centered; the selected one gets a solid highlight bar with
  // inverted text instead of a "> " prefix, since a fixed-position arrow
  // doesn't work once every row sits at a different x.
  const uint8_t ROW_H = 15;
  const uint8_t START_Y = 50;
  const uint8_t ROW_MARGIN_X = 4;
  const uint8_t ROW_W = DISPLAY_W - 2 * ROW_MARGIN_X;
  u8g2.setFont(u8g2_font_5x8_tr);
  for (uint8_t i = 0; i < (uint8_t)Category::COUNT; i++) {
    uint8_t y = START_Y + i * ROW_H;
    bool selected = (i == selectedIndex);
    if (selected) {
      u8g2.setDrawColor(1);
      u8g2.drawBox(ROW_MARGIN_X, y - 8, ROW_W, 11);
      u8g2.setDrawColor(0);
      drawCentered(u8g2, y, kCategoryNames[i], 5);
      u8g2.setDrawColor(1);
    } else {
      drawCentered(u8g2, y, kCategoryNames[i], 5);
    }
  }

  u8g2.setFont(u8g2_font_4x6_tr);
  drawCentered(u8g2, DISPLAY_H - 10, "tap: scroll", 4);
  drawCentered(u8g2, DISPLAY_H - 4, "hold: select", 4);
}
