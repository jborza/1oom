# AI-01 — Improved strategic AI (first step: fleet concentration)

**Status:** done; measurable edge head-to-head
**Uses:** the improved-AI framework from AI-06 (per-player flag, `-aiimproved`, `tests/tools/ai_h2h.sh`).

## 1. Why the AI barely attacks

`game_ai_classic_turn_p1_send_attack` attacks only from a few "front" planets, and only when **that single planet's** fleet threat beats the target's defense (ship threat + missile bases). AI fleets are spread over many planets, so that test rarely passes. In a 200-turn all-AI game the six AIs planned 3 invasions in total.

## 3. Spec (as built, improved AI only)

- **Concentration:** before the classic attack step, for each enemy target in fuel range (no alliance or non-aggression pact), add up the AI's forces at every planet within range of it. If the total beats the target's defense by 25 %, fleets launch from all those planets at once. The classic attack step still runs afterwards.
- **Invasions (AI-06, relaxed):** missile bases no longer block an invasion; they add 3 troops each to the requirement (bases shoot transports). Enemy ships in orbit still block it.

## Measurements (`tests/tools/ai_h2h.sh`, huge galaxy, 6 AIs, improved on alternating empires)

| Version | Seeds × turns | Improved share of planets | of population |
|---|---|---|---|
| AI-06 alone | 6 × 150 | 50 % | 50 % |
| + concentration | 6 × 150 | 52 % | 50 % |
| + concentration | 8 × 250 | **56 %** | 53 % |
| + tech-scaled troop estimate (rejected) | 8 × 250 | 53 % | 52 % |

The tech-scaled estimate (more troops when the defender has better ground tech) made invasions rarer and did no better, so it was dropped.

Instrumented 200-turn game: 50 concentrated attacks and 12 pooled invasions by the improved AIs.

## 4. Next steps for AI strength

- Ground battles are still lost about half the time; better troop estimates need a closer look at how ground combat rolls.
- AI-05 (ship design), AI-02/04 (personalities that change strategy) and AI-07 (Fair difficulty) can now be measured with the same tool.
