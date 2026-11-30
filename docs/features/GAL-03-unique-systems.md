# GAL-03 — Unique star systems

**Status:** done
**Wishlist:** rare systems with distinctive properties or rewards.

## 3. Spec (as built, ⚑ defaults)

- **Part of the Planet Traits rule** (PLN-01): with traits on, each galaxy gets 2 unique systems (3 on Large and bigger), placed after traits on their own random stream, at least 4 parsecs from every homeworld, on habitable planets with no special and no traits.
- Built only from existing planet properties, so every screen already shows them:

| System | Type | Growth | Special | Trait | Max pop |
|---|---|---|---|---|---|
| Garden world | Terran | Gaia | — | — | 110 |
| Treasure world | Barren | Hostile | Ultra Rich | Crystalline | 50 |
| Ancient capital | Jungle | Normal | Artifacts | Unusual biosphere | 80 |

- Each is logged at generation (`Unique system: NAME (kind)`).

## Tests

- All-AI game with traits on: 3 unique systems generated, 150 turns fine.
- Traits off: 22 vanilla saves byte-identical.
