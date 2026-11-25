# PLN-01 — More planet traits

**Status:** done (on branch `feature/pln-01-planet-traits`; see 3.10; classic UI not yet checked on screen)
**Wishlist:** Extend existing planet characteristics.
**Depends on:** ADR-0001 (rules switch, save format)

## 1. How it works today

Every planet has four classifying fields (`planet_t`, `src/game/game_planet.h`):

| Field | Values | Effect |
|---|---|---|
| `type` | 14 environments: Not habitable, Radiated, Toxic, Inferno, Dead, Tundra, Barren, Minimal, Desert, Steppe, Arid, Ocean, Jungle, Terran | Base size, colonization tech needed, picture |
| `growth` | Hostile, Normal, Fertile, Gaia | Max population; terraforming/soil tech moves it up (`game_turn.c:235-264`) |
| `special` | Ultra Poor, Poor, Normal, **Artifacts**, Rich, Ultra Rich, **4×Tech (Orion)** | Production ÷3/÷2/×2/×3 (`game_adjust_prod_by_special`, `game_misc.c:633`); Artifacts/Orion boost research (`game_misc.c:726`) |
| `max_pop1..3` | 10–120 (+ Fertile bonus) | Size |

`rocks` (asteroid count) exists but only affects the battle screen.

Generation is in `game_new.c:250-383`:
- size comes from the type, with a ±20 random swing;
- Poor/Ultra Poor only on Steppe and better, more likely around red/green stars;
- Rich/Ultra Rich favor hostile types, nebulae, blue/neutron stars;
- Artifacts: 1 in 10 on normal Minimal–Ocean planets;
- Fertile: 1 in 12 on types better than Desert.

Constraints that shape any design:
1. **`special` is one value.** A planet cannot be both Rich and have Artifacts. The code also compares it by order (`p->special > PLANET_SPECIAL_NORMAL`, `game_event.c:242-246`), so new values cannot just be appended to that enum.
2. **Vanilla galaxies come from the seed.** Each extra random draw during generation changes every later planet. New traits must be rolled *after* all vanilla draws, or from a separate seed, so maps with traits off stay identical.
3. **Pictures come from the type only** (`infogfx`, `planets.lbx`). New traits would have a text label, but no new art unless we draw it.
4. **Existing readers of `special`:** events (`game_event.c:242`, `947`, `981`), AI colony scoring (`game_ai_classic.c:1929-1932`), and the UI in `uiplanets.c`, `uigmap.c`, `uistarmap_common.c` and cmdline `uiplanet.c`.

## 2. Options

### Data model
- [x] A — New `traits` bitfield on `planet_t` (multiple traits per planet; `special` unchanged; save format change).
- [ ] B — Single new `trait` enum field (at most one trait; save format change).
- [ ] C — No new field; reinterpret existing values only (very limited).

### Which traits? (pick any; edit numbers freely)
Production / economy
- [x] Volcanic — +25% industry, −10% max pop
- [x] Heavy gravity — −1 ground combat for non-heavy-G races; +industry? (Ties into race gravity, which 1oom may not model — to check.)
- [x] Low gravity — +max pop, −industry
- [x] Mineral veins — factory cost −25%

Research
- [x] Unusual biosphere — +research on that planet
- [x] Ancient ruins site — one-time tech on first colonization (overlaps Artifacts and EVT-03)
- [x] Magnetic anomaly — +research, ships built here get −1 shield? (pick a drawback)

Population / environment
- [x] Unstable geology — occasional quake event (−pop / −factories)
- [x] Toxic oceans — terraforming one step less effective
- [x] Temperate pocket — counts one growth level better until terraformed

Defense
- [x] Natural fortress — +missile base strength / ground defense
- [x] Dense rings — enemy ships −1 initiative in orbit (combat change)

Race-flavored
- [x] Crystalline deposits — bonus industry; double for Silicoids
- [ ] (add your own)

### How many per planet?
- [ ] At most 1
- [ ] Up to 2
- [x] Up to 2, and some pairs are forbidden (e.g. Volcanic + Low gravity)

### How common?
- [x] Rare — ~10% of habitable planets
- [ ] Common — ~25%
- [ ] Configurable in Rules screen

### Where do they appear?
- [x] Tied to type/star color (e.g. Volcanic only on Inferno/Toxic/Barren, around red stars)
- [ ] Anywhere habitable

### When are traits visible?
- [ ] With the rest of the planet data (on exploration)
- [x] Some traits only after colonization (a surprise; overlaps with GAL-04 anomalies)

### Can traits change during the game?
- [ ] No, fixed at galaxy generation
- [x] Yes, events can add or remove them (e.g. quake, terraforming removes Toxic oceans)

