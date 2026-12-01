# ESP-03 / ESP-04 — Counterintelligence focus and spy networks

**Status:** done (v1). Checked on screen with tests/tools/ui_shot.sh.
**Decision:** espionage is "policy only": set a focus per empire (steal / sabotage / defend, with targeting), and outcomes resolve automatically like vanilla (quick-decisions.md). Numbers are ⚑ defaults.

![Races screen](img/ESP-spy-networks.png)

## What vanilla already covers

- **Per-empire focus:** spending and Hide / Sabotage / Espionage per empire.
- **Technology theft targeting (ESP-05):** a human picks the field to steal from after a successful mission (`ui_spy_steal`).

So this feature adds the two missing policy levers.

## Spec (as built)

- **Rule:** Rules → Expansion (new games) → More → "Spy Networks" (`rules_spynet`, second rules byte, bit 2).
- **Spy networks (ESP-04):** each empire has a network level of 0–100 % in every other empire. Each turn:
  - **Active spies** (Sabotage or Espionage) add 5 + the number of spies.
  - **Hiding spies** hold the level.
  - **No spies:** −10.
  - **Each caught spy:** −20.

  The level adds level/5 (up to +20) to the mission success roll. A network takes time to build and collapses when spies are caught.
- **Counterintelligence focus (ESP-03):** each empire may watch one rival. That rival's spies get +20 on the roll that decides whether they are caught.
- **AI:** watches the empire with the most spies planted on it.
- **Classic UI (Races screen):**
  - The security help text becomes "Watching: <race> (W) change"; W or a click cycles nobody → each known empire.
  - Each race box shows "Net N %", your network in that empire.
- **Cmdline UI:** `spies` lists both networks for each known empire; `spies N` watches player N, and 0 watches nobody.
- **Save:**
  - The watch target uses one per-empire padding byte.
  - The network table is an `ESP1` block after the other trailer blocks, written only when the rule is on.

## Findings

- **AI spying is rare between AIs:** they spy only on empires they dislike or are at war with, usually with a single spy that is often caught.
- **Seeds 100–103, 150 turns:** 7 to 247 network updates per game. Network levels peaked at 12–24 %, and 3–97 spies were caught per game.
- **A human builds faster:** with several spies, a network grows by 5 + spies per turn.
- **Seed 7:** no AI ever planted a spy.
- **Not measured:** catch and success rates with and without the rule. The effects are small additions to vanilla's percentage rolls and don't change which random numbers are drawn.

## Testing

- **ASAN:** a 200-turn game with all four page-2 rules on (spy networks, diplomatic memory, policies, AI personalities) ran clean.
- **Vanilla:** 22/22 saves identical with the rule off.

## Not done

- **ESP-01 intelligence reports, ESP-06 disinformation, ESP-07 reconnaissance ships, ESP-08 covert planetary operations:** not built.
- **ESP-02 new missions:** vanilla sabotage already exists; nothing new added.
- **No unit test:** the network update is a few lines inside `game_spy_turn` and was checked with temporary logging in AI games.
