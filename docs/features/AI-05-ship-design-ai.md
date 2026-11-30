# AI-05 — Stronger ship-design AI (and real AI battles for testing)

**Status:** done (improved AI only)

## 1. How it works in vanilla

- **Design:** `game_ai_classic_design_ship` picks a random hull (weighted toward large) and fills it with randomly chosen components and weapons.
- **AI-vs-AI battles never fight.** `game_ai_classic_battle_ai_ai_resolve` compares a weight per ship built from component *tech indices* (shield × 5, computer × 5, weapon type index, armor × 10, special indices × 2, construction level / 2) times hull weight. Weapon counts and real damage don't count. So design quality barely matters between AIs; it matters in real battles against a human.

## Test tool: `-realbattles`

- AI-vs-AI battles run through the full tactical engine with both sides on autopilot (the same path as a human pressing Autoresolve) instead of the quick estimate. Without a human, the battle prompt and the results screen are skipped.
- `tests/tools/ai_h2h.sh` passes extra options through `EXTRA`, e.g. `EXTRA=-realbattles tests/tools/ai_h2h.sh …`.
- Fast enough: 200 turns run in seconds. Clean under AddressSanitizer.
- Note for zsh users: pass the seeds inline, not through an unquoted variable.

## 3. Spec (as built)

The improved AI generates 6 candidate designs with the classic generator and keeps the one with the best combat value per cost. Following Lanchester's square law, a fleet bought with a fixed budget fights like ships² × damage × durability, so the score is

  damage × effective HP / cost²

- **damage** = Σ weapons × average damage × shots per turn × damage multiplier, × ammo factor for missiles (shots / (shots + 2)); bombs count ¼ except on bombers; × (1 + 0.1 × computer level).
- **effective HP** = HP × (1 + 0.15 × shield absorb) × (1 + 0.05 × maneuver).

Colony ships and classic AIs use the original single design, in the same random order, so vanilla stays byte-identical.

## Measurements (head-to-head, 8 fresh seeds × 2 placements)

| Battles | Improved AI | Planets | Population |
|---|---|---|---|
| quick estimate, 250 turns | without design change | 55 % | 53 % |
| quick estimate, 250 turns | best-of-6 designs | 55 % | 54 % |
| real, 200 turns | without design change | 52 % | 50 % |
| real, 200 turns | **best-of-6 designs** | **55 %** | **52 %** |

The improved AI's other strengths (concentration, invasions) were tuned against the quick estimate; in real battles they are worth less, and good designs make up part of that. Its battle tactics (CBT-01) can now be measured the same way.
