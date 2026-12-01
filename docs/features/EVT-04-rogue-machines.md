# EVT-04 — Rogue machine civilization

**Status:** done (v1).
**Decision:** none was asked; everything is a ⚑ default.

## Spec (as built)

- **Rule:** Rules → Expansion (new games) → More → More → "Rogue Machines" (`rules_machines`, third rules byte, bit 1). Independent of Pirate Enclaves.
- **Arrival:** in year 100 (2399) a machine hive of strength 150 awakens at an empty star at least 4 parsecs from every homeworld. Everyone gets a message and a turn-log entry. It happens once per game.
- **Hives as pirate bases:** a hive is an EVT-05 pirate base with a machine flag, stored in the last free planet byte. So it:
  - blocks colonization;
  - raids the nearest colony within 4 parsecs, destroying factories;
  - fights fleets that arrive in orbit;
  - is attacked by AIs with clearly stronger fleets.
- **Differences from pirates:**
  - **Growth:** hives grow 2 per turn (pirates 1), up to 250.
  - **Spreading:** every 10 years each hive of strength 100+ seeds a new hive (strength 40) at the nearest empty star within 4 parsecs.
  - **Reward:** destroying a hive gives the usual loot plus 5 RP per point of strength in a random field.
- **Display:** the planet box shows "MACHINE HIVE n"; messages talk about machine drones and hives.

## Findings

- **AI-only games:** seeds 101, 103 and 104, 200 turns. Each machine civilization founded 2–3 hives before the AIs destroyed them all.

## Testing

- **ASAN:** a 200-turn game with machines and pirates on ran clean.
- **Vanilla:** 22/22 saves identical with the rule off.

## Not done

- Hives have no fleets and never invade colonies.
