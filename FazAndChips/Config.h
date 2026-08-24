#pragma once
// -----------------------------------------------------------------------
// Faz n Chips — shared hardware / timing configuration
// Target: Heltec WiFi LoRa 32 V3 (ESP32-S3). Pinout is identical on the
// WiFi LoRa 32 V4, so this file should not need to change for that board.
// -----------------------------------------------------------------------

// ---- OLED (U8g2, SSD1306 128x64 physical panel, driven in portrait) ----
#define PIN_OLED_SDA 17
#define PIN_OLED_SCL 18
#define PIN_OLED_RST 21
#define PIN_VEXT     36   // external power rail for the OLED; LOW = enabled

// Logical canvas size AFTER U8G2_R1 rotation (physical panel is 128x64).
#define DISPLAY_W 64
#define DISPLAY_H 128

// ---- Input ----
#define PIN_BUTTON 0      // PRG/BOOT button, active LOW, only usable input

// ---- Boot splash ----
#define SPLASH_DURATION_MS 4000

// ---- Frame timing ----
// This is just a floor on the loop period, not the source of truth for
// game speed — the OLED's I2C buffer transfer alone can take longer than
// this, so games that need consistent motion (e.g. Breakout) scale their
// movement by real elapsed time (dt) instead of assuming a fixed rate.
#define FRAME_MS 16
#define MAX_DT_SECONDS 0.05f  // clamp so a slow/hiccupy frame can't make
                              // anything jump far enough to tunnel through
                              // thin objects (paddles, bricks, etc).
