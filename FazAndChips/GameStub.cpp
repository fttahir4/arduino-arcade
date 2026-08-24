#include "GameStub.h"
#include "Config.h"
#include "GameCatalog.h"
#include "UiText.h"

void GameStub::init() {
  // Nothing to do — draw() reads GameCatalog::selected() fresh each time.
}

void GameStub::update(ButtonEvent /*evt*/) {
  // Nothing to do yet — exit-to-list is handled globally.
}

void GameStub::draw(U8G2 &u8g2) {
  const GameCatalogEntry& entry = GameCatalog::get(GameCatalog::selected());

  u8g2.setFont(u8g2_font_5x8_tr);
  u8g2.setClipWindow(4, 26, DISPLAY_W - 4, 52);
  drawWrappedTitle(u8g2, entry.name, 36, 48, 5);
  u8g2.setMaxClipWindow();

  drawCentered(u8g2, 66, "coming soon", 5);

  u8g2.setFont(u8g2_font_4x6_tr);
  drawCentered(u8g2, DISPLAY_H - 4, "hold to go back", 4);
}
