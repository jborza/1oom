# RAC-02 — Racial events

**Status:** done (v1).
**Decision:** racial events were added to the wishlist (quick-decisions.md). Everything else is a ⚑ default.

## Spec (as built)

- **Rule:** Rules → Expansion (new games) → More → "Racial Events" (`rules_racial_events`, second rules byte, bit 6).
- **Frequency:** from year 15, each turn has a 1 in 12 chance that one random empire gets its race's event at one of its planets. This is independent of the EVT-01 events.
- **Messages:** humans get the usual turn message. Every event is logged as `Event: racial: …`.

| Race | Event | Effect |
|---|---|---|
| Human | Diplomatic Corps | relations +10 with every known empire |
| Mrrshan | Hunting Fleet | 2 ships of the newest armed design at the planet |
| Silicoid | Lithic Surge | +20 factories |
| Sakkra | Spawning Season | up to +15 population (not above max) |
| Psilon | Eureka | 2× the empire's research (min 40 RP) into a random field |
| Alkari | Wind Riders | the empire's research (min 30 RP) into Propulsion |
| Klackon | Hive Surge | a third of production (min 20 BC) to the reserve |
| Bulrathi | War Games | +2 missile bases |
| Meklar | Self-Repairing Factories | +10 % factories, up to what the population can operate |
| Darlok | Shadow Network | +1 spy in every known empire |

## Testing

- **AI games:** four 150-turn games produced 31 events covering every race present.
- **ASAN:** a 200-turn game with the rule on ran clean.
- **Vanilla:** 22/22 saves identical with the rule off.

## Not done

- One event per race. No choices, no negative racial events.
