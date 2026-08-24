#include "GameConfirm.h"
#include "Config.h"
#include "GameCatalog.h"
#include "UiText.h"
#include <string.h>

void GameConfirm::init() {
  // Nothing to reset — always reads GameCatalog::selected() fresh.
}

AppState GameConfirm::update(ButtonEvent evt) {
  if (evt == ButtonEvent::HOLD_SELECT) {
    return GameCatalog::get(GameCatalog::selected()).state;
  }
  return AppState::GAME_CONFIRM;
}

void GameConfirm::draw(U8G2 &u8g2) {
  u8g2.drawFrame(0, 0, DISPLAY_W, DISPLAY_H);
  u8g2.drawFrame(2, 2, DISPLAY_W - 4, DISPLAY_H - 4);

  const GameCatalogEntry& entry = GameCatalog::get(GameCatalog::selected());

  // Names that don't fit one line (e.g. "One-Second Challenge") wrap
  // onto a second line at the nearest word break instead of getting cut
  // off mid-word — the clip window is just a safety net for the rare
  // single-word name that's still too long even on its own line.
  u8g2.setFont(u8g2_font_5x8_tr);
  u8g2.setClipWindow(4, 38, DISPLAY_W - 4, 64);
  drawWrappedTitle(u8g2, entry.name, 48, 60, 5);
  u8g2.setMaxClipWindow();

  drawCentered(u8g2, 78, "PRESS HOLD", 5);
  drawCentered(u8g2, 88, "TO START", 5);

  u8g2.setFont(u8g2_font_4x6_tr);
  drawCentered(u8g2, DISPLAY_H - 4, "hold: start", 4);
}
