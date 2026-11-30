# SHP-02 — Ship retrofitting

**Status:** done, including classic UI (checked on screen with tests/tools/ui_shot.sh)
**Decision:** derive a new design; old-design ships at a colony convert, paying the cost difference plus a small fee.

## 1. How it worked before

MOO1 designs can't be edited. Obsolete ships are scrapped for 25 % of their cost (`game_design_scrap`), and MOO1 has no shipyards: any owned colony can build ships.

## 3. Spec (as built)

- **Rule:** Rules → Planetary Development → "Ship Retrofit (new games)" (`rules_retrofit`). Stored in the save (game rules byte, bit 1).
- **Refit:** ships of design A orbiting one of your colonies become design B of the **same hull**. They're available immediately.
- **Cost per ship:** max(0, cost B − cost A) + 10 % of cost B, paid from the empire reserve. Only as many ships as the reserve covers are refitted. Downgrades pay just the fee.
- **Command-line UI:** `refit FROM TO [NUM]` at the selected planet (design numbers as in `des`).
- **AI:** before scrapping an old design, the AI refits its ships at its own colonies into the newest same-hull warship design (never the colony ship). In 250-turn all-AI tests that meant 7–33 refits per game (up to 261 ships).
- **Rule off:** no refits; AI behavior is unchanged (vanilla saves stay byte-identical).

## Tests

- `tests/shp02_refit.c`: cost formula, hull and ownership checks, reserve limit, rule off.
- All-AI runs with the rule on, 3 seeds × 250 turns: no crashes.

- **Classic UI:** on the starmap with one of your colonies selected, **Alt+U** refits every ship orbiting it into the newest design of the same hull (never into a colony ship design), after a yes/no dialog showing the total cost and the reserve. If the reserve can't pay for all of them, the dialog says so and only what it covers is refitted.
