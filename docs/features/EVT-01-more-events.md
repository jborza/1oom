# EVT-01 — Additional random events

**Status:** done (v1; messages not yet seen in a played game)

## 1. How it worked before

MOO1 has 16 events (`gameevent_type_t`). Each fires at most once per game and has its own news-screen artwork.

## 3. Spec (as built, all ⚑ defaults)

- **Rule:** Rules → Planetary Development → "More Random Events (new games)" (`rules_more_events`, game rules byte bit 4).
- From year 10, a 1-in-15 chance each turn that a random living empire gets one of these at a random planet of theirs. They can repeat, and they're reported as turn messages, so no new artwork is needed:

| Event | Effect |
|---|---|
| Refugees | +up to 10 population (not above max) |
| Mineral strike | +50 + year/2 BC to the reserve |
| Solar flare | half the planet's missile bases destroyed |
| Research breakthrough | one turn of the empire's research (min 20 RP) added to a random field |
| Trade windfall | 20 % of total production (min 10 BC) to the reserve |
| Industrial strike | 10 % of the planet's factories destroyed |

- The vanilla events are unchanged.

## Tests

- All-AI, 250 turns with every new rule on at once: 17 events of all six kinds; clean under AddressSanitizer.
- Rule off: 22 vanilla saves byte-identical.
