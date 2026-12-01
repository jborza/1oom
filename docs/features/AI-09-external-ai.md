# AI-09 — External AI interface

**Status:** done (v1).
**Decision:** extend the cmdline UI with text state and text commands (quick-decisions.md).

## Spec (as built)

- **Commands:** `1oom_cmdline` already accepts every player action as a text command (`g`, `fs`, `s`, `b`, `ts`, `policy`, …).
- **New `state` command:** prints a machine-readable snapshot of everything the current player may know.
  - One record per line: the record kind first, then `key=value` fields.
  - Spaces and `=` inside names become `_`.
  - The snapshot ends with a line `end`.

  | Record | Fields |
  |---|---|
  | `game` | year, player, players, stars, race, reserve, tax, security, fuel_range, scanner_range, production, research |
  | `tech` | field, level, slider, researching |
  | `design` | id, name, hull, cost, count |
  | `contact` | player, race, treaty, relation, trade, spies |
  | `planet` | id, name, x, y, explored, in_range. Own planets add owner, type, maxpop, pop, factories, bases, prod, the five sliders and build. Explored ones add type and maxpop. Ones with a known owner add owner, seen_pop and seen_bases. |
  | `orbit` | planet, owner, ships (count per design). Own orbits always; others only within scanner range. |
  | `fleet` | id, owner, x, y, speed, ships. Own fleets add dest; others appear only when visible. |
  | `transport` | id, owner, x, y. Own transports add dest and pop. |

- **Prompts:** every prompt ends in `> ` with no newline.
  - **Main prompt:** `Emperor | YEAR | Planet > `.
  - **Questions** (research choice, battles, colonizing, …) list their options as `X) text`.
- **Example client:** `tests/tools/ai_client_example.py BINARY TURNS [1oom options]` drives the game through this protocol.
  - It answers questions from their listed options (prefers Autoresolve, Yes, then the first option).
  - Each turn it sends fleets in orbit of its planets to the nearest unexplored stars, then ends the turn.
  - Set `TRACE=1` to see the conversation.

## Testing

- **Example client:** 40 turns from `-new 432:0:0:7:1` finish in year 2340 with 3 stars explored and 2 planets owned. Simply ending turns explores 1 star.
- **Game state:** unchanged; `state` only reads.

## Not done

- **No strict machine protocol for questions:** clients have to parse the option lists.
- **No turn-result records:** battles, events and messages appear only as normal text before the next prompt.
- **No socket or pipe mode:** stdin/stdout only.
