# TEC-02 — Exclusive research choices

**Status:** done (v1).
**Decision:** paired techs: researching one removes the other, which can still be stolen or traded (quick-decisions.md).

## Spec (as built)

- **Rule:** Rules → Expansion (new games) → More → More → "Exclusive Research" (`rules_exclusive`, third rules byte, bit 6).
- **Pairs:** 1oom already gives every empire its own research list, with up to three techs per tier and field. With the rule, the first two techs of each tier are a pair. Once you have one, the other is no longer offered as a research choice. The third tech of a tier is unaffected.
- **Trade and espionage:** the locked tech can still be gained by trade, espionage or as a gift. No new tech data is needed, so pairs differ between games and empires, just like vanilla research lists.
- **AI:** chooses from the same reduced list automatically.

## Findings

- **Paired runs:** 48 seeds, 150 turns, classic AI. Total tech level was 1.1 % lower and production 3 % lower.
- **Why so small:** field levels follow the highest tech reached, not how many techs an empire has. Each lost tech mostly costs its specific item, such as a weapon or a special.

## Testing

- **ASAN:** a 150-turn game with the rule on ran clean.
- **Vanilla:** 22/22 saves identical with the rule off.

## Not done

- The research screen doesn't say which tech a choice will lock out.
