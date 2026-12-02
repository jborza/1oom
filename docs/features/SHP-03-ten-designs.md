# SHP-03 — Ten active ship designs

**Status:** done (2026-12-02). Checked on screen with tests/tools/ui_shot.sh.

![Fleet screen, designs 7–10](img/SHP-03-fleet-page2.png)

![Build and fleet-deployment panels](img/SHP-03-panels.png)

## Decisions (2026-12-02)

| Question | Answer |
|---|---|
| Save format | **Trailer block.** Designs 1–6 stay in the vanilla layout; 7–10 go in a block after the end mark. |
| Rule | **Per-game Expansion rule** ("Ten Designs"); off = limit 6 and vanilla-identical games. |
| Classic UI | **Two pages.** Screens built for 6 show designs 1–6, and a key or button switches to 7–10. |
| AI | **Ignores the extra slots.** AIs keep at most 6 designs; only humans get 10. |

## Where the 6 lives today

`NUM_SHIPDESIGNS` appears 149 times in 37 files. Every use is one of three kinds, and the work is mostly sorting them:

1. **Array capacity:** `fleet_orbit_t.ships`, `fleet_enroute_t.ships`, `shipresearch_t.design/shipcount/year`, `evn.new_ships`, battle side tables, and UI object tables. These simply grow to 10.
2. **Game limit:** the number of designs an empire may have. The design screen asks you to scrap one when you have 6 (`uigame.c` checks `sd_num == NUM_SHIPDESIGNS`); the AI design and scrap logic does the same.
3. **Vanilla layout:** the save encoder and decoder (14 sites in `game_save.c`), the MOO1.3 import and export, and `saveconv`. These must keep writing exactly 6.

Busiest files: `game_ai_classic.c` (21), `uistarmap_orbit_own.c` (15), `game_save.c` (14), `game_fleet.c` (11), cmdline `uifleet.c` (7), `game_design.c` (7), `game.h` (7).

## Progress

**Steps 1–2 (done):**

- **Capacity and limit:**
  - `NUM_SHIPDESIGNS` is now the array capacity (10), and `NUM_SHIPDESIGNS_VANILLA` (6) is used for the save layout, the MOO1.3 formats and the starting-fleet tables.
  - `game_designs_max()` is the per-player limit: 10 for humans with the rule, 6 otherwise. `game_design_add` and the "slots full" checks of both UIs use it.
  - **Rule:** "Ten Designs" (`rules_ten_designs`, fourth rules byte bit 1) on Expansion page 4.
- **Found while auditing:**
  - **Stargate value:** `BUILDSHIP_STARGATE` was defined as `NUM_SHIPDESIGNS`, and a planet's build choice is saved. In memory it is now 10. The native save and MOO1.3 import/export translate it to and from 6, and a planet building design 7–10 is written as 0 in the vanilla section, with the real value in the trailer.
  - **MOO1.3 macros:** the import and `saveconv` macros sized loops with `TBLLEN()`, so they would have read and written 10 ship counts at MOO1.3 offsets. They now use explicit `_N` variants with 6. MOO1.3 export refuses more than 6 designs.
  - **AI slot loops:** the AI's "design until slots are full" loop and its scrap ordering used the capacity, so the AI would have filled 10 slots. They now use 6.
  - **Latent overflow:** `BOOLVEC_CLEAR(o->visible, NUM_SHIPDESIGNS)` cleared a per-player bitvector. It only worked because both were 6; it now uses `PLAYER_NUM`.
  - **Battles:** stacks 7–10 start at rows 0/7 of the edge column, then of the next column in. Asteroids no longer land on any ship; in vanilla ships never stand where asteroids are placed, so that changes nothing.
- **Save:**
  - **Designs:** the vanilla section already stores a variable number of designs, so designs 7–10 are stored there. An older build refuses such a save rather than losing ships.
  - **Fixed 6-slot tables:** ships in orbit, ships in flight, design years and new-ship counts stay 6 in the vanilla section. Slots 7–10 go in an `SD10` trailer block, written only when an empire has more than 6 designs, together with planets building designs 7–10.
- **Tests:**
  - 22/22 vanilla saves identical.
  - `tests/shp03_save_roundtrip.c` loads a save, adds 4 designs, puts ships in slots 7–10 in orbit (including a planet with ships only in slot 10) and in flight, sets a build choice of design 9, years and new-ship counts, then saves, reloads and compares. The stargate is checked too. It passes, also under ASAN.
  - **ASAN:** a 150-turn `-realbattles` AI game with the rule on ran clean.

**Steps 3–6 (done):**

- **Game logic:** loops over the full capacity were already safe, because empty slots hold zeros.
- **Fixed while checking:** sending ships from orbit passed a fixed type list of 6.
  - **Classic UI:** passed count 6, so designs 7–10 could never leave a star.
  - **Cmdline UI:** passed `NUM_SHIPDESIGNS` with only 6 types filled in, which would have added slots 7–10 to design 1.
  - Both now pass all 10 types; vanilla is unchanged because those slots are empty.
- **Classic screens:** paged with TAB. `ui_data.design_page` is shared, so a page chosen on one screen carries to the next.

  | Screen | How |
  |---|---|
  | Fleets | design columns of the page; the header sort and scrap click areas follow the page. The sort table has entries for designs 7–10. "TAB 7-10" replaces the STATION label. |
  | Ship specs / scrap | rows of the page; number keys 1–6 are page-relative; hint at the bottom right |
  | Build choice (starmap ships panel) | opens on the page of the planet's current choice; S jumps to the new choice's page; hint on the panel's top line |
  | Fleet deployment (own orbit) | pages the list of kinds present; the title becomes "SHIPS 1-6 / 7-10 TAB". The layout checks now compare rows on the page with 6, so they are unchanged for up to 6 kinds. |
  | Enemy orbit, fleet in flight | page the 2-column grid of kinds present |
  | New ships | with more than 6 designs, boxes go to the designs that got ships, in order; more than 6 kinds take a second view |
  | Star view | shows at most 6 kinds (decorative) |