### How does the AI handle them?
- [x] AI colony scoring counts trait value (`game_ai_classic.c:1929` area)
- [ ] AI ignores traits at first (simpler; the human gets an edge)

### How are they shown?
- [ ] Text line on planet screens only
- [x] Text, plus a small icon on the galaxy map
- [ ] New planet art (needs graphics work)

## 3. Spec

All numbers are **proposed starting values**. Edit them here before approving. Lines marked **⚑** are places where I had to fill a gap in your picks; check those first.

### 3.1 Data

New fields on `planet_t` (`game_planet.h`):

```c
uint16_t traits;          /* bitmask of planet_trait_t */
bool     traits_revealed; /* hidden traits become visible (see 3.4) */
```

`planet_trait_t` (13 values, one bit each): `VOLCANIC, HEAVY_GRAVITY, LOW_GRAVITY, MINERAL_VEINS, UNUSUAL_BIOSPHERE, ANCIENT_RUINS, MAGNETIC_ANOMALY, UNSTABLE_GEOLOGY, TOXIC_OCEANS, TEMPERATE_POCKET, NATURAL_FORTRESS, DENSE_RINGS, CRYSTALLINE`.

`special` (Rich/Poor/Artifacts/Orion) is unchanged, and traits stack with it.

### 3.2 The traits

Columns: effect, where it can appear, hidden until colonized.

| Trait | Effect | Appears on | Hidden |
|---|---|---|---|
| Volcanic | +25% production, −10% max pop | Inferno, Toxic, Barren, Dead | no |
| Heavy gravity ⚑ | +20% production, −20% max pop, invading troops −10 ground force. MOO1 races have no gravity preference, so this applies to everyone. | Any habitable, size ≥ 60 | no |
| Low gravity | +20% max pop, −20% production | Any habitable, size ≤ 50 | no |
| Mineral veins | Factory cost −25% | Barren, Tundra, Dead, Desert | no |
| Unusual biosphere | +50% research | Ocean, Jungle, Terran, Arid | no |
| Ancient ruins | One free tech for the first player to colonize (same reward as Artifacts on first landing, `game_turn.c:943`); the trait is then removed | Minimal … Ocean | **yes** |
| Magnetic anomaly ⚑ | +50% research; planetary shield costs double. A per-ship drawback is impossible because designs are empire-wide. | Any, more often around neutron/blue stars | no |
| Unstable geology | Earthquake event (`GAME_EVENT_QUAKE`) can target this planet even when pop ≥ 50; 3× normal quake weight | Inferno, Volcanic-compatible types | **yes** |
| Toxic oceans | Terraforming adds half the normal max pop (`game_turn.c:278-288`) | Ocean, Toxic | **yes** |
| Temperate pocket | Growth counts one level better (Hostile → Normal) until the planet is terraformed to that level anyway | Hostile types (Radiated … Dead) | no |
| Natural fortress | Defender +10 ground force; missile bases +25% hit points | Any habitable | no |
| Dense rings ⚑ | Enemy ships in combat at this planet −1 initiative. This needs battle-code work (`game_battle.c`), so it could be split out to ship later. | Any, planets with `rocks = MANY` | no |
| Crystalline | +25% production; Silicoids get +50% | Barren, Radiated, Dead | no |

"Production" means the same value that Rich/Poor multiply (`game_adjust_prod_by_special`, `game_misc.c:633`). Trait multipliers apply after the special. "Research" applies in `game_get_tech_prod` (`game_misc.c:719`) after Artifacts/Orion.

### 3.3 Generation

- About 10% of habitable planets get traits. Of those, 1 in 4 gets a second trait.
- **Forbidden pairs:** Volcanic + Low gravity, Heavy gravity + Low gravity, Temperate pocket + Toxic oceans, Unusual biosphere + Toxic oceans.
- Homeworlds and Orion never get traits.
- **Seed safety:** traits are rolled in a separate pass after the whole vanilla galaxy is built, from a seed derived from the galaxy seed. With traits off, galaxies are identical to vanilla.

### 3.4 Visibility

- Non-hidden traits show to any player who has explored the planet, like the rest of its data.
- Hidden traits (Ancient ruins, Unstable geology, Toxic oceans) show only after someone colonizes the planet ⚑. From then on, every player who has explored it sees them. One `traits_revealed` flag; no per-player tracking.
- AI colony scoring only uses traits the AI could see, so it gets no cheating.

### 3.5 Traits changing during the game

