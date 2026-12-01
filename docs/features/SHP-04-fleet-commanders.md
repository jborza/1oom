# SHP-04 — Fleet commanders

**Status:** done (v1). Checked on screen with tests/tools/ui_shot.sh.
**Decision:** offered for hire occasionally, assigned to a fleet for a small combat bonus, gain XP, can die (quick-decisions.md). Numbers are ⚑ defaults.

![Commander tag](img/SHP-04-commander-tag.png)

## Spec (as built)

- **Rule:** Rules → Expansion (new games) → More → More → "Fleet Commanders" (`rules_commanders`, third rules byte, bit 4).
- **Posted at a star:** 1oom has no persistent fleet objects, only ships in orbit at each star and groups in flight. So a commander is posted at a star and commands whatever ships of the empire fight there.
- **Hiring:** each empire has 2 commander slots. From year 20, an empire with a free slot gets a commander with a 1 in 25 chance each turn, posted at its largest fleet (hull-weighted). Humans get a turn message.
- **Bonus:** ships fighting at the commander's star get +1 attack, plus 1 more per 3 levels (level 1–9; +4 at level 9). In AI-vs-AI quick battles that side counts 10 % stronger per point.
- **Experience:** every battle at its star gives XP (2 for a win, 1 for a loss). It levels up after 3 × level XP.
- **Death:** a lost battle kills the commander with a 1 in 4 chance.
- **Moving:**
  - **Humans:** Alt+K on one of your planets posts your next commander there; cmdline `cmdr [N]` lists them or posts number N.
  - **AIs:** the first commander follows the largest fleet every turn.
- **Display:** a planet with one of your commanders shows "CMDR Ln" in the planet box.
- **Log and save:** hires, level-ups and deaths go to the turn log (UI-06). Commanders are saved in a `CMD1` trailer block when the rule is on.

## Findings

- **AI games with `-realbattles`, 200 turns:** every empire filled both slots (12 hires). Commanders gained 2–6 levels in total per game, and one died.

## Testing

- **ASAN:** a 150-turn game with `-realbattles` ran clean.
- **Vanilla:** 22/22 saves identical with the rule off.

## Not done

- Commanders don't travel with ships in flight; they stay at their post until moved.
- No traits, portraits or hiring choice.
