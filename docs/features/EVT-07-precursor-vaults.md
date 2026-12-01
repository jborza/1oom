# EVT-07 / EVT-06 — Precursor vaults

**Status:** done (v1).
**Covers:** EVT-07 (multiple Orion-like mysteries, each with a guardian and a reward) and EVT-06 (precursors, tied to lost technology). Everything is a ⚑ default.

## Spec (as built)

- **Rule:** Rules → Expansion (new games) → More → More → "Precursor Vaults" (`rules_vaults`, third rules byte, bit 2).
- **Placement:** at new game, 1 vault (small galaxy), 2 (medium) or 3 (large and up) are placed on habitable empty stars.
  - At least 5 parsecs from every homeworld and 4 from each other; never Orion.
  - Placement uses its own random stream, so the rest of the galaxy is the same as without the rule.
- **Guardian:** each vault is a strength-220 guardian built on the EVT-05 base mechanics (planet byte `machine` = 2). It blocks colonization and fights fleets in orbit. Unlike pirates and machine hives it neither grows nor raids. Failed attacks wear it down (half the attacking power each time), and AIs attack it when clearly stronger.
- **Reward:** the empire that destroys the guardian gets:
  - **Lost precursor knowledge:** 1500 + 10 × year RP in each of its two weakest research fields;
  - **The planet:** it becomes Ultra Rich (still to be colonized);
  - **A rare technology (TEC-03):** a real tech up to 10 levels above the empire's current level in a random field that is **not** on its own research list, so it could never have been researched. It is logged as `Vault: player … gets rare tech`.

  A turn-log entry records it.
- **Display:** the planet box shows "PRECURSOR VAULT n".

## Findings

- **Placement:** fresh games on seed 7 got 1 / 2 / 3 vaults (small / medium / large).
- **AI clearing:** in 200-turn AI games (seeds 101, 103) the AIs cleared two vaults each, after earlier failed attacks had worn them down.
- **Rare techs:** each of those clears granted one.

## Testing

- **ASAN:** a 200-turn game with vaults and machines ran clean.
- **Vanilla:** 22/22 saves identical with the rule off.

## Not done

- Every vault has the same guardian and reward kind. No unique guardian graphics or battles; the fight is the abstract pirate fight.
