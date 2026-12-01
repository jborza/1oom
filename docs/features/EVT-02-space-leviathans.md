# EVT-02 — Space leviathans

**Status:** done (v1).
**Decision:** none was asked; everything is a ⚑ default.

## Spec (as built)

- **Rule:** Rules → Expansion (new games) → More → More → "Space Leviathans" (`rules_leviathans`, third rules byte, bit 3).
- **Arrival:** in year 50 (2349), one leviathan per two empires (rounded up) appears at an empty star at least 4 parsecs from every homeworld. Everyone gets a message and a turn-log entry.
- **Base mechanics:** a leviathan is an EVT-05 base of type 3 (planet byte `machine`), strength 120, growing 1 per turn. So it:
  - blocks colonizing its star;
  - raids the nearest colony within 4 parsecs (factories);
  - fights fleets in orbit;
  - is hunted by AIs with clearly stronger fleets.
- **Roaming:** every 5 turns each leviathan moves to a random empty star within 4 parsecs with no fleets in orbit, keeping its strength.
- **Reward:** killing one gives the usual loot (5 BC per point of strength).
- **Display:** the planet box shows "LEVIATHAN n".

## Findings

- **AI-only games, 200 turns:** seed 101 had 3 leviathans, 69 moves and all 3 slain. Seed 103 had 3 leviathans, 43 moves and none slain.

## Testing

- **ASAN:** a 200-turn game with leviathans, vaults, machines and pirates all on ran clean.
- **Vanilla:** 22/22 saves identical with the rule off.

## Not done

- No new graphics or tactical battles; the vanilla Space Crystal and Amoeba are unchanged.
