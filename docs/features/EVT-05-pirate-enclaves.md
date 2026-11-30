# EVT-05 — Pirate enclaves

**Status:** done (v1: auto-resolved fights, no battle screen; human messages not yet seen in a played game)
**Decision:** pirate bases in empty systems that raid nearby colonies and transports; destroying a base gives loot/tech.

## 1. How it worked before

MOO1 has no third-party factions except monsters (Crystal, Amoeba, Guardian), and its one pirate event steals trade income.

## 3. Spec (as built)

- **Rule:** Rules → Planetary Development → "Pirate Enclaves (new games)" (`rules_pirates`, game rules byte bit 2).
- **Base:** a strength value 1–250 on an unowned star (the last spare byte of the planet record). It blocks colonizing that star; AI colony ships ignore it.
- **Spawning (⚑):** from year 30, a 1-in-25 chance each turn while there are at most players/2 bases. It picks an unowned, fleet-free star 3–7 parsecs from the nearest colony. Starting strength is 20 + year/4. All humans get a message.
- **Growth:** +1 strength per turn.
- **Raids (⚑):** each turn a base hits the nearest colony within 4 parsecs and destroys strength/25 + 1 factories; the owner gets a message. *Transports are not raided yet.*
- **Fights (⚑):** after normal battles, every player with armed ships orbiting a base fights it automatically. Power = armed ships × hull weight (1/5/25/125).
  - **Power ≥ strength:** the base is destroyed. The attacker loses strength × 50 / power % of the armed ships there and gains strength × 5 BC. Humans also get one Artifacts-style tech roll.
  - **Otherwise:** the attacking ships are lost, and the base loses power/2 strength.
- **AI:** if an AI has armed ships at a colony with ≥ 1.5 × a reachable base's strength, it sends them.
- **UI:** the classic planet panel shows "Pirates"; the command-line planet view shows `PIRATE BASE (strength N)`.

## Tests

- All-AI, 250 turns × 3 seeds: 1–6 bases per game, all but the last destroyed by AI fleets; clean under AddressSanitizer.
- Rule off: 22 vanilla saves byte-identical.

## 4. Not built yet

- Raiding transports; a real battle screen against a base; showing bases on uninhabitable stars in the classic panel (that panel path only handles habitable planets).
