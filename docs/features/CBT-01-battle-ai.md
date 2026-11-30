# CBT-01 — Improved battle AI

**Status:** investigated; no change kept (the tested change made the AI weaker)

## 1. How the classic battle AI decides

- **Targeting** (`game_ai_battle_rival`): each stack values every enemy stack as "ships I can kill this turn × that stack's damage output" (with special cases for planets, missiles and bio weapons). That already focuses fire on the most dangerous killable stack, so it wasn't changed.
- **Retreat** (`game_ai_classic_battle_ai_retreat`, evaluated for side R, which is always the AI's side against a human): compares the share of HP each side loses per turn, but multiplies the opponent's share by v ≈ 10–55 (by difficulty, planet, random). So the AI only retreats when it's being destroyed ~30× faster than the enemy, i.e. it practically fights to the death.

## What was tried

Improved AI retreats when it loses its own HP share faster than the enemy by a threshold (higher when defending its own planet). Head-to-head with `-realbattles`, 24 seeds × 2 placements × 200 turns, compared with the improved AI as committed (AI-05):

| Retreat rule | Planets | Population |
|---|---|---|
| classic (fight on), as committed | **54 %** | **53 %** |
| retreat at 1.4× (3× at own planet) | 52 % | 50 % |
| retreat at 2× (4× at own planet) | 51 % | 51 % |
| decline before the first shot when losing > 3× faster (never at own planet) | 53 % | 51 % |

Earlier retreats lose planets and position more than they save ships, and declining hopeless fights before they start doesn't help either (within noise, slightly worse). So the classic "fight on" rule stays.

## Ideas not yet tried

- Movement and range keeping per weapon type (`game_battle_ai_best_range`).
