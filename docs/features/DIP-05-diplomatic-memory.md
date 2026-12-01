# DIP-05 — Diplomatic personalities (diplomatic memory)

**Status:** done (v1). Checked on screen with tests/tools/ui_shot.sh.
**Decision:** AIs remember what you did, weighted by personality; shown in diplomatic history (quick-decisions.md). Numbers are ⚑ defaults.

![Memory panel](img/DIP-05-memory.png)

## Vanilla

Every diplomatic act (`game_diplo_act`) moves an AI's current relation, already scaled by personality: Honorable AIs take negatives ×2, Xenophobic ones ×1.5. But every turn the relation drifts back toward a fixed base relation (`relation2`), so AIs effectively forget.

## Spec (as built)

- **Rule:** Rules → Expansion (new games) → More → "Diplomatic Memory" (`rules_dipmemory`, second rules byte, bit 1).
- **Memory score:** each empire keeps a score (−60..+60) for every other empire.
  - Every diplomatic act adds to it, weighted by the observer's personality:

    | Personality | Bad acts | Good acts |
    |---|---|---|
    | Honorable | ×0.75 | ×0.5 |
    | Xenophobic | ×0.5 | ×0.25 |
    | Pacifistic | ×0.5 | ×0.625 |
    | Aggressive, Erratic | ×0.375 | ×0.375 |
    | Ruthless | ×0.25 | ×0.375 |

    These apply on top of the vanilla scaling.
  - Breaking a treaty adds −40 before weighting.
- **Effect:** the relation now drifts toward base relation + memory, instead of the plain base. A grudge keeps relations low long after the act, and gratitude keeps them high.
- **Fading:** memory fades by 1 point every 2 years, or every 4 years for Honorable and Xenophobic empires.
- **History:** the 6 most recent acts whose weighted effect is at least 4 points are listed per pair, with year, kind and effect. Kinds include attacks, invasions, spying, sabotage, theft, treaty breaking, votes, trade and alliance help.
- **Classic UI:** Races → Report on an AI empire → "(M) Memory" (key M or click) swaps the tech lists for "What the … remember": their feeling toward you, how fast they forget, and the act list.
- **Cmdline UI:** `memory` lists every known empire's score toward you and its remembered acts.
- **Save:** a `DIP1` block after the UI-10 history trailer, written only when the rule is on.

## Testing

- **Unit test:** tests/dip05_memory.c covers the rule off, personality weights, small acts not listed, clamping, list order and length, drift target, and fading speed.
- **AI-only games:** 48 paired seeds, 150 turns, show almost no change between AIs: 342 vs 340 wars at the end, production −0.3 %. AIs rarely act against each other in remembered ways; the feature is about how they treat you.
- **ASAN:** a 200-turn game with Diplomatic Memory, Empire Policies and AI Personalities on ran clean, and its memory survived a save and reload.
- **Vanilla:** 22/22 saves identical with the rule off.

## Not done

- No new diplomatic messages that quote the memory ("We have not forgotten …").
- Not measured with a human player: whether grudges noticeably block treaties in play needs a real game.
- Declaring war is not recorded on its own; vanilla's `game_diplo_start_war` does not say who declared.
