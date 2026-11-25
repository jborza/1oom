# UI-09 — Custom game presets

**Status:** done (classic menu not yet checked on screen)
**Wishlist:** Reuse new-game configurations.

## 1. How it worked before

Main menu → Game → Custom Game already remembers the last custom game's settings in the config file (`custom_game_*`), but only one set.

## 3. Spec (as built)

- Custom Game page gets **Preset** (1–3), **Save Preset** and **Load Preset**. They save or load all Custom Game settings (galaxy, homeworlds, players, races, AI, seed) to `1oom_presetN.bin` in the user directory.
- Loaded presets are range-checked (players, galaxy size, difficulty, AI); invalid or missing files are ignored with a log warning.
- Shortcut: the file holds the raw settings struct with its size, so presets from a build where that struct changed are rejected rather than converted.

## Tests

- Save → load round trip is identical; a missing preset and a corrupt one (players = 99) are rejected and leave the current settings unchanged.
