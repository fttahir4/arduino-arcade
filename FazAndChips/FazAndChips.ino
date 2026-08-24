// -----------------------------------------------------------------------
// Faz n Chips — single-button arcade collection
// Board: Heltec WiFi LoRa 32 V3 / V4 (ESP32-S3, identical pinout)
// Display: SSD1306 128x64 OLED via U8g2, rotated to a 64x128 portrait
//          canvas (U8G2_R1).
// Input:   PRG button on GPIO0 only (active low). RST is hardwired to
//          the chip reset and is NOT readable as a software input, so
//          every game in this project must work with this single button.
//
// Navigation is a 3-level hierarchy: CategoryMenu (5 genres) ->
// GameMenu (20 games in that genre) -> GameConfirm ("press hold to
// start") -> the actual game. Which specific game is "selected" lives in
// GameCatalog (a flat 100-entry table), not in AppState — AppState only
// has one value per screen *type*, not one per game, so this scales to
// 100 catalog entries without a 100-case switch statement anywhere.
//
// Button language (see ButtonInput.h for exact thresholds):
//   TAP         - short press+release      -> per-screen "next / flap / fire"
//   HOLD_SELECT - press ~0.6-2.2s, release -> per-screen "choose / start"
//   HOLD_EXIT   - press >= ~2.2s            -> steps back ONE level
//                 (game/confirm -> that category's game list -> the
//                 category list), handled globally below so no game has
//                 to implement it itself.
//   TRIPLE-TAP  - three taps within ~0.9s   -> opens the pause menu from
//                 any gameplay state (see TripleTap.h). Tracked outside
//                 ButtonInput's own events so it doesn't add latency to
//                 every ordinary tap elsewhere.
//
// A few games (Breakout's paddle) also read button.isPressed() directly
// for continuous "hold to move" control instead of the discrete events
// above. Because HOLD_EXIT fires at ~2.2s regardless of what a game is
// doing with the hold, those games are tuned to need well under a second
// of continuous hold for normal play, so a deliberate 2+ second hold is
// unambiguously "I want to leave," never an accidental side effect of
// steering.
// -----------------------------------------------------------------------

#include <U8g2lib.h>
#include <Wire.h>

#include "Config.h"
#include "AppState.h"
#include "Category.h"
#include "ButtonInput.h"
#include "GameCatalog.h"
#include "CategoryMenu.h"
#include "GameMenu.h"
#include "GameConfirm.h"
#include "GameStub.h"
#include "GameBreakout.h"
#include "GameSnake.h"
#include "GameInvaders.h"
#include "GameTrafficLight.h"
#include "GameReactionTimer.h"
#include "GameQuickDraw.h"
#include "GameOneSecond.h"
#include "GameCountdown.h"
#include "GameStopwatch.h"
#include "GameFastestFinger.h"
#include "GameDontTap.h"
#include "GameColorReaction.h"
#include "GameQuickMatch.h"
#include "GamePerfectTiming.h"
#include "GameStopBar.h"
#include "GameTargetShooter.h"
#include "GameAvoidRed.h"
#include "GameCatch.h"
#include "GameFallingCatch.h"
#include "GameWhackAMole.h"
#include "GameBalance.h"
#include "GamePerfectLanding.h"
#include "GameRhythmTap.h"
#include "BootSplash.h"
#include "TripleTap.h"
#include "PauseMenu.h"
#include "PauseConfirmQuit.h"

// NOTE: If the OLED shows garbage/blank on your board, some Heltec V3
// units use an SH1106 controller instead of SSD1306 — swap the
// constructor below for U8G2_SH1106_128X64_NONAME_F_HW_I2C (same args).
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(
  U8G2_R1,
  /* reset=*/ PIN_OLED_RST,
  /* clock=*/ PIN_OLED_SCL,
  /* data=*/  PIN_OLED_SDA);

ButtonInput button(PIN_BUTTON);

AppState currentState = AppState::CATEGORY_MENU;
AppState pausedFromState = AppState::CATEGORY_MENU; // which game to resume into
unsigned long lastFrameMillis = 0;

