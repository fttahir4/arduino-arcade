#include "GameMenu.h"
#include "Config.h"
#include "GameCatalog.h"
#include "UiText.h"
#include <Arduino.h>
#include <stdio.h>
#include <string.h>

namespace {

Category currentCategory = Category::ACTION;
uint8_t categoryOffset = 0; // currentCategory * GAMES_PER_CATEGORY
uint8_t selectedIndex = 0;  // 0..19, within the category

// ---- Layout ----
const uint8_t ROW_H = 13;
const uint8_t LIST_START_Y = 34;
const int8_t  VISIBLE_ROWS = 5;
// Rows are centered rather than left-aligned with a "> " prefix — the
// selected row gets a solid highlight bar with inverted text instead,
// since a fixed-position arrow doesn't work once every row sits at a
// different x.
const uint8_t ROW_MARGIN_X = 4;
const uint8_t ROW_W = DISPLAY_W - 2 * ROW_MARGIN_X; // 56px usable width
// Rows use the smaller 4x6 font (not the 5x8 used for titles/prompts)
// specifically so more names fit fully centered without needing the
// marquee/clip fallback — at 4px/char, 90/100 catalog names fit in
// ROW_W outright, versus 53/100 at 5px/char.
const int CHAR_W = 4;

// ---- Multi-tap paging — local to this menu only, same reasoning as
// before: keeping it out of ButtonInput means every game's own taps stay
// instant. Counts up to 3 taps within the window: 1 = scroll one item,
// 2 = jump to the next page, 3 = jump BACK to the previous page (added
// after accidentally double-tapping past a page with no way back).
// Because we now have to wait to see whether a 2nd/3rd tap follows, the
// double-tap page-jump is no longer instant on the 2nd tap the way it
// used to be — it waits out the window too, so a 3rd tap can still
// override it. That's a ~350ms cost for gesture safety.
const unsigned long TAP_WINDOW_MS = 350;
int tapCount = 0;
unsigned long lastTapAt = 0;

// ---- Marquee (news-ticker) state for whichever row is selected ----
int8_t lastMarqueeIndex = -1;
float marqueeOffset = 0;
float marqueePauseLeft = 0;
unsigned long lastMarqueeMillis = 0;
const float MARQUEE_PAUSE_SECONDS = 0.7f;
const float MARQUEE_SPEED_PPS = 18.0f;
const uint8_t MARQUEE_GAP_PX = 12;

int textWidthPx(const char* s) { return (int)strlen(s) * CHAR_W; }

} // namespace

void GameMenu::init(Category cat) {
  currentCategory = cat;
  categoryOffset = (uint8_t)cat * GAMES_PER_CATEGORY;
  selectedIndex = 0;
  tapCount = 0;
  lastMarqueeIndex = -1;
}

namespace {
  void jumpPage(int8_t direction) {
    uint8_t totalPages = (GAMES_PER_CATEGORY + VISIBLE_ROWS - 1) / VISIBLE_ROWS;
    uint8_t currentPage = selectedIndex / VISIBLE_ROWS;
    uint8_t newPage = (currentPage + totalPages + direction) % totalPages;
    selectedIndex = newPage * VISIBLE_ROWS;
  }
}

bool GameMenu::update(ButtonEvent evt) {
  unsigned long now = millis();

  if (evt == ButtonEvent::HOLD_SELECT) {
    tapCount = 0;
    GameCatalog::setSelected(categoryOffset + selectedIndex);
    return true;
  }

  if (evt == ButtonEvent::TAP) {
    if (tapCount > 0 && (now - lastTapAt) <= TAP_WINDOW_MS) {
      tapCount++;
    } else {
      tapCount = 1;
    }
    lastTapAt = now;

    if (tapCount >= 3) {
      // Triple-tap — jump BACK to the previous page, right away (3 is
      // the max we care about, no need to wait for a possible 4th).
      jumpPage(-1);
      tapCount = 0;
    }
  } else if (tapCount > 0 && (now - lastTapAt) > TAP_WINDOW_MS) {
    if (tapCount == 1) {
      selectedIndex = (selectedIndex + 1) % GAMES_PER_CATEGORY;
    } else if (tapCount == 2) {
      jumpPage(1);
    }
    tapCount = 0;
  }

  return false;
}

