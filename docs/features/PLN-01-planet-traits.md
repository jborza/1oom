# PLN-01 — More planet traits

**Status:** options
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
- [ ] A — New `traits` bitfield on `planet_t` (multiple traits per planet; `special` unchanged; save format change).
- [ ] B — Single new `trait` enum field (at most one trait; save format change).
- [ ] C — No new field; reinterpret existing values only (very limited).

### Which traits? (pick any; edit numbers freely)
Production / economy
- [ ] Volcanic — +25% industry, −10% max pop
- [ ] Heavy gravity — −1 ground combat for non-heavy-G races; +industry? (Ties into race gravity, which 1oom may not model — to check.)
- [ ] Low gravity — +max pop, −industry
- [ ] Mineral veins — factory cost −25%

Research
- [ ] Unusual biosphere — +research on that planet
- [ ] Ancient ruins site — one-time tech on first colonization (overlaps Artifacts and EVT-03)
- [ ] Magnetic anomaly — +research, ships built here get −1 shield? (pick a drawback)

Population / environment
- [ ] Unstable geology — occasional quake event (−pop / −factories)
- [ ] Toxic oceans — terraforming one step less effective
- [ ] Temperate pocket — counts one growth level better until terraformed

Defense
- [ ] Natural fortress — +missile base strength / ground defense
- [ ] Dense rings — enemy ships −1 initiative in orbit (combat change)

Race-flavored
- [ ] Crystalline deposits — bonus industry; double for Silicoids
- [ ] (add your own)

### How many per planet?
- [ ] At most 1
- [ ] Up to 2
- [ ] Up to 2, and some pairs are forbidden (e.g. Volcanic + Low gravity)

### How common?
- [ ] Rare — ~10% of habitable planets
- [ ] Common — ~25%
- [ ] Configurable in Rules screen

### Where do they appear?
- [ ] Tied to type/star color (e.g. Volcanic only on Inferno/Toxic/Barren, around red stars)
- [ ] Anywhere habitable

### When are traits visible?
- [ ] With the rest of the planet data (on exploration)
- [ ] Some traits only after colonization (a surprise; overlaps with GAL-04 anomalies)

### Can traits change during the game?
- [ ] No, fixed at galaxy generation
- [ ] Yes, events can add or remove them (e.g. quake, terraforming removes Toxic oceans)

### How does the AI handle them?
- [ ] AI colony scoring counts trait value (`game_ai_classic.c:1929` area)
- [ ] AI ignores traits at first (simpler; the human gets an edge)

### How are they shown?
- [ ] Text line on planet screens only
- [ ] Text, plus a small icon on the galaxy map
- [ ] New planet art (needs graphics work)

## 3. Spec

_After decisions._

## 4. Open questions

- Does 1oom model race gravity preferences? (MOO1 races have none, but the Heavy gravity trait assumes it.)
- Should traits interact with existing Rich/Poor, e.g. Mineral veins + Ultra Rich stacking?