bool isGameplayState(AppState s) {
  return s == AppState::BREAKOUT || s == AppState::SNAKE ||
         s == AppState::SPACE_INVADERS || s == AppState::TRAFFIC_LIGHT ||
         s == AppState::REACTION_TIMER || s == AppState::QUICK_DRAW ||
         s == AppState::ONE_SECOND || s == AppState::COUNTDOWN ||
         s == AppState::STOPWATCH || s == AppState::FASTEST_FINGER ||
         s == AppState::DONT_TAP || s == AppState::COLOR_REACTION ||
         s == AppState::QUICK_MATCH || s == AppState::PERFECT_TIMING ||
         s == AppState::STOP_BAR || s == AppState::TARGET_SHOOTER ||
         s == AppState::AVOID_RED || s == AppState::CATCH_GAME ||
         s == AppState::FALLING_CATCH || s == AppState::WHACK_A_MOLE ||
         s == AppState::BALANCE_GAME || s == AppState::PERFECT_LANDING ||
         s == AppState::RHYTHM_TAP ||
         s == AppState::GAME_STUB;
}

// Resume a paused game WITHOUT calling its init() — that would reset
// score/position/everything. Just point the state machine back at it and
// let its update()/draw() pick up exactly where they left off.
void resumeGame() {
  currentState = pausedFromState;
  TripleTap::reset();
}

void enterState(AppState next) {
  currentState = next;
  switch (next) {
    case AppState::CATEGORY_MENU:
      CategoryMenu::init();
      break;
    case AppState::GAME_MENU:
      GameMenu::init(CategoryMenu::selected());
      break;
    case AppState::GAME_CONFIRM:
      GameConfirm::init();
      break;
    case AppState::BREAKOUT:
      GameBreakout::init();
      TripleTap::reset();
      break;
    case AppState::SNAKE:
      GameSnake::init();
      TripleTap::reset();
      break;
    case AppState::SPACE_INVADERS:
      GameInvaders::init();
      TripleTap::reset();
      break;
    case AppState::TRAFFIC_LIGHT:
      GameTrafficLight::init();
      TripleTap::reset();
      break;
    case AppState::REACTION_TIMER:
      GameReactionTimer::init();
      TripleTap::reset();
      break;
    case AppState::QUICK_DRAW:
      GameQuickDraw::init();
      TripleTap::reset();
      break;
    case AppState::ONE_SECOND:
      GameOneSecond::init();
      TripleTap::reset();
      break;
    case AppState::COUNTDOWN:
      GameCountdown::init();
      TripleTap::reset();
      break;
    case AppState::STOPWATCH:
      GameStopwatch::init();
      TripleTap::reset();
      break;
    case AppState::FASTEST_FINGER:
      GameFastestFinger::init();
      TripleTap::reset();
      break;
    case AppState::DONT_TAP:
      GameDontTap::init();
      TripleTap::reset();
      break;
    case AppState::COLOR_REACTION:
      GameColorReaction::init();
      TripleTap::reset();
      break;
    case AppState::QUICK_MATCH:
      GameQuickMatch::init();
      TripleTap::reset();
      break;
    case AppState::PERFECT_TIMING:
      GamePerfectTiming::init();
      TripleTap::reset();
      break;
    case AppState::STOP_BAR:
      GameStopBar::init();
      TripleTap::reset();
      break;
    case AppState::TARGET_SHOOTER:
      GameTargetShooter::init();
      TripleTap::reset();
      break;
    case AppState::AVOID_RED:
      GameAvoidRed::init();
      TripleTap::reset();
      break;
    case AppState::CATCH_GAME:
      GameCatch::init();
      TripleTap::reset();
      break;
    case AppState::FALLING_CATCH:
      GameFallingCatch::init();
      TripleTap::reset();
      break;
    case AppState::WHACK_A_MOLE:
      GameWhackAMole::init();
      TripleTap::reset();
      break;
    case AppState::BALANCE_GAME:
      GameBalance::init();
      TripleTap::reset();
      break;
    case AppState::PERFECT_LANDING:
      GamePerfectLanding::init();
      TripleTap::reset();
      break;
    case AppState::RHYTHM_TAP:
      GameRhythmTap::init();
      TripleTap::reset();
      break;
    case AppState::GAME_STUB:
      GameStub::init();
      TripleTap::reset();
      break;
    case AppState::PAUSE_MENU:
      PauseMenu::init();
      break;
    case AppState::PAUSE_CONFIRM_QUIT:
      PauseConfirmQuit::init();
      break;
  }
}

