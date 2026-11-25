# ADR-0001 — Rulesets and save compatibility

**Status:** decided (see quick-decisions.md)
**Blocks:** every feature that changes game rules or saved data.

## 1. How it works today

- **Rules are global settings, not stored per game.** Each Rules-screen option is a global `game_num_*` variable (e.g. `game_num_ai_trans_range_fix`, declared in `src/game/game_num.h:8`). It is read from the config file (`src/game/game.c:617`, `rules_ai_transport_range_fix`) and is also patchable via PBX (`src/game/game_nump.c:157`). Loading a save uses whatever rules are currently configured. See `doc/rules.md`.
- **The native save format is versioned.** `src/game/game_save.c:2` says: "If the save format changes, increase GAME_SAVE_VERSION and implement a converter in 1oom_saveconv". The current `GAME_SAVE_VERSION` is `0` (`game_save.c:31`). Planets are encoded field by field (`game_save_encode_planet`, `game_save.c:78`).
- **MOO1.3 save conversion exists** (`src/game/game_save_moo13.c`). Any new field has no place in that format.

## 2. Options

### How are new mechanics switched on?
- [ ] A — One Rules-screen toggle per feature (fits the existing `game_num_*` pattern; many toggles over time).
- [ ] B — A single "Expanded" ruleset switch, plus per-feature toggles inside it.
- [ ] C — Rulesets as presets (Classic / Classic+ / Expanded) that set the per-feature toggles.

### Where do rule settings live?
- [ ] A — Global config as today (simple, but a save played with traits on behaves differently when loaded with traits off).
- [ ] B — Copied into the save at new-game time and restored on load (games keep their rules; requires a save format change).

### Save compatibility
- [ ] A — Bump `GAME_SAVE_VERSION` per change and write a converter each time (the project's documented rule).
- [ ] B — Same, but batch format changes so a version bump covers several features.
- [ ] Old saves must keep loading (pick any)
- [ ] MOO1.3 export may drop new data silently (pick any)
- [ ] MOO1.3 export must refuse games that use new data (pick any)

### Original behavior
- [ ] With all new toggles off, the game must match vanilla 1oom exactly (same seed → same galaxy and same AI moves).

## 3. Spec

_After decisions._

## 4. Open questions

- Does the existing PBX mechanism need to cover new options too?
