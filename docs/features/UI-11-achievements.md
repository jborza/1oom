# UI-11 — Achievements

**Status:** done (v1). Checked on screen with tests/tools/ui_shot.sh.
**Decision:** built-in list only (quick-decisions.md). The list is a ⚑ default.

![Achievements](img/UI-11-achievements.png)

## Spec (as built)

- **When checked:** after every turn, for every human player. Each achievement unlocks once per user, not per game.
- **Storage:** unlocks are appended to `1oom_achievements.txt` in the user directory, one `key year` line each.
- **On unlock:** a turn message and a turn-log entry (UI-06).

| Key | Name | Condition |
|---|---|---|
| colony | First Colony | own 2 planets |
| expand | Expansionist | own 10 planets |
| power | Galactic Power | own a quarter of all stars |
| science | Scholar | tech levels summing to 150 |
| conquer | Conqueror | take a planet from another empire |
| admiral | Admiral | win 10 space battles (CBT-03 log) |
| allies | Statesman | allied with two empires at once |
| survivor | Survivor | reach the year 2400 |
| orion | Orion | hold Orion |
| victory | Emperor of the Galaxy | win the game |

- **Classic UI:** Races → Status → **A** lists all ten; unlocked ones are highlighted with their year. The header hint is now "(H)(B)(L)(A)".
- **Cmdline UI:** `achievements`.
- **No rule:** recording never changes the game.

## Testing

- **Unlock and persistence:** the example AI client (AI-09) unlocked First Colony in 2303. The file survived; the cmdline list showed it after reloading.
- **Classic screen:** checked with a prepared achievements file.
- **Vanilla:** 22/22 saves identical.

## Not done

- No per-game or per-difficulty achievements, no rarity, no hidden ones.
