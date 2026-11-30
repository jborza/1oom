# ECO-01 — Colony governor (and ECO-05)

**Status:** done, including classic UI (checked on screen)
**Decision:** per planet, goal-based: stop waste with ECO, fill factories, then the rest to a chosen goal (ships / tech / defense).

## 1. How it worked before

The original 1oom colony governor was removed in v1.10.0. Players set the five sliders (SHIP, DEF, IND, ECO, TECH) per planet by hand.

## 3. Spec (as built)

- Each planet has a governor setting: off / ships / tech / defense. It's stored in a spare byte of the planet record in the save; old saves load as "off".
- At the end of each turn, and right when a governor is set, governed planets owned by a human player get:
  1. ECO = the percentage needed to clean this turn's waste (the same number the UI shows as CLEAN);
  2. IND = everything else while factories are below pop × factories-per-colonist (overflow goes to the planetary reserve, as in vanilla);
  3. once factories are full, everything else goes to the goal slider.
  Slider locks on governed planets are cleared.
- **ECO-05** (reassign production when a colony completes a goal) is covered by step 3.
- AI planets are never governed, and the AI is unchanged; vanilla saves stay byte-identical.
- **Command-line UI:** `gov [s|t|d|off]` on the selected planet.
- **Classic UI:** starmap, own planet selected: **Alt+G** cycles off → ships → tech → defense. The planet picture shows `GOV S` / `GOV T` / `GOV D`.

## Tests

- `tests/eco01_governor.c`: off does nothing; factories-first split; switch to the goal when factories are full; DEF goal; AI planets untouched.
- A 12-turn human game with `gov t`: ECO stays at CLEAN and IND takes the rest while factories grow.

## 4. Not built yet

- Terraforming and population growth (extra ECO) are not part of the governor's plan.
