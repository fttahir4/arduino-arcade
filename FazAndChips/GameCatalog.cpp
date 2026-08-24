#include "GameCatalog.h"

const char* kCategoryNames[(uint8_t)Category::COUNT] = {
  "REFLEX", "SPORTS", "ACTION", "PUZZLE", "ADVENTURE"
};

namespace {
  // AppState::GAME_STUB shorthand so the table below stays readable.
  const AppState S = AppState::GAME_STUB;
}

const GameCatalogEntry kCatalog[TOTAL_GAMES] = {
  // ---- REFLEX (0-19) — all 20 built ----
  { "Reaction Timer",     AppState::REACTION_TIMER, true },
  { "Quick Draw",         AppState::QUICK_DRAW, true },
  { "Stop the Bar",       AppState::STOP_BAR, true },
  { "Perfect Landing",    AppState::PERFECT_LANDING, true },
  { "Whack-a-Mole",       AppState::WHACK_A_MOLE, true },
  { "Don't Tap",          AppState::DONT_TAP, true },
  { "Traffic Light",      AppState::TRAFFIC_LIGHT, true },
  { "Target Shooter",     AppState::TARGET_SHOOTER, true },
  { "Catch!",             AppState::CATCH_GAME, true },
  { "Balance",            AppState::BALANCE_GAME, true },
  { "Countdown",          AppState::COUNTDOWN, true },
  { "Stopwatch Challenge",AppState::STOPWATCH, true },
  { "Rhythm Tap",         AppState::RHYTHM_TAP, true },
  { "Fastest Finger",     AppState::FASTEST_FINGER, true },
  { "Perfect Timing",     AppState::PERFECT_TIMING, true },
  { "Avoid the Red",      AppState::AVOID_RED, true },
  { "Falling Catch",      AppState::FALLING_CATCH, true },
  { "Quick Match",        AppState::QUICK_MATCH, true },
  { "Color Reaction",     AppState::COLOR_REACTION, true },
  { "One-Second Challenge", AppState::ONE_SECOND, true },

  // ---- SPORTS (20-39) ----
  { "Ring Toss",          S, false },
  { "Bowling",            S, false },
  { "Golf",               S, false },
  { "Mini Golf",          S, false },
  { "Basketball",         S, false },
  { "Soccer Penalty",     S, false },
  { "Baseball",           S, false },
  { "Darts",              S, false },
  { "Archery",            S, false },
  { "Fishing",            S, false },
  { "Drag Racing",        S, false },
  { "Mini Racing",        S, false },
  { "Motorcycle Racing",  S, false },
  { "Skiing",             S, false },
  { "Skateboard",         S, false },
  { "Horse Racing",       S, false },
  { "Penalty Shootout",   S, false },
  { "Free Throw",         S, false },
  { "Fishing Frenzy",     S, false },
  { "Darts Challenge",    S, false },

  // ---- ACTION (40-59) ----
  { "Breakout",         AppState::BREAKOUT, true  },
  { "Space Invaders",   AppState::SPACE_INVADERS, true },
  { "Parachute",        S, false },
  { "Asteroids",        S, false },
  { "Meteor Shower",    S, false },
  { "Missile Command",  S, false },
  { "Laser Defender",   S, false },
  { "Galaga",           S, false },
  { "Cannon Defense",   S, false },
  { "Tank Battle",      S, false },
  { "Pirate Battle",    S, false },
  { "Zombie Survival",  S, false },
  { "Dragon Slayer",    S, false },
  { "Samurai Duel",     S, false },
  { "Boxing",           S, false },
  { "Ninja",            S, false },
  { "Vampire Survival", S, false },
  { "Bullet Hell",      S, false },
  { "Dodge",            S, false },
  { "Robot Arena",      S, false },

  // ---- PUZZLE (60-79) ----
  { "Tetris",           S, false },
  { "2048",             S, false },
  { "Lights Out",       S, false },
  { "Minesweeper",      S, false },
  { "Maze",             S, false },
  { "Memory Match",     S, false },
  { "Simon Says",       S, false },
  { "Mastermind",       S, false },
  { "Tic-Tac-Toe",      S, false },
  { "Connect Four",     S, false },
  { "Sliding Puzzle",   S, false },
  { "Block Puzzle",     S, false },
  { "Hangman",          S, false },
  { "Mini Wordle",      S, false },
  { "Number Guess",     S, false },
  { "Higher or Lower",  S, false },
  { "Pattern Match",    S, false },
  { "Escape Room",      S, false },
  { "Treasure Hunt",    S, false },
  { "Bomb Defusal",     S, false },

  // ---- ADVENTURE (80-99) ----
  { "Flappy Bird",     S, false },
  { "Snake",           AppState::SNAKE, true },
  { "Helicopter",      S, false },
  { "Endless Runner",  S, false },
  { "Doodle Jump",     S, false },
  { "Jetpack",         S, false },
  { "Lunar Lander",    S, false },
  { "Submarine",       S, false },
  { "Frogger",         S, false },
  { "Crossy Road",     S, false },
  { "Tower Stack",     S, false },
  { "Tower Climber",   S, false },
  { "Wall Jump",       S, false },
  { "Grappling Hook",  S, false },
  { "Dungeon Crawl",   S, false },
  { "RPG Battle",      S, false },
  { "Dragon Battle",   S, false },
  { "Dungeon Escape",  S, false },
  { "Alien Planet",    S, false },
  { "Mystery Game",    S, false },
};

namespace {
  uint8_t selectedFlatIndex = 0;
}

const GameCatalogEntry& GameCatalog::get(uint8_t flatIndex) {
  if (flatIndex >= TOTAL_GAMES) flatIndex = 0;
  return kCatalog[flatIndex];
}

uint8_t GameCatalog::indexFor(Category cat, uint8_t withinCategory) {
  return (uint8_t)cat * GAMES_PER_CATEGORY + withinCategory;
}

void GameCatalog::setSelected(uint8_t flatIndex) {
  selectedFlatIndex = flatIndex;
}

uint8_t GameCatalog::selected() {
  return selectedFlatIndex;
}
