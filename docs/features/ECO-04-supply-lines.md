# ECO-04 — Supply lines

**Status:** done (v1). Checked on screen with tests/tools/ui_shot.sh.
**Decision:** combat penalty outside supply range, no attrition (quick-decisions.md). Numbers are ⚑ defaults.

![Out of supply](img/ECO-04-no-supply.png)

## Spec (as built)

- **Rule:** Rules → Expansion (new games) → More → "Supply Lines" (`rules_supply`, second rules byte, bit 3).
- **Supply range:** a star is in an empire's supply if it is within half the empire's fuel range of one of its colonies, with a minimum of 3 parsecs. Fuel range 4 gives 3 parsecs; fuel range 10 gives 5.
- **Penalty:** ships fighting at a star outside their supply get −1 attack level, −1 beam defense and −1 missile defense. Each point is 10 % to hit, as in vanilla.
- **Quick battles:** AI-vs-AI quick-resolved battles count an out-of-supply side at 85 % strength.
- **Not affected:** planets and monsters are always in supply.
- **AI:** both the classic and the improved (AI-01) attack logic want 20 % more force against targets outside their supply.
- **Classic UI:** for stars outside your supply, the planet box's range line turns red and reads "Range N, NO SUPPLY".
- **Save:** only the rule bit.

## Findings

- **Common case:** out-of-supply fighting is not rare. In four 150-turn games with the improved AI, 23–63 % of battle sides fought out of supply.
- **Paired runs:** the same seeds with the rule off and on, improved AI, 150 turns. 30 of 48 seeds kept a final save in both runs.

  | | Battles | Attacker won | Total production | Planets |
  |---|---|---|---|---|
  | Off | 2 897 | 48.0 % | 661 696 | 2 225 |
  | On | 3 151 | 47.7 % | 635 080 | 2 192 |

  More battles (+9 %) at the same attacker success, and a little less production. The penalty is mild; the AI adjusts by bringing more force.
- **Rejected:** a first draft used −2/−2 (a 40 % hit swing) and 75 % strength in quick battles; it was softened before measuring.

## Testing

- **ASAN:** a 150-turn game with the improved AI and `-realbattles` ran clean.
- **Vanilla:** 22/22 saves identical with the rule off.

## Not done

- No attrition or fuel effects (decided).
- Allies' colonies do not supply you.
- The supply range is not drawn on the map; only the planet box shows it.
