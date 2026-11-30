# AI-07 — Difficulty without bonuses ("Fair AI")

**Status:** done, partially. AI production, research and missile-base bonuses are removed; the AI's free colony ships remain (see findings).
**Decision:** a new "Fair" option: AIs get no production/research bonus but play their best; vanilla levels unchanged.

## 1. AI advantages in vanilla

| Advantage | Where | By difficulty |
|---|---|---|
| Planet production | `game_misc.c` (production update) | Easy ×0.8, Average +25 %, Hard +50 %, Impossible +100 % |
| Missile base cost | `game_tech.c` | −10 % … −50 % |
| Research cost | `game_tech_get_next_rp` | humans pay ×1.25 … ×2 of the AI rate |
| Free colony ships | `game_ai_classic_turn_p1_have_colony_ship` | chance per turn grows with total production |

## 3. Spec (as built)

- **Rule:** Rules → AI → "Fair AI, no bonuses (new games)" (`rules_fair_ai`, game rules byte bit 5). It is orthogonal to the difficulty level: the difficulty still sets AI behavior (aggression, diplomacy), only the bonuses go.
- **Removed:** the production bonus, the missile base discount, and the human research penalty (everyone pays the AI rate).
- **Kept:** free AI colony ships.

## Findings (all-AI, 3 seeds, Average difficulty, 120 turns)

| Variant | Total production | Planets owned |
|---|---|---|
| Vanilla bonuses | 38 353 | 177 |
| All bonuses removed, including free colony ships | 7 298 | 32 |
| … colony ships paid from reserve | 7 323 | 34 |
| … colony ships built at the best planet | 9 108 | 53 |
| **As built: free colony ships kept** | 19 600 | 158 |

The classic AI's expansion depends almost entirely on free colony ships; it rarely builds them. Taking them away collapses the AI, which would make "Fair" an easy mode. Replacing them properly means teaching the AI to budget production for colony ships, which is AI-01 follow-up work.

Combine with "Improved AI" for the strongest fair opponent.

## Tests

- Rule off: 22 vanilla saves byte-identical.
