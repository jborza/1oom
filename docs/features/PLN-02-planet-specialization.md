# PLN-02 — Planet specialization

**Status:** done, including classic UI (checked on screen: Industrial focus raised the factory rate 2.9 → 3.3 per year)
**Decision:** the player sets the focus (Industrial / Research / Military / Growth / Balanced), ~10–15 % bonus; Balanced = vanilla.

## 3. Spec (as built)

- **Rule:** Rules → Planetary Development → "Planet Focus (new games)" (`rules_specialization`, game rules byte bit 3).
- **Focus per planet** (stored in a spare planet byte; old saves load as Balanced):
  - Industrial: +15 % IND spending
  - Military: +15 % SHIP and DEF spending
  - Research: +15 % research
  - Growth: +15 % ECO spending (waste cleanup, terraforming, growth)
  - Balanced: no bonus
- Bonuses stack additively with planet traits (PLN-01) and apply after Rich/Poor and Artifacts, the same way the traits do.
- **AI** (rule on): every turn each AI planet focuses on whatever it spends most on.
- **Command-line UI:** `focus [b|i|m|r|g]`; the planet view shows `… FOCUS`.
- **Classic UI:** starmap, own planet selected: **Alt+P** cycles Balanced → IND → MIL → RES → GRO; the planet picture shows the focus.

## Tests

- `tests/pln01_trait_effects.c`: focus bonuses per slider, stacking with Unusual biosphere.
- All-AI, 4 seeds × 120 turns: total production +8 %, research levels +12.5 % with the rule on.
- Rule off: 22 vanilla saves byte-identical.

## 4. Not built yet

- "Specialization evolution" (bonus growing over time) was among the 40 planet ideas but not picked.
