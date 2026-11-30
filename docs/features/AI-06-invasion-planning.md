# AI-06 — Better invasion planning (and the improved-AI framework)

**Status:** done; head-to-head shows no measurable effect yet (see findings)

## Framework for all AI improvements

- Each player has an "improved AI" flag, fixed at new game and stored in the save (game-level padding byte).
- **Rules → Expansion (new games) → "Improved AI"** (`rules_ai_improved`) turns it on for every AI player.
- **Testing:** `-aiimproved MASK` sets it per player (bit 0 = player 1), so improved and classic AIs play in the same game.
- **`tests/tools/ai_h2h.sh BINARY TURNS SEEDS…`** runs every seed twice (improved on players 1, 3, 5, then 2, 4, 6) and prints the improved empires' share of planets and population; 50 % = no difference.
- Improvements check `AI_IMPROVED(g, player)`. With the flag off the classic code runs unchanged, and vanilla saves stay byte-identical.

## AI-06 as built

Classic AI: sends half a planet's population to any enemy planet where it has ships in orbit, ignoring missile bases and enemy fleets (which shoot transports down) and the defenders' numbers.

Improved AI: invades only targets with no missile bases and no enemy ships in orbit. It pools troops (half the population) from up to 3 of the nearest eligible planets, needs at least 1.5 × the defenders + 5, and otherwise keeps the troops home.

## Findings

- Head-to-head, 6 seeds × 2 placements × 150 turns: improved share 50 % of planets and 50 % of population. No difference.
- Instrumented run (200 turns): only 3 invasions were planned by all six AIs together. Most ground battles were rebellions. **AIs barely invade at all**, so invasion quality can't matter much yet.
- The bigger lever is getting the AI to attack in the first place (AI-01 improved strategic AI: fleet concentration and target choice). That's next on the AI track.
