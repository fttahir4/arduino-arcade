# Faz n Chips — Build Roadmap

This is a **planning document only** — Arduino ignores `.md` files, so it's
safe to keep in the sketch folder.

The category order below now matches the in-app menu (Reflex, Sports,
Action, Puzzle, Adventure — easiest full category to finish first). The
numbered order *within* each category is a build-order guide, not the
in-app list order — the game list inside each category still shows games
in the original thematic order from the 100-game list; only which
*category* comes first changed.

Each category is ordered easiest/quickest → hardest to implement, based on
how much genuinely new engine code each one needs versus how much it can
reuse from something already built. Where several games share a "shape"
(same core loop, different skin), the first one in that group is the one
that pays the design cost — the rest are comparatively quick.

Legend: ✅ built · ⏳ up next · nothing = not started

---

## 🟢 Reflex — COMPLETE (20/20)

1. ✅ Traffic Light — tap on green
2. ✅ Reaction Timer — tap on cue, measure ms
3. ✅ Quick Draw — tap on "FIRE!", measure ms
4. ✅ One-Second Challenge — tap as close to 1.0s as possible
5. ✅ Countdown — tap as close to zero as possible
6. ✅ Stopwatch Challenge — start/stop accuracy
7. ✅ Fastest Finger — raw tap-speed counter
8. ✅ Don't Tap — only tap on the correct cue (solid fill = go, per
   pattern language; stripes = decoy, don't tap)
9. ✅ Color Reaction — only tap on the target pattern (reworked from
   "color" per the pattern language — solid/outline/stripes/checker)
10. ✅ Quick Match — tap when the candidate swatch matches the reference
11. ✅ Perfect Timing — tap inside a tiny moving window
12. ✅ Stop the Bar — oscillating bar, tap to stop it in a shrinking zone
13. ✅ Target Shooter — tap when a moving target aligns with the reticle
14. ✅ Avoid the Red — switch lanes to dodge a hazard (dashed-outline
    pattern = the "red" of the original pitch)
15. ✅ Catch! — cycle a 3-lane catcher to intercept falling objects
16. ✅ Falling Catch — single-lane vertical timing catch, no lane-switching
17. ✅ Whack-a-Mole — tap the instant a mole is up, 15s score attack
18. ✅ Balance — tap to correct a randomly drifting needle
19. ✅ Perfect Landing — tap-to-thrust descent, land softly
20. ✅ Rhythm Tap — 8-beat metronome timing test, category finale

All 20 wired into the live menu and catalog, compiled clean via the
g++ stub harness, and smoke-tested end to end (navigate in, reach the
right game, survive some input, exit cleanly) — see "Notes for next
session" below. Not yet verified on real hardware.

## 🔵 Sports

