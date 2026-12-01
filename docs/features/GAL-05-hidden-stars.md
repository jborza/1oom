# GAL-05 — Hidden star systems

**Status:** done (v1). Checked on screen with tests/tools/ui_shot.sh.
**Decision:** revealed by scanner tech (quick-decisions.md).

![Galaxy map without and with hidden stars](img/GAL-05-hidden-stars.png)

## Spec (as built)

- **Rule:** Rules → Expansion (new games) → More → More → More → "Hidden Stars" (`rules_hidden`, third rules byte, bit 7). The third Expansion page was full, so a fourth page now holds Exclusive Research and Hidden Stars.
- **Dark stars:** about 1 in 10 stars, never homeworlds or Orion. They are chosen by a hash of the galaxy seed and star index, so nothing is saved and the rest of the galaxy is unchanged.
- **Revealed:** a dark star is hidden from an empire until any of these happens:
  - one of its colonies owns the star or it explores the star;
  - its scanner coverage reaches the star (colonies, ships);
  - its scanners reach range 7 (Improved Space Scanner or better), which reveals every dark star.
- **Hidden means:**
  - **Classic UI:** not drawn on the starmap or galaxy map, and not clickable (so no fleet can be sent there).
  - **Cmdline UI:** left out of `v` and `state`.
  - **AI:** neither scouts nor colony ships target dark stars hidden from their empire.

## Testing

- **Fresh game (seed 7, 108 stars):** 96 stars visible to player 1 at the start.
- **ASAN:** a 150-turn AI game with the rule on ran clean.
- **Vanilla:** 22/22 saves identical with the rule off.

## Not done

- Fleets already flying to a star that becomes hidden are not affected; this can't happen, because stars only ever get revealed.
- Hidden stars still count for galaxy size, the Orion search and events.
