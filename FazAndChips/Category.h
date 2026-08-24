#pragma once
#include <stdint.h>

// Ordered easiest-to-finish -> hardest overall (see ROADMAP.md), not
// alphabetically or by theme — this is the order the top-level menu
// shows them in.
enum class Category : uint8_t { REFLEX = 0, SPORTS, ACTION, PUZZLE, ADVENTURE, COUNT };

const uint8_t GAMES_PER_CATEGORY = 20;
const uint8_t TOTAL_GAMES = GAMES_PER_CATEGORY * (uint8_t)Category::COUNT; // 100

extern const char* kCategoryNames[(uint8_t)Category::COUNT];
