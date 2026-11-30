# AI-07 — Difficulty without bonuses ("Fair AI")

**Status:** done. AI production, research and missile-base bonuses and the free colony ships are removed; the AI builds colony ships instead.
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
- **Free colony ships replaced:** the AI builds them (see below).

## Findings (all-AI, 3 seeds, Average difficulty, 120 turns)

| Variant | Total production | Planets owned |
|---|---|---|
| Vanilla bonuses | 38 353 | 177 |
| All bonuses removed, including free colony ships | 7 298 | 32 |
| … colony ships paid from reserve | 7 323 | 34 |
| … colony ships built at the best planet | 9 108 | 53 |
| **As built: free colony ships kept** | 19 600 | 158 |

The classic AI's expansion depends almost entirely on free colony ships; it rarely builds them. Taking them away collapses the AI, which would make "Fair" an easy mode.

### Colony program (follow-up)

`game_ai_fair_colony_program` runs every turn after the AI sets its sliders. While a reachable colonizable star exists (not Orion with its Guardian, not a pirate base) and the empire has fewer than 2 + planets/6 colony ships, its two most productive planets build the colony design with at least 60 % on SHIP (taken from TECH, then IND, then DEF; ECO untouched).

| Fair AI variant | Turns | Production | Planets |
|---|---|---|---|
| free colony ships (previous build) | 120 | 19 600 | 158 |
| 1 shipyard, 40 % SHIP, cap 1 + planets/8 | 120 | 13 797 | 93 |
| **2 shipyards, 60 % SHIP, cap 2 + planets/6** | 120 | 12 971 | 121 |
| free colony ships, 4 seeds | 200 | 73 408 | 337 |
| **as built**, 4 seeds | 200 | 51 964 | 302 |

The fair AI reaches about 90 % of the cheating AI's planets; the production gap is the real cost of the colony ships that used to be free.

**Tried and dropped:** running the same program for the improved (non-fair) AI on top of its free colony ships. Head-to-head, 8 fresh seeds × 250 turns: improved share fell from 55 % to 53 % of planets and from 53 % to 51 % of population. It already has free colony ships, so building more mostly diverts production from industry and research.

Combine with "Improved AI" for the strongest fair opponent.

## Tests

- Rule off: 22 vanilla saves byte-identical.
