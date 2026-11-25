# CBT-02 — Battle speed controls

**Status:** done (not yet watched on screen)
**Wishlist:** Faster combat animations.

## 1. How it worked before

The classic battle screen waits fixed times between animation steps (`ui/classic/uibattle.c`: 1 tick per beam/missile/explosion step, 1/3 tick for some, 1 s for one pause). The only control was "UI Delay Enabled", which removes all UI delays everywhere.

## 3. Spec (as built)

- Options → UI Options → Misc → **Battle Speed** 1–4 (config `ui_battle_speed`, default 1). The battle-screen animation delays are divided by it; 1 is exactly the old timing.
- Clicking still skips an animation, as before.
- Only the classic UI has animations; the command-line UI is unaffected.
