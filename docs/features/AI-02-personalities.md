# AI-02 / AI-04 — AI personalities

**Status:** done (v1).
**Decision:** extend the vanilla per-AI traits so they change strategy (see quick-decisions.md).

## 1. Vanilla

Every AI already has a personality (`trait1`: Xenophobic, Ruthless, Aggressive, Erratic, Honorable, Pacifistic) and an objective (`trait2`: Diplomat, Militarist, Expansionist, Technologist, Industrialist, Ecologist). They are shown on the race report. In vanilla they mostly drive diplomacy (`game_diplo_tbl_reldiff`), plus small slider and research-field weights. In games they are hard to notice.

## 2. Spec (as built)

- **Rule:** Rules → Expansion (new games) → "AI Personalities" (`rules_ai_personality`, game rules byte bit 7). Off: classic games stay byte-identical (22/22 saves).
- **Attack margin by personality:** the AI scales the defense it must beat before attacking a planet. It applies to the classic and improved (AI-01) attack logic.

  | Personality | Defense it must beat |
  |---|---|
  | Aggressive | 75 % |
  | Ruthless | 90 % |
  | Erratic | 100 % |
  | Xenophobic | 110 % |
  | Honorable | 120 % |
  | Pacifistic | 150 % |
- **Treaties:** an Honorable AI never breaks an alliance or non-aggression pact to attack; a Ruthless one always does (vanilla: a random chance). This applies only to the classic attack logic; the improved AI never targets treaty partners.
- **Declaring war:** Aggressive and Ruthless AIs may also declare the fleet-strength war, which vanilla limits to Militarists and Expansionists. A Pacifistic AI needs a much worse relation before it declares a war over production (−250 instead of −150).
- **Spending:** once a planet's factories are full, vanilla splits its spare industry share between defense and research. Under the rule:
  - **Technologists** put all of it into research.
  - **Militarists** put half into ships, a quarter into defense, and a quarter into research.
  - **Everyone else** keeps the vanilla split.
- **Testing aid:** `-simturns` now also logs `Sim: traits <player> <personality> <objective> wars <n>`.

## 3. Findings

Paired runs: the same 48 seeds with the rule off and on, 150 turns, all six players on the improved AI. The tables show the mean change per empire.

| Variant tried | Total galaxy production vs. off |
|---|---|
| Fixed slider boost per objective (+15 ships / tech / industry …) plus fixing the vanilla eco-weight bug | −10.7 % |
| … boost only (no eco fix) | −14 % (alone) |
| … eco-weight fix only | −12 % (alone) |
| Attack margins only | −0.4 % |
| War-declaration changes only | −0.3 % |
| Spare industry: Militarist + Expansionist all to ships, Technologist all to research | −7.9 % |
| **As built** (Militarist half to ships, Expansionist vanilla) | **−2.8 %** |

Raising early-game ship or tech budgets starves industry growth and costs every AI production, so the objective only redirects spare industry once factories are built. The vanilla eco-weight bug (`w_eco` uses the industry weight) is left alone: fixing it moves budget into ecology that the AIs don't need.

**Measured differences, as built:**
- **Technologists** gain +9 tech levels over their vanilla selves, the most robust effect: +4 to +11 in every variant.
- **Attacks:** Aggressive (+12) and Erratic (+23) AIs launch more attacks over 150 turns, Pacifistic ones fewer (−8.5).
- **Noise:** Ruthless and Xenophobic AIs came out slightly negative. Per-trait attack counts are noisy: with the rule off, Honorable AIs launched 65 attacks and Ruthless ones 19, depending on where they start.

## 4. Not done

- Erratic personalities are not randomized further (vanilla already makes them start wars at random).
- Industrialists, Ecologists, Diplomats and Expansionists only keep their vanilla effects: Expansionists send colony ships and break treaties more readily, and objectives still weight research fields and sliders.
- No head-to-head strength measurement against vanilla AIs: the rule is per game, not per player.
- The Expansion rules page is full (10 slots); the next rule needs a second page.
