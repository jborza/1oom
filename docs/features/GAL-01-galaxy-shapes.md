# GAL-01 — Galaxy shapes

**Status:** done (classic menu items not yet checked on screen; preview not built)
**Decision:** all 8 shapes in the first version.

## 1. How it worked before

`game_generate_planets` (`src/game/game_new.c`) places one star per cell of a W×H grid (cells 28×32 map units) with random jitter and minimum spacing. Homeworlds are then picked with a minimum distance of 80; failures regenerate the whole galaxy.

## 3. Spec (as built)

- **Shapes:** Classic, Elliptical, Spiral, Ring, Clusters, Irregular, Barred Spiral, Twin Galaxies.
- **Classic** runs the original grid code unchanged, so classic galaxies are byte-identical to vanilla.
- **Other shapes:** rejection sampling inside the same bounding box as the classic grid, using a per-shape density map. The star count is the same as the classic galaxy size, and the minimum spacing is 11 units (vanilla allows 10). Clusters and Irregular place 4–6 or 3 random blobs.
- **Parameters:** spiral arms 2–4 (default 2); shape strength 25–100 % (default 75). Strength blends the shape toward an even spread.
- **Determinism:** all randomness comes from the galaxy seed, and the math avoids libm (custom sqrt, atan2 and bell curve using only + − × ÷), so a seed gives the same galaxy on every platform.
- **Playability check:** every star must be reachable from every other in hops of ≤ 6 parsecs (mid-game fuel range). Up to 30 tries; every 6 failures the strength is loosened by 15 %; if all fail, it falls back to the classic grid. Homeworld spacing reuses the existing check.
- **Where to set it:** Main menu → Game → Custom Game → Galaxy → Shape, Spiral arms, Shape strength % (config `custom_game_galaxy_shape*`). Command line: `-galaxyshape 0..7`, `-shapearms`, `-shapestrength`.

![shapes](img/GAL-01-shapes.png)

Top: Elliptical, Spiral (3 arms), Ring, Clusters. Bottom: Irregular, Barred, Twin, Spiral at 100 %. Huge galaxy; homeworlds red. Drawn with `tests/tools/starmap.py`.

## Tests

- Classic: 22 vanilla saves byte-identical.
- Same seed + options → identical galaxy.
- 150-turn all-AI games on every shape × 2 seeds (huge): AI empires settle 72–95 of 108 stars; no crashes.

## 4. Not built yet

- **Generate Preview / seed browser** on the new-game screen (UI work; needs on-screen checking).
- The standard New Game screen still makes classic galaxies; shapes are set through Custom Game.