- **Cmdline UI:**
  - Orbit and fleet lines show `max(6, design count)` columns, so vanilla output is unchanged.
  - `fs` accepts 10 ship counts.
  - The design-slot checks use the limit.
- **Verification:**
  - 22/22 vanilla saves identical.
  - `tests/shp03_save_roundtrip.c SAVE OUT` also writes a playable save with 10 designs, ships of designs 7–10 and 9 kinds at home. That save was used for the screenshots and for a 30-turn ASAN game driven by the AI-09 client (fleets with designs 7–10 sent out).
  - **ASAN:** a 150-turn `-realbattles` AI game ran clean.
- **Not exercised:** a tactical battle with more than 6 stacks per side. It needs a human fleet of 7+ kinds meeting an enemy. The new start positions and the asteroid check were reviewed in code, and the asteroid check runs in every battle.
- **Unrelated upstream bug found:** ASAN reports a heap read past a shortcut table in `ui_input_list_dynamic` (`src/ui/cmdline/uiinput.c:241`) when the cmdline main menu reads input after a game ends. It also happens in a fresh game with plain "quit". Not fixed here.

## Plan

### Step 1 — Split capacity from limit

- Raise `NUM_SHIPDESIGNS` to 10 as the array capacity. Add `#define NUM_SHIPDESIGNS_VANILLA 6` for the save layout.
- Add `game_designs_max(g, player)`: 10 for humans with the rule, otherwise 6. It is the limit wherever a design is added or the "slots full" check runs: the design screen, the cmdline `des`, the AI design and scrap path.
- Rule plumbing: `rules4` bit 1, config `rules_ten_designs`, and an item on Expansion page 4.
- Audit all 149 sites and tag each as capacity, limit or layout in a comment where it isn't obvious.
- **Done when:** with the rule off, the build plays exactly as before. Vanilla saves stay 22/22 identical, which also proves the encoder still writes 6.

### Step 2 — Save trailer

- Encoder: the vanilla layout writes slots 0–5 everywhere, as today. A new `SD10` block, written only when some empire has more than 6 designs, holds for slots 6–9:
  - the designs themselves (`shipdesign_t`, using the existing encoder);
  - `shipcount` and `year`;
  - `evn.new_ships`;
  - every planet's orbit counts, stored only for non-zero planet/player pairs;
  - every fleet in flight.
- Decoder: read the block if present; otherwise slots 6–9 stay empty. Old saves load unchanged.
- `shipdesigns_num` is stored as is (up to 10). The vanilla-section validation that rejects counts above 6 moves to the layout constant, so it checks the stored count against the trailer.
- MOO1.3 export (`saveconv`) refuses games with more than 6 designs, like the existing GAL-02 and SHP-01 guards.
- **Test:** a unit test builds a game with 10 designs, ships in orbit and in flight on slots 7–10, saves, loads and compares.

### Step 3 — Game logic

- Loops already bounded by `shipdesigns_num` keep working. Check the fixed-6 ones: fleet send and retreat, refit (SHP-02), pirates and machine losses, commanders, supply, CBT-03 counts, and the AI-09 `state` command.
- **Tactical battles:** `tbl_starty` has 6 start rows on an 8-row field. Stacks 7–10 go in a second column (x = 0 / 9) on rows 3, 4, 2, 5. The `BATTLE_ITEM_MAX` (21) and damage tables grow automatically; check the battle UI's item list for fixed sizes.
- **AI:** always limited to 6 through `game_designs_max`, so its 21 sites only need checking for capacity-vs-limit mix-ups.

### Step 4 — Classic UI paging

Each screen keeps its layout and gets a page switch: a key, plus a small "1–6 / 7–10" button where the art leaves room.

| Screen | File | Notes |
|---|---|---|
| Fleets | `uifleet.c` | one column per design |
| Ship specs / scrap | `uispecs.c` | 6 boxes; also used to pick the design to scrap when slots are full |
| New ships | `uinewships.c` | 3×2 grid |
| Starmap: send ships | `uistarmap_ships.c` | 6 rows |
| Starmap: own and enemy orbit | `uistarmap_orbit_own.c`, `uistarmap_orbit_en.c` | 6 rows with +/- per design |
| Star view | `uistarview.c` | |
| Design slot check | `uigame.c` | uses the limit, not the capacity |
| Production "build" choice | starmap ship button | cycles through all designs already |

Each screen gets a screenshot check with the harness, using a save that has 10 designs (made by the step 2 test or with the cmdline).

### Step 5 — Cmdline UI

- Lists already loop to `shipdesigns_num`; check the fixed arrays in cmdline `uifleet.c` and `uiplanet.c`.
- `des` uses the limit.

### Step 6 — Verification

- 22/22 vanilla identity with the rule off.
- Unit test (step 2).
- **ASAN:** a scripted human game (AI-09 client) that designs 10 ships, builds and moves them, fights with `-realbattles`, saves and reloads.
- **Screenshots:** each paged screen.

## Risks

- **Layout vs capacity:** `game_save.c` is the main trap. One missed site writes 10 slots into the vanilla section and silently breaks old saves. The 22/22 check and the round-trip test catch this.
- **Older builds:** they warn about the extra bytes and drop ships on slots 7–10 if they load such a save. This was accepted with the trailer choice.
- **Size:** the most invasive feature so far, larger than any earlier one. It should land in steps 1–2, then 3, then 4–6, each committed separately.
