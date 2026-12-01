# TEC-05 / TEC-07 — Technology synergies and advanced research

**Status:** done (v1).
**Decision:** tech content was asked to be large (quick-decisions.md); v1 delivers two systems that need no new tech data. Numbers are ⚑ defaults.

## Spec (as built)

- **Rule:** Rules → Expansion (new games) → More → More → "Advanced Research" (`rules_advanced`, third rules byte, bit 5).
- **TEC-05 synergies:** when two fields reach the given levels, every planet of the empire gets a bonus. It adds to focus, policy and project bonuses.

  | Synergy | Needs | Bonus |
  |---|---|---|
  | Automated Shipyards | Construction 20 + Computer 15 | ships +10 % |
  | Gaia Engineering | Planetology 25 + Construction 15 | ecology +15 % |
  | Phase Shielding | Force Field 20 + Weapon 15 | defense +15 % |
  | Neural Networks | Computer 25 + Planetology 15 | research +10 % |
  | Warp Logistics | Propulsion 20 + Construction 15 | industry +5 % |

- **TEC-07 repeatable research:** vanilla already has repeatable late research. Once a field's list is used up it offers future techs at levels 55, 60, … up to 100 (`game_tech_get_next_techs`). Only after level 100 is there nothing left, and then research decays by 10 % a turn. With the rule, such a field instead buys advanced levels.
  - **Cost and cap:** level n costs 5000 × n RP; the maximum is level 10.
  - **Bonus:** each level gives +3 % to one slider: Computers → research, Construction → industry, Force Fields → defense, Planetology → ecology, Propulsion and Weapons → ships.
  - **Log and save:** level-ups go to the turn log. Levels are saved in an `ADV1` trailer block.
- **Cmdline UI:** `adv` lists field levels, advanced levels and which synergies are active.

## Findings

- **Synergies:** in a 200-turn AI game (seed 101), player 1 reached field levels 16–32 by 2501 with 2 of 5 synergies active.
- **Advanced levels:** they need a field past the vanilla future techs (level 100). No AI got anywhere near that in 200–350-turn games, so this part was not observed in play. In practice the synergies are the feature; repeatable research is vanilla's.

## Testing

- **ASAN:** a 200-turn game with the rule and policies on ran clean.
- **Vanilla:** 22/22 saves identical with the rule off.

## Not done

- **New technologies (TEC-01), exclusive pairs (TEC-02), rare and lost techs (TEC-03/06), prototypes (TEC-04):** not built. They need new tech table entries, which live in the original data files.
