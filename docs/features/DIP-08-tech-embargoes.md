# DIP-08 — Technology embargoes (and DIP-07 joint wars)

**Status:** DIP-08 done (v1), checked on screen with tests/tools/ui_shot.sh. DIP-07 is vanilla.
**Decision:** joint wars and tech embargoes were added to the wishlist (quick-decisions.md). Numbers are ⚑ defaults.

![Treaty menu with Tech Embargo](img/DIP-08-embargo.png)

## DIP-07 joint wars

- **In vanilla:** the audience treaty menu has "Declaration of War on Another Race", which asks an AI to declare war on a third empire. AI allies already join each other's wars (`game_ai_classic_turn_diplo_p1`).
- **Nothing added.**

## DIP-08 spec (as built)

- **Rule:** Rules → Expansion (new games) → More → "Tech Embargoes" (`rules_embargo`, second rules byte, bit 5).
- **Asking (humans):** in an audience, Propose Treaty → "Tech Embargo on Another Race", then pick the race.
  - The option takes the "Peace Treaty" slot, which only applies at war; the embargo only applies outside war. So the menu keeps its six lines.
  - **The AI agrees if:** it likes you at least 20 points more than the target, is not at war with you, and is not allied to the target. Otherwise it refuses, and asking annoys it a little.
- **Keeping it:** each empire holds at most one embargo: target and requester, packed into its last free padding byte.
  - Each turn the embargo is dropped once the holder likes the target as much as the requester, goes to war with the requester, allies with the target, or either one dies.
- **Effect:** the holder and the target trade no technology.
  - **Between AIs:** no AI-to-AI tech swaps; they may form a trade agreement instead.
  - **AI offers to a human:** none.
  - **Human in audience:** "Exchange Technology" is unavailable.
- **AI:** each turn an AI at war asks its AI allies to embargo its enemy.
- **Testing aid:** `-simturns` appends `embargo <target>` to `Sim: traits`.

## Findings

- **Seeds 100–104, 150 turns:** AIs formed embargoes in the games that had wars (up to 5 of 6 empires holding one).
- **Blocked swaps:** a temporary log counted 12 and 1 blocked AI-AI tech swaps in those games.

## Testing

- **On screen:** treaty menu, race choice and reply (the AI refused: it did not like the requester enough).
- **ASAN:** a 150-turn game with the rule on ran clean.
- **Vanilla:** 22/22 saves identical with the rule off.

## Not done

- No embargo requests from AIs to the human.
- Embargoes do not cover tech stolen by spies.
