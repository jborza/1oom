# ECO-02 — Production presets

**Status:** done (checked on screen)
**Wishlist:** reusable production configurations.

## 3. Spec (as built)

- Three slider presets, stored in the config (`slider_preset1..3`) because they are a player preference, not game state. Each is one number: SHIP, DEF, IND, ECO in 7 bits each, TECH = the remainder to 100, bit 30 = "set".
- **Classic UI**, starmap with an own planet selected: **Ctrl+1/2/3** saves its sliders as a preset; **Alt+1/2/3** applies one. Applying clears slider locks and switches off the planet's governor (ECO-01), which would otherwise overwrite the sliders next turn.
- **Command-line UI:** `preset save N`, `preset N`.

## Tests

- On screen: preset SHIP 50 / ECO 30 / TECH 20 applied to Sol shows IND none, ECO 30 % (WASTE), TECH 9 RP, 2 scouts in production.
- Command line: save → change slider → apply restores it; the config file holds the value.
- 22 vanilla saves byte-identical.
