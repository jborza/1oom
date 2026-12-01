# UI-10 — Game statistics

**Status:** done. Checked on screen with tests/tools/ui_shot.sh.

![History view](img/UI-10-history.png)

## Spec (as built)

- **Recording:** at the end of every turn, each empire's five Racial Stats values are recorded: fleet, tech, production, population and planets, each 0–100, as the vanilla Empire Status screen computes them (`game_stat_sample`). The table holds 400 samples. When it fills, it keeps every other sample and records every 2nd year from then on, so a whole game always fits.
- **No rule:** recording is always on, because it changes nothing in the game.
- **Classic UI:** Races → Status. "(H) History" in the header (key H or a click) swaps the bars for line graphs in the same six boxes.
  - Each graph is scaled to its own peak, so small values such as population stay readable.
  - Total Power is each empire's sum relative to the leader in that year, like the bar.
  - Only empires you have contact with are shown, as on the bar view.
- **Cmdline UI:** `history [STAT]` prints one row per recorded year: the five-stat total, or one stat (0–4).
- **Save:** the table follows the save's end mark as a trailer (`HST1`, year0, step, num, then num × players × 5 bytes).
  - Old saves have no trailer and start with an empty history.
  - Other 1oom builds warn about the extra bytes and ignore them.
  - Loading an older save of the same game truncates the history at that year; a gap repeats the last sample.

## Testing

- **Game state:** the save prefix stays byte-identical to vanilla (22/22). Only the trailer is new, so the identity check now compares the vanilla length (see `tests/tools/gen_saves.sh`).
- **Unit test:** tests/ui10_history.c covers filling, halving, odd years after halving, truncation and gaps.
- **Save round trip:** 3 turns, quit, load, 2 more turns gives a continuous 2301–2305 history.
- **ASAN:** a 300-turn all-AI game (it ended in 2599) ran clean.

## Not done

- UI-06 turn history (past events and decisions) needs a separate event log; this table stores only numbers.
- The values are the status screen's coarse 0–100 scale; fleet and production are logarithmic there.
