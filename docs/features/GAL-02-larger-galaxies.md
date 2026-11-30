# GAL-02 — Larger galaxies

**Status:** done (checked on screen)
**Decision:** ~200 stars max.

## 3. Spec (as built)

- New size **Gigantic**: a 16 × 12 grid = 192 stars (Huge is 12 × 9 = 108). `PLANETS_MAX` is now 192. It works with every galaxy shape (GAL-01).
- **Where:** Custom Game → Galaxy → Size, or `-new 642:…` (galaxy size digit 4). The standard New Game screen keeps MOO1's four sizes.
- **Saves:** per-star tables were already saved using the actual star count, so the format doesn't change and classic saves are byte-identical.
- **Planet names:** MOO1 picks from the first 108 of its 110 names, and that range is kept (so vanilla galaxies keep their names). Stars beyond 108 reuse names with a " B" suffix ("Galos B").
- **Graphics:** the galaxy-size-specific sprites (galaxy map background, small nebulae) exist only for four sizes; Gigantic uses Huge's.
- **Fixes needed for > 127 stars:** the tech-message field that holds a planet index (`newtech.v06`) was 8-bit; it's now 16-bit (it is never saved). Its Orion marker was `PLANETS_MAX` and is now the fixed value 1000.
- **Side fix:** the Death Ray found at Orion was reported as found at planet 107 (an original MOO1 quirk); it now names Orion.
- **MOO1.3 export** (`1oom_saveconv`) refuses galaxies with more than 108 stars.

![Gigantic galaxy](img/GAL-02-gigantic.png)

## Tests

- 22 vanilla saves byte-identical with the new limit.
- All-AI Gigantic game under AddressSanitizer: 225 years until a council win, no errors; 192 unique names.
- Classic starmap and galaxy map checked on screen.

## 4. Known cosmetic issue

- On the galaxy map, the green bracket marking the starmap view can extend slightly below the frame when the view is at the bottom edge.
