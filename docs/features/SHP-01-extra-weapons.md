# SHP-01 — Additional weapons

**Status:** done (v1).
**Decision:** fill gaps in existing tiers, all weapon types, existing visual effects, no new weapon mechanics (quick-decisions.md).

## Spec (as built)

- **Rule:** Rules → Expansion (new games) → More → More → More → "Extra Weapons" (`rules_weapons`, fourth rules byte `evn.rules4` bit 0, a former padding byte of the events block).
- **New weapons:** five heavy (range 2) variants of weapons that had none. Each uses three times the cost, space and power of its base weapon, like vanilla's Heavy Laser to Laser. Each keeps its base's damage, special effect, graphics and sound, and is unlocked by the base weapon's tech.

  | Weapon | Base | Damage | Special |
  |---|---|---|---|
  | Heavy Mass Driver | Mass Driver | 5–8 | halves enemy shields |
  | Heavy Gatling Laser | Gatling Laser | 1–4 | fires 4 times a turn |
  | Heavy Pellet Gun | Neutron Pellet Gun | 2–5 | halves enemy shields |
  | Heavy Graviton | Graviton Beam | 1–15 | streaming |
  | Heavy Particle | Particle Beam | 10–20 | halves shield strength |

- **Saved designs:** the weapons are appended after the 64 vanilla entries, so saved designs keep their numbers.
- **MOO1.3 export:** refuses games whose designs use them.
- **AI:** the classic designer picks weapons by table position (later = stronger), so it never picks an extra weapon directly. After it picks a weapon, it swaps in that weapon's heavy variant when one is available. The total space stays the same (fewer, longer-ranged guns); bombers and slots with fewer than 3 guns are excluded.

## Findings

- **AI use is rare:** a temporary log over four 150-turn AI games counted one swap each in two of them (still with a coin flip, removed afterwards).
- **Why:** AIs usually design around their newest weapon tech, which seldom has a heavy variant.

## Testing

- **ASAN:** a 150-turn `-realbattles` game ran clean.
- **Vanilla:** 22/22 saves identical with the rule off.
- **Not checked on screen:** the classic design screen, which lists every weapon the empire has.

## Not done

- No missile or bomb additions (missiles already come in 2- and 5-shot racks).
- The improved AI's best-of-6 design scoring doesn't treat the heavy variants specially.
