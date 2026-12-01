# ECO-03 — Empire-wide policies

**Status:** done (v1). Checked on screen with tests/tools/ui_shot.sh.
**Decision:** none was asked; everything below is a ⚑ default, open for review.

![Policy dialog](img/ECO-03-policy.png)

## Spec (as built)

- **Rule:** Rules → Expansion (new games) → More → "Empire Policies" (`rules_policies`). It is stored in a second rules byte in the save, which used to be padding.
- **Rules pages:** the Expansion page was full, so "More" opens a second page. AI Personalities moved there.
- **Policies:** each empire has one policy at a time. Bonuses add to the planet-focus bonus (PLN-02) on every planet the empire owns.

  | Policy | Effect |
  |---|---|
  | Balanced (default) | none (vanilla) |
  | War Economy | ships +20 %, research −10 % |
  | Research Drive | research +15 %, ships and defense −10 % |
  | Industrial Drive | industry +25 %, defense −10 % |
  | Fortress | defense +30 %, ships −10 % |
  | Growth | ecology +25 %, defense −10 % |

- **Lock:** after a change, the policy is locked for 10 years.
- **Classic UI:** Alt+E on the starmap.
  - Each press offers the next policy; Yes adopts it.
  - While the policy is locked, the dialog shows it and the years left.
- **Cmdline UI:** `policy` shows the current policy; `policy N` sets it.
- **AI:** the objective picks the peacetime policy:
  - **Militarist:** War Economy.
  - **Technologist and Diplomat:** Research Drive.
  - **Industrialist:** Industrial Drive until year 80, then Research Drive (factories are mostly built by then).
  - **Others:** Growth.

  At war, Pacifistic and Honorable AIs switch to Fortress and the rest to War Economy.
- **Save:** `policy` and `policy_lock` use 2 of the 4 padding bytes in each empire record. Old saves read as Balanced.

## Findings

Paired runs: the same 48 seeds with the rule off and on, 150 turns, all six players on the classic AI. The table shows the mean change per empire for the first version, where Industrial Drive and Growth carried research and industry penalties.

| AI objective | Production | Tech levels | Ships |
|---|---|---|---|
| Technologist (Research Drive) | +872 | +11.6 | +256 |
| Diplomat (Research Drive) | +245 | +4.5 | +28 |
| Militarist (War Economy) | −334 | −10.2 | +345 |
| Industrialist (Industrial Drive) | −269 | −3.6 | −126 |
| Ecologist (Growth) | −306 | −1.9 | −158 |

- **Rebalance:** in that version Industrial Drive and Growth were net losses. The industry bonus only matters while factories are being built, but the research or industry penalty lasted all game. As built, both put their penalty on defense instead.
- **After the rebalance:**
  - Research Drive still wins: Technologists +6.9 tech.
  - War Economy still trades tech for ships: Militarists −8 tech, +429 ships.
  - Galaxy totals stay within ±4 % of the rule off.
- **Noise:** per-objective production numbers move by several hundred between runs, because when one empire gets stronger its neighbours lose.

## Fixed along the way

- **Starmap dialogs:** a second yes/no dialog from the starmap drew only its buttons and stopped responding to input. This affected the SHP-02 refit dialog too.
- **Cause:** vanilla always leaves the starmap screen after a dialog; the shared Alt-key handler did not.
- **Fix:** it now sets `reenter`, and every starmap mode rebuilds its screen.

## Not done

- No permanent on-screen display of the current policy; Alt+E or `policy` shows it.
- No new policy-specific events or diplomacy reactions.
