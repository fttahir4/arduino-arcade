# Faz n Chips

A single-button, 100-game arcade collection for the Heltec WiFi LoRa 32 V3 /
V4 (ESP32-S3), built around one hard constraint: the only usable input is
the board's PRG button.

## Hardware

- **Board:** Heltec WiFi LoRa 32 V3 or V4 (ESP32-S3) — pinout is identical
  on both, so the same code runs unmodified.
- **Display:** built-in SSD1306 128x64 OLED, driven over I2C via
  [U8g2](https://github.com/olikraus/u8g2), rotated with `U8G2_R1` into a
  64x128 portrait canvas.
- **Input:** the PRG/BOOT button on `GPIO0`, active-low. This is the
  *only* input — RST is wired straight to the chip reset and isn't
  readable in software, so every game has to work with one button.
- **Panel color:** confirmed single-color (one shade of blue, on/off
  pixels only, no RGB LED on board). Games that would normally lean on
  color-coding use a fill-pattern language instead.

Pin definitions live in `Config.h`.

## Controls

One button, four gestures, handled globally in `FazAndChips.ino` so
individual games don't have to reimplement navigation:

| Gesture | Timing | Meaning |
|---|---|---|
| **Tap** | quick press + release | per-screen: next / flap / fire / scroll |
| **Hold (select)** | ~0.6–2.2s, then release | choose / start |
| **Hold (exit)** | ≥ ~2.2s, fires immediately while held | step back one menu level |
| **Triple-tap** | 3 taps within ~0.9s | open the pause menu (during gameplay) or jump back a page (in the game list) |

## Navigation

Three-level hierarchy: `CategoryMenu` (5 genres) → `GameMenu` (20 games
per genre) → `GameConfirm` ("hold to start") → the game itself. Which
specific game is selected lives in a flat 100-entry `GameCatalog` table,
not in `AppState`, so the state machine doesn't need a 100-case switch
anywhere.

## Architecture

- One `.ino` (`setup()` / `loop()`, global state machine) plus one
  `.h`/`.cpp` pair per module — Arduino's IDE auto-includes everything in
  the sketch folder, so no build config is needed beyond opening
  `FazAndChips.ino`.
- Every game implements the same three functions: `init()`,
  `update(ButtonEvent evt, float dt)`, `draw(U8G2 &u8g2)`. `dt` is real
  elapsed seconds, so motion scales correctly even if a frame takes
  longer than expected (see `MAX_DT_SECONDS` in `Config.h`).
- Shared UI helpers (`UiText.h`) center all menu/prompt text and
  word-wrap titles that don't fit on one line, so nothing gets cut off.
- Not-yet-built games fall back to a shared `GameStub` screen ("coming
  soon") so the full 100-entry menu is browsable from day one.

## Pattern language (monochrome color substitute)

Since the panel only has one color, "red vs. green" style color-coding
is replaced with a fill pattern, so two things can still be told apart
at a glance:

- **Solid fill** — the player / the thing you control
- **Outline only** — neutral scenery / inactive objects
- **Dashed outline** — a hazard, or "watch out" cue
- **Stripes** (horizontal / vertical / diagonal) — motion, or a second
  enemy/object type
- **Plaid** (grid or diagonal weave) — a "dimmed" or disabled state
- **Checker (50%) or sparse dots** — background / lowest-priority layer

See `pattern_preview.png` for a rendered reference sheet, and
`PatternTest/PatternTest.ino` (a separate throwaway sketch, not part of
the main build) for the sketch used to verify these render correctly on
real hardware.

## Status

23 of 100 games are built and wired into the live menu: Traffic Light
plus the full 20-game Reflex category, plus Breakout, Space Invaders,
and Snake as early Action/Adventure entries. Everything else shows the
"coming soon" stub screen. See `ROADMAP.md` for the full build order and
per-category progress.

Verified via a native g++ stub harness (no real hardware available
during development) — compiles clean and smoke-tests end to end
(navigate in, reach a game, survive input, exit cleanly). **Not yet
verified on real hardware.**

## Building

Open `FazAndChips.ino` in the Arduino IDE with the ESP32 board package
installed, select your Heltec WiFi LoRa 32 V3/V4 board, install the
`U8g2` library, and flash. If the OLED shows garbage or stays blank,
some Heltec V3 units use an SH1106 controller instead of SSD1306 — swap
the constructor at the top of `FazAndChips.ino` for
`U8G2_SH1106_128X64_NONAME_F_HW_I2C` (same arguments).