1. Free Throw — single shot-meter timing
2. Darts — single meter throw
3. Basketball — shot meter timing
4. Ring Toss — oscillating aim/power, tap to release
5. Darts Challenge — darts + multiple rounds/targets
6. Bowling — oscillating position + roll + pin knockdown
7. Golf — two-stage meter (angle, then power)
8. Mini Golf — aim + hold/release power + a course
9. Penalty Shootout — direction/power + simple keeper AI
10. Soccer Penalty — same shape as Penalty Shootout
11. Archery — hold=power, release=shoot, wind/target
12. Fishing — two-phase cast + reel minigame
13. Fishing Frenzy — fishing engine, faster-paced
14. Baseball — swing timing against pitch speed/location
15. Skiing — lane-dodge (reuses Action's dodge shape)
16. Horse Racing — rhythmic tapping + stamina management
17. Motorcycle Racing — lane-based racing physics
18. Skateboard — jump + trick detection/scoring
19. Drag Racing — gear/RPM shift-timing simulation
20. Mini Racing — real-time steering, track bounds, lap timing

## 🔴 Action — in progress

1. ✅ Breakout
2. ✅ Space Invaders — auto-shooter reference engine
3. Dodge — simplest new mechanic, just switch position to avoid a hazard
4. Tank Battle — auto-shooter reskin
5. Pirate Battle — auto-shooter reskin
6. Cannon Defense — auto-shooter reskin
7. Missile Command — auto-shooter + target tracking
8. Laser Defender — auto-shooter + continuous beam
9. Parachute — new but well-scoped (rotating cannon, falling enemies)
10. Meteor Shower — dodge + reactive direction changes
11. Zombie Survival — survival waves, tap-to-attack-on-cue
12. Dragon Slayer — same tap-to-attack-on-cue shape
13. Boxing — punch/charge + needs an opponent AI
14. Ninja — jump/attack platforming
15. Robot Arena — combined attack/dodge + opponent AI
16. Galaga — auto-shooter + dive-attack enemy patterns
17. Samurai Duel — tight counter-timing windows, needs real tuning
18. Vampire Survival — wave spawning + dash, more moving parts
19. Asteroids — free-angle rotation + screen wrap, genuinely different physics
20. Bullet Hell — lots of simultaneous projectiles, careful collision/perf tuning

## 🟡 Puzzle

1. Higher or Lower — compare two numbers
2. Number Guess — binary-search-style guess
3. Pattern Match — pick the matching answer
4. Memory Match — reveal/match tile pairs
5. Lights Out — small grid, toggle neighbors
6. Simon Says — sequence playback + reproduce
7. Hangman — cycle letters, guess word
8. Mini Wordle — cycle letters + Wordle-style feedback per letter
9. Mastermind — color-code guess + correctness feedback
10. Tic-Tac-Toe — cursor + place + simple AI opponent
11. Treasure Hunt — move + simple objective/navigation
12. Maze — turn + auto-walk, fixed layout
13. Sliding Puzzle — classic tile-slide logic
14. Block Puzzle — lightweight Tetris-adjacent piece placement
15. Escape Room — small interact/investigate puzzle chain
16. Connect Four — column drop + win detection + AI
17. Bomb Defusal — pattern/sequence memorization under a timer
18. Minesweeper — flood-fill reveal, mine counting
19. 2048 — grid merge logic (fiddly to get exactly right)
20. Tetris — full rotation system + line clears, the most complex here

## 🟣 Adventure

1. ✅ Snake
2. Flappy Bird — simplest of all: gravity + flap + gaps
3. Helicopter — hold=rise/release=fall, cave obstacles
4. Jetpack — same shape as Helicopter
5. Doodle Jump — auto-bounce + change direction + platforms
6. Frogger — grid-based discrete lane crossing
7. Crossy Road — same shape as Frogger, procedural lanes
8. Endless Runner — timing-based jump over obstacles
9. Tower Stack — block alignment/overhang accuracy
10. Submarine — hold=dive/release=surface + obstacles
11. Wall Jump — timing-based vertical platforming
12. Tower Climber — vertical platforming, same shape as Wall Jump
13. Lunar Lander — real physics sim: thrust, gravity, fuel, landing accuracy
14. Grappling Hook — swing physics, fiddly to make feel good
15. Dungeon Crawl — room/encounter exploration system
16. Dungeon Escape — sequential trap puzzles, level-design heavy
17. Alien Planet — exploration/interaction, open-ended scope
18. RPG Battle — turn-based combat system (HP, attacks, enemy AI)
19. Dragon Battle — boss fight with phases + charge mechanic
20. Mystery Game — save for last on purpose — the victory-lap bonus 👀

---

## 🎨 Pattern language (monochrome color substitute)

The OLED is confirmed single-color (one shade of blue, on/off pixels
only — see `PatternTest/PatternTest.ino`, a separate throwaway sketch
folder next to this one, not part of the build). That means no game
idea needs to be cut for "requiring color" — a fill pattern stands in
for a color the same way it would tell two things apart at a glance.
Reference sheet: `pattern_preview.png` in this same folder.

Standing convention, so every game reads consistently instead of each
one inventing its own meaning:

- **Solid fill** — the player / the thing you control
- **Outline only** — neutral scenery / inactive objects
- **Dashed outline** (black-on-blue or blue-on-black) — a hazard, or
  "watch out" cue
- **Stripes** (horizontal / vertical / either diagonal) — motion, or a
  second enemy/object type distinct from the player
- **Plaid** (grid or diagonal weave) — a "dimmed" or disabled state
- **Checker (50%) or sparse dots** — background / lowest-priority layer

Reach for this whenever a game's original pitch leaned on "red vs.
green" or "team A vs. team B" style color-coding — swap the color pair
for a fill-pattern pair from this list instead of reworking the game's
mechanic.

### Notes for next session
- Category order (Reflex → Sports → Action → Puzzle → Adventure) is now
  live in the actual menu, matching this roadmap.
- Action is paused partway through (Breakout + Space Invaders done, Dodge
  was up next) — coming back to it after Reflex.
- **Reflex is fully done — all 20/20 games built, wired, and smoke-tested.**
  Up next per this roadmap: Sports (20 games), starting with Free Throw.