- Ancient ruins: removed once looted.
- Toxic oceans: removed when the planet reaches Gaia ⚑.
- Temperate pocket: removed (no longer matters) when terraforming brings growth to Normal or better.
- Earthquake on an Unstable-geology planet: 1 in 4 chance it also adds Volcanic, if that is allowed ⚑.
- Environment event (`GAME_EVENT_ENVIRO`): 1 in 3 chance to add Temperate pocket to a hostile planet ⚑.

### 3.6 AI

The colony score near `game_ai_classic.c:1929` gets a bonus or penalty per visible trait, using the same scale as Rich and Artifacts: Ancient ruins like Artifacts; Volcanic, Crystalline and Mineral veins like half of Rich; Low gravity and Toxic oceans as a small penalty.

### 3.7 UI

- **Planet panel** (`ui/classic/uistarmap_common.c`, `uiplanets.c`, cmdline `uiplanet.c`): one text line listing the traits, e.g. `Volcanic, Mineral veins`.
- **Galaxy map** (`ui/classic/uigmap.c`): a small marker dot next to planets with traits the player can see. This needs one tiny new graphic, or a palette-drawn pixel mark.
- New strings go in `game_str.c` next to `game_str_tbl_sm_pspecial`.

### 3.8 Rules switch and saves

- Enabled by a Rules-screen option (`rules_planet_traits`, default **off**), following ADR-0001. If ADR-0001 says rules are stored per game, the option is fixed when the game is created.
- Save format: `GAME_SAVE_VERSION` 0 → 1, `traits` and `traits_revealed` encoded in `game_save_encode_planet` (`game_save.c:78`), with a `1oom_saveconv` converter (old saves load with no traits).
- MOO1.3 export: traits are dropped (behavior per ADR-0001).

### 3.9 Acceptance tests

1. Traits off: the same seed produces a byte-identical galaxy to vanilla for all four galaxy sizes.
2. Traits on: over 100 generated galaxies, 8–12% of habitable planets have traits; no forbidden pair ever appears; homeworlds and Orion have none.
3. A Volcanic Rich planet produces vanilla Rich production × 1.25.
4. Hidden traits are not shown before colonization, and are shown afterward to every player who explored the planet.
5. Colonizing an Ancient-ruins planet grants one tech and removes the trait.
6. Save/load round trip keeps traits; a version-0 save loads with no traits.
7. AI-vs-AI runs (AI-08) with traits on finish without crashes, and the AI colonizes trait planets at least as often as comparable plain planets.

### 3.10 As built (differences from the spec above)

- **Saves:** no version bump or converter was needed. Traits use per-planet padding bytes and the rule flag uses a game-level padding byte (`game_save.c`). Both were always written as zero, so old saves load as "traits off, no traits".
- **Rules:** Rules screen → Planetary Development → "Planet Traits (new games)" (`rules_planet_traits` in the config). It is copied into the game at creation and saved with it.
- **Magnetic anomaly drawback:** the planet behaves like a nebula: no ship shields in battles there and no planetary shield. This reuses the existing nebula code instead of a new double-cost rule.
- **AI:** vanilla AI does not score colony targets by planet specials, so traits feed its per-planet slider choice instead (research traits → TECH, production traits → IND), next to the Rich/Artifacts rules.
- **Ancient ruins:** the free tech is granted the same way as Artifacts, so, as in vanilla, only human players get it.
- **Dropped:** the Environment-event → Temperate pocket rule, because that event never targets hostile planets.
- **Dense rings:** "initiative" in 1oom is the battle turn-order priority (computer level + maneuver + bonuses, `game_battle_get_priority`). Every ship on the side attacking the planet owner gets −1. There is no effect when nobody owns the planet.
- **Rate:** about 12% of habitable planets over 12 test galaxies (target ~10%). The game's 9-bit random generator needed seed mixing to behave with small seeds.
- **UI:** classic starmap shows `*` after a star name (or alone for unowned stars) when it has visible traits; the star-label toggle has a new "Traits" mode (UI extras); the planet panel shows the first trait when there is no other status line. Command-line UI lists all traits. The planets list screen is unchanged.
- **Tests:** `tests/pln01_trait_effects.c` (effect numbers and Dense-rings turn order). Also checked: 22 vanilla saves (4 sizes × 3 seeds, galaxy + 20 turns) are byte-identical with traits off; trait games run 20 turns; save → load → save keeps traits.

## 4. Open questions

- ⚑ items above: Heavy gravity without race gravity, the Magnetic anomaly drawback, Dense rings combat scope, hidden-trait visibility, and the event add/remove rules.
- Should Dense rings ship in a second step, after the battle-code work?
- ADR-0001 is still undecided; 3.8 assumes a per-feature toggle.
