# RAC-01 — Racial ship traits

**Status:** done (v1).
**Decision:** a few unique techs, hull bonuses or components per race (wishlist). v1 delivers hull bonuses; the numbers are ⚑ defaults.

## Spec (as built)

- **Rule:** Rules → Expansion (new games) → More → More → "Racial Ships". It is stored in a new third rules byte, `evn.rules3` bit 0, a former padding byte of the events block.
- **Traits:** applied to every ship of the race in space combat, next to vanilla's Mrrshan +4 attack and Alkari +3 defense.

| Race | Trait |
|---|---|
| Human | Diplomatic hulls: +1 missile defense |
| Silicoid | Crystal armor: +25 % hit points |
| Sakkra | Regenerating hulls: at least 15 % repair per turn |
| Psilon | Advanced computers: +2 attack |
| Klackon | Swarm crews: +1 beam defense |
| Bulrathi | Heavy hulls: +20 % hit points |
| Meklar | Cybernetic crews: +1 attack, +1 defense |
| Darlok | Stealth plating: +2 missile defense |
| Mrrshan, Alkari | unchanged (they already have vanilla bonuses) |

- **Quick battles:** AI-vs-AI quick-resolved battles add the same +12 design weight vanilla gives Mrrshan and Alkari.
- **Classic UI:** the empire report shows the trait name under the race's personality and objective.

## Findings

- **Paired runs:** 48 seeds, 150 turns, classic AI. Planet changes per race ranged from −22 % to +10 %, with no consistent sign for the races that got bonuses.
- **Why:** the classic AI rarely invades, so combat bonuses barely move planet counts and the differences are mostly knock-on effects.
- **Expected direction:** the two races without a new trait, Mrrshan and Alkari, lost 8–9 % of their planets.

## Testing

- **ASAN:** a 150-turn game with `-realbattles` (tactical engine) ran clean.
- **Vanilla:** 22/22 saves identical with the rule off.

## Not done

- No unique racial technologies or components; only hull traits.
- The cmdline UI does not show the traits.
