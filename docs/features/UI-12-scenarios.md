# UI-12 — Scenarios

**Status:** done (v1). Checked on screen with tests/tools/ui_shot.sh.
**Decision:** built-in list only (quick-decisions.md). The scenarios are ⚑ defaults.

![Custom Game with a scenario](img/UI-12-scenarios.png)

## Spec (as built)

- **Where:** Game → Custom Game → "Scenario". Each click moves to the next scenario and applies it at once; after the last comes "None", which leaves the options alone.
- **What it changes:** the custom-game options. You can still adjust everything before pressing Next.

| Scenario | Setup |
|---|---|
| Crowded Galaxy | 6 empires, small galaxy |
| Lonely Giants | 2 empires, huge galaxy, rich homeworlds |
| Armada | 4 empires, medium galaxy, 6 starting fighters, armed colony ships |
| Spiral War | 6 empires, large two-armed spiral galaxy |
| Twin Empires | 2 empires, large twin galaxy |
| Pirate Frontier | 4 empires, medium galaxy; switches on Pirate Enclaves, Anomalies and Planet Traits |

- **Reset fields:** every scenario first resets the galaxy shape and the starting fighters and armed colony ships to defaults, so scenarios don't stack.
- **Note:** Pirate Frontier changes the Expansion rule defaults, which are saved in the config like any rule change.

## Not done

- No scripted starting positions, events or victory conditions. Those would need a scenario file format.
