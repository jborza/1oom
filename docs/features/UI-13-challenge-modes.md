# UI-13 — Challenge modes

**Status:** done (v1).
**Decision:** built-in list only (quick-decisions.md). The challenges are ⚑ defaults.

## Spec (as built)

- **Setting:** Rules → Expansion (new games) → More → "Challenge" (`rules_challenge`, 0–3). It is stored in the game in a former padding byte of the events block, so the game keeps its challenge.

| Challenge | Effect on human players |
|---|---|
| None | vanilla |
| Lone Wolf | no AI signs a non-aggression pact, alliance or trade agreement with you. Audience offers are refused, and AI-initiated ones never take effect. Peace treaties still work. |
| Poor Start | your homeworld starts with half its factories |
| Slow Science | your research costs 25 % more |

- **AIs:** unaffected.

## Testing

- **Poor Start:** the homeworld starts with 15 factories instead of 30.
- **Slow Science:** the first research choices cost 112 / 750 RP instead of 90 / 600.
- **Vanilla:** 22/22 saves identical with no challenge.
- **Lone Wolf:** not exercised in a game; checked only by reading the code. The treaty and trade setters and the AI's audience answers check the challenge.

## Not done

- No objectives (time limits, win conditions) and no Ironman mode.
