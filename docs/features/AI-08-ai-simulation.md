# AI-08 — AI-vs-AI simulation

**Status:** done (branch `feature/ai-08-ai-sim`)
**Wishlist:** Automated games for testing and balancing.
**Depends on:** —

## 1. How it worked before

- `-new OPT:RACES:BANNERS:GSEED:0` (no human player) crashed on the first turn: the end-of-game check treated "no human alive" as the human losing, then built a news item for a non-existent player (`game_turn_check_end`).
- With that bypassed, AI empires never expanded: fleets and transports only move inside the per-human map animation loop (`game_turn_move_ships`), so with no human nothing moved.
- Galactic Council elections read an uninitialized "first human" voter (`game_election.c`).

## 2. Options

No questions asked; minimal headless runner (default ⚑).

## 3. Spec (as built)

- **`-simturns N`** (all UIs; meant for `1oom_cmdline`): after N processed turns, logs one line per empire and saves to the continue slot, then quits. If the game ends earlier (conquest, council), it logs the same lines at the end.
  ```
  Sim: year 2400
  Sim: player 0 Psilon planets 18 pop 837 prod 2412 tech 94 ships 20
  ```
  `prod` is total production in BC, `tech` the sum of the six field levels, `ships` the total ship count.
- **All-AI games:** no human-loss ending; movement runs one pass when no human exists; elections skip the human voter. Human games take exactly the same code paths as before.
- **Example:**
  ```
  1oom_cmdline -new 632:0:0:0x1234:0 -simturns 100 </dev/null
  grep Sim: 1oom_log.txt
  ```
  Same seed → same result (checked twice).

## Tests

- 22 human-game saves (4 sizes × 3 seeds, galaxy + 20 turns) byte-identical to vanilla.
- 8 all-AI runs × 300 turns under AddressSanitizer (sizes medium/huge, 2 seeds, planet traits on/off): no memory errors; several ended early through council elections.

## 4. Open questions

- A balance script that runs many seeds and aggregates `Sim:` lines can come when a feature needs it.
