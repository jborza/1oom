# DIP-04 — Peace terms

**Status:** done (v1).
**Decision:** cede planets, tech transfer, ceasefire period; no reparations (quick-decisions.md).

## Already in vanilla

- **Tech transfer:** when an AI hesitates over peace, it names a tech that would make it accept ("If you also offer us … tech we would accept").
- **Ceasefire period:** every peace starts an 8–13 turn ceasefire (`game_diplo_stop_war`).

## Added: ceding planets

- **Rule:** Rules → Expansion (new games) → More → More → "Peace Terms" (`rules_peace_terms`, second rules byte, bit 7).
- **Third rules page:** the second Expansion page was full; Challenge moved there too.
- **Flow:** in an audience at war, Propose Treaty → Peace Treaty. If the AI still refuses after any tech or BC sweetener, it asks "Would a planet buy peace?" and lists up to four of your colonies nearest to its territory (never your homeworld). Ceding one makes peace at once, with the usual ceasefire.
- **Hand-over:** the planet keeps its population, factories and bases. Unrest, transports, ship building and governor/focus settings are reset. Your record of the star shows the new owner at once.
- **Memory:** the receiver remembers the gift (+20 before personality weighting, DIP-05).

## Testing

- **Scripted cmdline game** (with a temporary test command that started a war, removed afterwards):
  - the Meklars refused peace, then listed 4 colonies;
  - ceding Centauri made peace (treaty "No Treaty") and moved the planet to them.
- **Vanilla:** 22/22 saves identical with the rule off.
- **Classic UI:** uses the same audience list as the vanilla menus; not checked on screen.

## Not done

- AIs never offer or demand planets themselves.