void GameMenu::draw(U8G2 &u8g2) {
  char buf[24];

  u8g2.drawFrame(0, 0, DISPLAY_W, DISPLAY_H);
  u8g2.drawFrame(2, 2, DISPLAY_W - 4, DISPLAY_H - 4);

  u8g2.setFont(u8g2_font_5x8_tr);
  drawCentered(u8g2, 12, kCategoryNames[(uint8_t)currentCategory], 5);

  unsigned long nowMs = millis();
  float dt = (lastMarqueeMillis == 0) ? 0.0f : (nowMs - lastMarqueeMillis) / 1000.0f;
  lastMarqueeMillis = nowMs;
  if (dt > 0.1f) dt = 0.1f;
  if (selectedIndex != lastMarqueeIndex) {
    lastMarqueeIndex = selectedIndex;
    marqueeOffset = 0;
    marqueePauseLeft = MARQUEE_PAUSE_SECONDS;
  }

  // Fixed pages of VISIBLE_ROWS items — page 1 is always items 1-5, etc.
  uint8_t currentPage = selectedIndex / VISIBLE_ROWS;
  int8_t firstVisible = currentPage * VISIBLE_ROWS;

  // Rows use the smaller 4x6 font so more names fit fully centered (see
  // CHAR_W comment above) — switch here, then switch back to 5x8 after
  // the loop for the "#XX/XX" counter below.
  u8g2.setFont(u8g2_font_4x6_tr);

  for (int8_t row = 0; row < VISIBLE_ROWS; row++) {
    int8_t i = firstVisible + row;
    if (i < 0 || i >= (int8_t)GAMES_PER_CATEGORY) continue;
    uint8_t y = LIST_START_Y + row * ROW_H;
    bool selected = (i == (int8_t)selectedIndex);

    const GameCatalogEntry& entry = GameCatalog::get(categoryOffset + i);

    snprintf(buf, sizeof(buf), entry.implemented ? "%s" : "%s*", entry.name);
    int textW = textWidthPx(buf);

    if (selected) {
      u8g2.setDrawColor(1);
      u8g2.drawBox(ROW_MARGIN_X, y - 6, ROW_W, 9);
      u8g2.setDrawColor(0);
    }

    // Every row is clipped to its column, selected or not, so a long
    // name can't draw through the border.
    u8g2.setClipWindow(ROW_MARGIN_X, y - 6, ROW_MARGIN_X + ROW_W, y + 2);

    if (textW <= (int)ROW_W) {
      drawCentered(u8g2, y, buf, CHAR_W);
    } else if (selected) {
      // Too long even centered — marquee-scroll it (selected row only;
      // a non-selected row just shows a static clipped preview below).
      if (marqueePauseLeft > 0) {
        marqueePauseLeft -= dt;
      } else {
        marqueeOffset += MARQUEE_SPEED_PPS * dt;
      }
      float totalW = textW + MARQUEE_GAP_PX;
      if (marqueeOffset >= totalW) marqueeOffset -= totalW;

      int baseX = ROW_MARGIN_X - (int)marqueeOffset;
      u8g2.drawStr(baseX, y, buf);
      u8g2.drawStr(baseX + (int)totalW, y, buf);
    } else {
      // Not selected and too long to center — a static left-aligned
      // clipped preview (shows the start of the name) rather than a
      // symmetric center-clip that would hide both ends.
      u8g2.drawStr(ROW_MARGIN_X, y, buf);
    }

    u8g2.setMaxClipWindow();
    if (selected) u8g2.setDrawColor(1);
  }

  u8g2.setFont(u8g2_font_5x8_tr);
  snprintf(buf, sizeof(buf), "#%02d / %02d", selectedIndex + 1, GAMES_PER_CATEGORY);
  drawCentered(u8g2, DISPLAY_H - 32, buf, 5);

  u8g2.setFont(u8g2_font_4x6_tr);
  drawCentered(u8g2, DISPLAY_H - 22, "tap: scroll", 4);
  drawCentered(u8g2, DISPLAY_H - 16, "dbl-tap: next", 4);
  drawCentered(u8g2, DISPLAY_H - 10, "tri-tap: prev", 4);
  drawCentered(u8g2, DISPLAY_H - 4, "hold: select", 4);
}
