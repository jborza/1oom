# PLN-03 — Planetary projects

**Status:** done (v1). Checked on screen with tests/tools/ui_shot.sh.
**Decision:** projects are unlocked by tech (quick-decisions.md). Everything else is a ⚑ default.

![Project dialog and YARD tag](img/PLN-03-projects.png)

## Spec (as built)

- **Rule:** Rules → Expansion (new games) → More → "Planetary Projects" (`rules_projects`, second rules byte, bit 4).
- **Projects:** one per planet, bought for 250 BC from the empire reserve. Building another replaces it and costs again.

  | Project | Unlocked at | Bonus on that planet |
  |---|---|---|
  | Orbital Shipyard | Construction 8 | ships +25 % |
  | Research Institute | Computers 8 | research +25 % |
  | Deep Core Mine | Planetology 10 | industry +30 % |
  | Planetary Fortress | Force Fields 10 | defense +50 % |

  The bonus adds to the planet-focus (PLN-02) and empire-policy (ECO-03) bonuses.
- **Capture:** the project stays with the planet when it changes hands.
- **AI:** once a turn, if its reserve is at least 350 BC, it builds on its most productive planet without a project (over 30 production). It picks the unlocked project matching that planet's largest spending slider.
- **Classic UI:**
  - **Alt+B** on one of your planets offers the next unlocked project, with its cost and the current reserve; Yes builds it. If nothing new is unlocked, the dialog lists the unlock levels.
  - The planet picture shows a tag (YARD, INST, MINE, FORT) on any owned planet with a project.
- **Cmdline UI:** `project` shows the selected planet's project, the reserve and what is unlocked; `project N` builds.
- **Save:** one of the two padding bytes in each planet record.
- **Testing aid:** `-simturns` logs each AI's project count at the end of the `Sim: traits` line.

## Findings

- **AI usage:** AIs use it. Over 48 paired 150-turn games with the classic AI they built 1 037 projects, about 3.6 per empire. In a 200-turn improved-AI game the counts per empire were 0–17.
- **Economy:** galaxy totals barely change: production +0.7 %, tech −0.8 %, planets −0.4 %. The 250 BC price roughly pays for the bonus, so projects shift where an empire is strong rather than making everyone richer.

## Testing

- **Unit test:** tests/pln03_projects.c covers the rule off, tech lock, cost, the bonus on the right slider only, refusing a duplicate, replacing, and not enough reserve.
- **Cmdline:** checked on an AI-played save.
- **Classic screen:** the tag and the "nothing unlocked" dialog were checked on screen. The build dialog shares its code path with that one, but the actual purchase was covered by the unit test and the cmdline, not on screen.
- **ASAN:** a 200-turn game with all six page-2 rules on ran clean.
- **Vanilla:** 22/22 saves identical with the rule off.

## Not done

- Only four projects, all flat production bonuses. Nothing changes population, terraforming or growth.
- No build time; a project is bought instantly from the reserve.
