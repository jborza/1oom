# UI-01 — Improved galaxy map

**Status:** done (v1). Checked on screen with tests/tools/ui_shot.sh.

![Supply labels](img/UI-01-supply-labels.png)

## Spec (as built)

- **Where:** the starmap label modes, cycled with **Alt+O** (UI Options → "extra" must be on, as for all label modes). Vanilla 1oom already has Name, Population, Distance, Environment and Special; PLN-01 added Traits.
- **New modes:**
  - **Production:** your planets show their production after maintenance ("43 BC").
  - **Defense:** owned planets you can see show missile bases and planetary shield ("12 bases S10").
  - **Supply:** every star not yours shows "supply" or "no supply" for your empire (ECO-04). The mode is skipped in games without the Supply Lines rule.
- **Fallback:** stars a mode has nothing for show their name as usual.

## Not done

- No colored overlays or territory shading; labels only.
- No filtering of which stars are drawn.
