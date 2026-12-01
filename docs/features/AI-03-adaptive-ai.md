# AI-03 — Adaptive AI

**Status:** done (v1), part of the improved AI (`-aiimproved` / Rules → Expansion → "Improved AI").

## Spec (as built)

- **When:** each time an improved AI re-plans its planet budgets (the vanilla countdown, every 2–6 turns).
- **Comparison:** it compares fleet strength (ships × hull weight) with every known empire that is at war with it or that it dislikes (relation below −20).
- **Response:** if the strongest such fleet is more than 1.5× its own, every planet moves up to 10 budget points from research to ships.

## Findings

Head-to-head: improved AI on players 1, 3, 5, then on 2, 4, 6. Seeds 101–108, 150 turns. The table shows the improved empires' share of planets.

| Variant | Planets | Population |
|---|---|---|
| Improved AI before AI-03 | 55.2 % | 53.7 % |
| Shift to ships under threat, to research when safe | 54.3 % | 50.7 % |
| **As built: shift to ships under threat only** | **57.2 %** | **54.0 %** |

Moving budget into research when the AI felt safe made it weaker, so only the threat response is kept.

## Not done

- No adaptation of ship designs to the enemy's weapons (missiles vs beams).
