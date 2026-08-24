#pragma once
#include "AppState.h"
#include "Category.h"

struct GameCatalogEntry {
  const char* name;
  AppState state;   // BREAKOUT / SNAKE (implemented) or GAME_STUB (not yet)
  bool implemented;
};

// Flat 100-entry table, laid out as 5 contiguous blocks of 20 — Action,
// Puzzle, Reflex, Sports, Adventure, in that order — so index =
// category*GAMES_PER_CATEGORY + positionWithinCategory.
extern const GameCatalogEntry kCatalog[TOTAL_GAMES];

namespace GameCatalog {
  const GameCatalogEntry& get(uint8_t flatIndex);
  uint8_t indexFor(Category cat, uint8_t withinCategory);

  // The game the player most recently chose from a GameMenu — set there,
  // read by GameConfirm and GameStub so neither needs it threaded through
  // as a parameter everywhere.
  void setSelected(uint8_t flatIndex);
  uint8_t selected();
}