void setup() {
  // Heltec boards gate the OLED (and other peripherals) behind Vext.
  // Pull it LOW to power the display before talking to it over I2C.
  pinMode(PIN_VEXT, OUTPUT);
  digitalWrite(PIN_VEXT, LOW);
  delay(50);

  u8g2.begin();
  u8g2.setBusClock(400000);
  button.begin();

  u8g2.clearBuffer();
  BootSplash::draw(u8g2);
  u8g2.sendBuffer();
  delay(SPLASH_DURATION_MS);

  enterState(AppState::CATEGORY_MENU);
  lastFrameMillis = millis(); // reset the clock after the blocking splash delay
}

void loop() {
  unsigned long now = millis();
  float dt = (now - lastFrameMillis) / 1000.0f;
  lastFrameMillis = now;
  if (dt > MAX_DT_SECONDS) dt = MAX_DT_SECONDS; // guard against hiccups/tunneling
  if (dt < 0) dt = 0;                            // guard against millis() wrap

  ButtonEvent evt = button.update();

  // Triple-tap -> open the pause menu. Only the 3rd tap gets intercepted
  // here (taps 1 and 2 already reached the game normally on their own
  // frames, as ordinary gameplay taps) — see TripleTap.h for why that's
  // the deliberate tradeoff. Clearing evt after stops PauseMenu from
  // immediately reacting to this same tap the instant it opens.
  if (isGameplayState(currentState) && evt == ButtonEvent::TAP) {
    if (TripleTap::feed(now)) {
      pausedFromState = currentState;
      enterState(AppState::PAUSE_MENU);
      evt = ButtonEvent::NONE;
    }
  }

  // Global "hold to exit" — steps back exactly one level in the
  // hierarchy, from wherever you are.
  if (evt == ButtonEvent::HOLD_EXIT) {
    if (currentState == AppState::GAME_MENU) {
      enterState(AppState::CATEGORY_MENU);
      evt = ButtonEvent::NONE;
    } else if (currentState == AppState::PAUSE_CONFIRM_QUIT) {
      enterState(AppState::PAUSE_MENU);
      evt = ButtonEvent::NONE;
    } else if (currentState == AppState::PAUSE_MENU) {
      // "Back" from the pause menu = resume the game you paused.
      resumeGame();
      evt = ButtonEvent::NONE;
    } else if (currentState != AppState::CATEGORY_MENU) {
      // Confirm screen or any actual game -> back to that category's list.
      enterState(AppState::GAME_MENU);
      evt = ButtonEvent::NONE;
    }
  }

  switch (currentState) {
    case AppState::CATEGORY_MENU: {
      bool chosen = CategoryMenu::update(evt);
      if (chosen) enterState(AppState::GAME_MENU);
      break;
    }
    case AppState::GAME_MENU: {
      bool chosen = GameMenu::update(evt);
      if (chosen) enterState(AppState::GAME_CONFIRM);
      break;
    }
    case AppState::GAME_CONFIRM: {
      AppState next = GameConfirm::update(evt);
      if (next != AppState::GAME_CONFIRM) enterState(next);
      break;
    }
    case AppState::BREAKOUT:
      GameBreakout::update(evt, button.isPressed(), dt);
      break;
    case AppState::SNAKE:
      GameSnake::update(evt, dt);
      break;
    case AppState::SPACE_INVADERS:
      GameInvaders::update(evt, button.isPressed(), dt);
      break;
    case AppState::TRAFFIC_LIGHT:
      GameTrafficLight::update(evt, dt);
      break;
    case AppState::REACTION_TIMER:
      GameReactionTimer::update(evt, dt);
      break;
    case AppState::QUICK_DRAW:
      GameQuickDraw::update(evt, dt);
      break;
    case AppState::ONE_SECOND:
      GameOneSecond::update(evt, dt);
      break;
    case AppState::COUNTDOWN:
      GameCountdown::update(evt, dt);
      break;
    case AppState::STOPWATCH:
      GameStopwatch::update(evt, dt);
      break;
    case AppState::FASTEST_FINGER:
      GameFastestFinger::update(evt, dt);
      break;
    case AppState::DONT_TAP:
      GameDontTap::update(evt, dt);
      break;
    case AppState::COLOR_REACTION:
      GameColorReaction::update(evt, dt);
      break;
    case AppState::QUICK_MATCH:
      GameQuickMatch::update(evt, dt);
      break;
    case AppState::PERFECT_TIMING:
      GamePerfectTiming::update(evt, dt);
      break;
    case AppState::STOP_BAR:
      GameStopBar::update(evt, dt);
      break;
    case AppState::TARGET_SHOOTER:
      GameTargetShooter::update(evt, dt);
      break;
    case AppState::AVOID_RED:
      GameAvoidRed::update(evt, dt);
      break;
    case AppState::CATCH_GAME:
      GameCatch::update(evt, dt);
      break;
    case AppState::FALLING_CATCH:
      GameFallingCatch::update(evt, dt);
      break;
    case AppState::WHACK_A_MOLE:
      GameWhackAMole::update(evt, dt);
      break;
    case AppState::BALANCE_GAME:
      GameBalance::update(evt, dt);
      break;
    case AppState::PERFECT_LANDING:
      GamePerfectLanding::update(evt, dt);
      break;
    case AppState::RHYTHM_TAP:
      GameRhythmTap::update(evt, dt);
      break;
    case AppState::GAME_STUB:
      GameStub::update(evt);
      break;
    case AppState::PAUSE_MENU: {
      PauseMenuResult result = PauseMenu::update(evt);
      if (result == PauseMenuResult::RESUME) {
        resumeGame();
      } else if (result == PauseMenuResult::ASK_QUIT) {
        enterState(AppState::PAUSE_CONFIRM_QUIT);
      }
      break;
    }
    case AppState::PAUSE_CONFIRM_QUIT: {
      ConfirmQuitResult result = PauseConfirmQuit::update(evt);
      if (result == ConfirmQuitResult::QUIT) {
        enterState(AppState::GAME_MENU); // back to that category's list
      } else if (result == ConfirmQuitResult::CANCEL) {
        resumeGame();
      }
      break;
    }
  }

  u8g2.clearBuffer();
  switch (currentState) {
    case AppState::CATEGORY_MENU:
      CategoryMenu::draw(u8g2);
      break;
    case AppState::GAME_MENU:
      GameMenu::draw(u8g2);
      break;
    case AppState::GAME_CONFIRM:
      GameConfirm::draw(u8g2);
      break;
    case AppState::BREAKOUT:
      GameBreakout::draw(u8g2);
      break;
    case AppState::SNAKE:
      GameSnake::draw(u8g2);
      break;
    case AppState::SPACE_INVADERS:
      GameInvaders::draw(u8g2);
      break;
    case AppState::TRAFFIC_LIGHT:
      GameTrafficLight::draw(u8g2);
      break;
    case AppState::REACTION_TIMER:
      GameReactionTimer::draw(u8g2);
      break;
    case AppState::QUICK_DRAW:
      GameQuickDraw::draw(u8g2);
      break;
    case AppState::ONE_SECOND:
      GameOneSecond::draw(u8g2);
      break;
    case AppState::COUNTDOWN:
      GameCountdown::draw(u8g2);
      break;
    case AppState::STOPWATCH:
      GameStopwatch::draw(u8g2);
      break;
    case AppState::FASTEST_FINGER:
      GameFastestFinger::draw(u8g2);
      break;
    case AppState::DONT_TAP:
      GameDontTap::draw(u8g2);
      break;
    case AppState::COLOR_REACTION:
      GameColorReaction::draw(u8g2);
      break;
    case AppState::QUICK_MATCH:
      GameQuickMatch::draw(u8g2);
      break;
    case AppState::PERFECT_TIMING:
      GamePerfectTiming::draw(u8g2);
      break;
    case AppState::STOP_BAR:
      GameStopBar::draw(u8g2);
      break;
    case AppState::TARGET_SHOOTER:
      GameTargetShooter::draw(u8g2);
      break;
    case AppState::AVOID_RED:
      GameAvoidRed::draw(u8g2);
      break;
    case AppState::CATCH_GAME:
      GameCatch::draw(u8g2);
      break;
    case AppState::FALLING_CATCH:
      GameFallingCatch::draw(u8g2);
      break;
    case AppState::WHACK_A_MOLE:
      GameWhackAMole::draw(u8g2);
      break;
    case AppState::BALANCE_GAME:
      GameBalance::draw(u8g2);
      break;
    case AppState::PERFECT_LANDING:
      GamePerfectLanding::draw(u8g2);
      break;
    case AppState::RHYTHM_TAP:
      GameRhythmTap::draw(u8g2);
      break;
    case AppState::GAME_STUB:
      GameStub::draw(u8g2);
      break;
    case AppState::PAUSE_MENU:
      PauseMenu::draw(u8g2);
      break;
    case AppState::PAUSE_CONFIRM_QUIT:
      PauseConfirmQuit::draw(u8g2);
      break;
  }
  u8g2.sendBuffer();

  delay(FRAME_MS);
}
