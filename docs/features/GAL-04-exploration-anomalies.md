# GAL-04 — Exploration anomalies

**Status:** done (checked on screen)
**Decision:** discoveries show a popup with 2 options (exploit now vs. investigate for a bigger reward).

## 3. Spec (as built, ⚑ defaults)

- **Rule:** Rules → Expansion (new games) → "Anomalies" (`rules_anomalies`, game rules byte bit 6).
- **Placement:** about 1 in 12 stars (not homeworlds or Orion), rolled after the galaxy is built from its own random stream, so the galaxy itself is unchanged. Stored in a spare planet byte.
- **Discovery:** the first empire whose *ships* (not scanners) explore the star gets one choice, then the anomaly is gone. Value v = 50 + year / 2.

| Anomaly | Yes | No (study) |
|---|---|---|
| Derelict warship | +v BC to the reserve | +2v RP to a random research field |
| Ancient probe | star charts: every star within 6 parsecs becomes explored | +2v RP |
| Abandoned station | +v BC | +2v RP |

- **UI:** a new `ui_anomaly` call. The classic UI uses the standard yes/no dialog, shown over the explore screen; the command line asks yes/no.
- **AI:** always studies.

![Anomaly dialog](img/GAL-04-anomaly.png)

## Tests

- All-AI, 200 turns, under AddressSanitizer: all 6 generated anomalies claimed; no errors.
- Command line and classic UI: a scout sent to an anomaly gets the question on arrival; answering is logged (`Anomaly: player … -> take/study`).
- Rule off: 22 vanilla saves byte-identical.

## Notes

- Harness lesson: a fleet needs several turns to arrive; end turns until the explore screen appears.
