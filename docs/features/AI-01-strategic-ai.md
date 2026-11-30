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

## Ground-combat troop estimate (follow-up)

Ground combat (`game_ground_kill`): each round both sides roll d100 + tech force (defender +5, ties to the defender) and the loser loses one troop. With force difference d, the attacker wins a round with probability p(d), so attrition needs about defenders × (1 − p) / p. `game_ground_troops_needed` computes p exactly from the two empires' ground tech (`game_ground_tech_force`, a copy of the battle setup so the battle code itself is untouched) and adds a 25 % margin plus 3 troops per missile base.

| Version | Seeds × turns | Planets | Population |
|---|---|---|---|
| flat 1.5 × defenders (commit 4d3ed883) | 8 × 250 (seeds 0x11…0x88) | 56 % | 53 % |
| exact p(d) estimate | same seeds | 57 % | 56 % |
| flat 1.5 × defenders | 8 fresh seeds (0x101…0x808) | 52 % | 47 % |
| exact p(d) estimate | same fresh seeds | **55 %** | **53 %** |

## 4. Next steps for AI strength

- AI-05 (ship design), AI-02/04 (personalities that change strategy) and AI-07 (Fair difficulty) can now be measured with the same tool.
