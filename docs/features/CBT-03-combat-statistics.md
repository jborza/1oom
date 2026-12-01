# CBT-03 — Combat statistics

**Status:** done. Checked on screen with tests/tools/ui_shot.sh.

![Battles view](img/CBT-03-battles.png)

## Spec (as built)

- **Recording:** every space battle at a star is logged in `game_battle_handle_all`, both quick-resolved AI battles and tactical battles. Each record holds:
  - year and star;
  - attacker, defender and winner (an empire or a monster);
  - each side's ships before and after;
  - the planet's missile bases before and after.

  "After" is counted before the loser retreats, so retreating ships count as survivors.
- **Log size:** the 64 most recent battles are kept.
- **Totals per empire:** battles fought, battles won, ships lost and ships destroyed. Monsters count as 0 ships.
- **No rule:** recording is always on, because it changes nothing in the game.
- **Classic UI:** Races → Status → **B** toggles a battles view:
  - **Totals table:** one row per known empire.
  - **Latest battles:** the most recent battles you would know of, meaning ones you fought in or that happened at a star you have explored.

  The header hint reads "(H)istory (B)attles".
- **Cmdline UI:** `battles` shows the same.
- **Save:** a `BTL1` block after the other trailer blocks, always written. Older saves start with an empty log.

## Testing

- **Totals consistent:** ships lost across all empires equals ships destroyed across all empires: 942 = 942 in a 150-turn AI game, and 236 = 236 with `-realbattles` (tactical engine).
- **ASAN:** a 150-turn game with `-realbattles` ran clean.
- **Vanilla:** 22/22 saves identical up to the trailer.
- **Save round trip:** the classic screenshot above was taken from a reloaded save.

## Not done

- No per-battle damage, weapon or design statistics. Those would need hooks inside both combat engines.
- Ground combat (invasions) is not logged.
