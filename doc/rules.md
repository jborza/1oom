# Rules screen reference

This describes every setting in the classic interface's Options > Rules screen,
using the screen's labels and order. Boolean fixes describe what happens when
turned on; turning one off retains the corresponding original behavior. Defaults
below are the values compiled into this version, before configuration, presets,
or PBX patches change them. See [list_pbxnum.txt](list_pbxnum.txt) for more
underlying settings and details.

## AI Behavior

- **Transport Range Fix** (`ai_trans_range_fix`, default off): The AI checks
  fuel range when selecting enemy planets for invasion transports. Without it,
  it can select out-of-range targets.
- **Doom Stack Fix** (`doom_stack_fix`, default off): Uses wider arithmetic to
  calculate surviving ships in automatically resolved AI-versus-AI battles.
  The original calculation can overflow and produce fleets of 32,000 ships.
- **First Tech Cost Fix** (`ai_first_tech_cost_fix`, default off): Calculates
  the AI's initial research project in each field with the normal research-cost
  formula. The original initial cost is substantially higher.

## Difficulty Modifiers

- **AI Fleet Cheating Fix** (`ai_fleet_cheating_fix`, default off): Prevents
  the AI's ship spending slider from growing beyond 100% due to its treatment
  of excessive missile bases.
- **Tech Cost Multiplier** (default 100, range 50–400): Percentage applied to
  research project costs for everyone. 200 doubles the cost; 50 halves it.
- **AI Tech Cost Multiplier** (default 100, range 50–100): Additional
  percentage applied to AI research costs.
- **Human Tech Cost Multiplier** (default 100, range 100–400): Additional
  percentage applied to human research costs.

The global and applicable player-specific multipliers are applied in sequence,
with integer rounding, in addition to the normal race and difficulty modifiers.

## Fleet Behavior

- **Monster Rest Attack** (`monster_rest_att`, default off): Allows fleets to
  attack a space crystal or amoeba that is resting at a planet. Normally it can
  only be attacked on the turn it arrives.
- **Retreat Redirection Fix** (`retreat_redir_fix`, default off): Prevents a
  retreating fleet from being redirected back to the battle planet, unless
  Hyperspace Communications is available.
- **Stargate Redirection Fix** (`stargate_redir_fix`, default off): Recalculates
  Star Gate travel when a fleet is redirected. Otherwise a fleet sent through a
  gate can retain one-turn travel to another destination, and a redirected fleet
  may fail to use a valid gate route.
- **Transport Redirection Fix** (`trans_redir_fix`, default off): Prevents
  transports from being redirected to unexplored planets or destinations that
  require reserve fuel or a colony technology the sender lacks.

## Orbital Bombardment

- **Bio Damage Fix** (`orbital_bio_fix`, default off): Prevents biological
  weapons from reducing a planet's maximum population without bombardment orders.
- **Allow Weapon 4** (`orbital_weap_4`, default off): Allows weapons in a ship
  design's fourth slot to participate in orbital bombardment.
- **Computer Bonus Fix** (`orbital_comp_fix`, default off): Uses the battle
  computers of ships actually present in orbit when calculating bombardment,
  instead of granting the best computer from any of the empire's ship designs.

## Planetary Development

- **Factory Cost Fix** (`factory_cost_fix`, default off): Corrects factory and
  refit costs after researching Improved Robotic Controls. It also removes
  refit costs for Meklars.
- **Hidden Child Labor Fix** (`hidden_child_labor_fix`, default off): Uses
  pre-growth production for ship, defense and industry spending, as already
  happens for technology spending. Otherwise population growth can increase
  production for those categories during the same turn.
- **Leaving Transport Fix** (`leaving_trans_fix`, default off): Population
  scheduled to leave on transports does not contribute to production that turn.
- **Soil Rounding Fix** (`soil_rounding_fix`, default off): Corrects rounding
  of soil enrichment population capacity to the next multiple of five; the
  original calculation often adds an extra five.
- **Waste Calc Fix** (`waste_calc_fix`, default off): Removes an erroneous
  second waste calculation. Without the fix, this can eliminate Silicoid waste
  and affects other races when ecology spending is below cleanup requirements.
- **Colonized Factories Fix** (`colonized_factories_fix`, default off): Resets
  the robotic-controls factor and outstanding refit cost when a new colony is
  founded, including on a planet with factories left by a former owner.

## Slider Behavior

- **Cond Switch To Ind Fix** (`cond_switch_to_ind_fix`, default off): When
  deciding where to move completed ecology spending, considers the factories
  needed at maximum population rather than only current population. This can
  direct spending to industry instead of research.
- **Eco Done Fix** (`slider_eco_done_fix`, default off): Keeps ecology spending
  active after soil or atmosphere improvement finishes if the colony can still
  terraform.
- **Newtech Adjust Fix** (`newtech_adjust_fix`, default off): Avoids resetting
  the ecology slider when using the 25/50/75% new-technology allocation dialog.
- **Waste Adjust Fix** (`waste_adjust_fix`, default off): Partially fixes
  automatic cleanup-slider adjustment that can make slider allocations exceed
  100%. Integer-division effects are still possible.

## Space Battle

- **No Tohit Accumulation** (`bt_no_tohit_acc`, default off): Prevents a
  weapon's accuracy bonus from carrying over to subsequent weapon slots when
  firing.
- **Precap Tohit** (`bt_precap_tohit`, default off): Applies the weapon's hit
  bonus before the 95% defense cap, making high defense more effective against
  high-accuracy missiles.
- **Wait No Reload** (`bt_wait_no_reload`, default off): Prevents ship specials
  from reloading and automatic repair from triggering again when a ship resumes
  its turn after Wait.

## Other

- **Deterministic RNG** (`deterministic`, default off): Keeps random outcomes
  reproducible for the same game state and inputs. When off, idle time also
  advances the random number generator, so reloading and waiting can change
  outcomes.
- **Fix Other Bugs** (default off; restart required): Applies a group of fixes:
  restricts two Silicoid planetology technologies, requires at least 30 factories
  for industrial accidents, expands the ship-design weapon list to 64 entries,
  delivers promised AI bounties, updates technology and visibility after
  audiences, disables the load-time ecology/visibility readjustment, fixes
  Combat Transporters, removes automatic ecology spending slack, and preserves
  superior alien terraforming when soil enrichment finishes. See
  [list_pbxnum.txt](list_pbxnum.txt) for the corresponding detailed settings.
- **Starting Ships Fix** (default off; restart required): Changes the stored
  engine counts and costs of the five starting ship designs (scout, fighter,
  destroyer, bomber and colony ship). It does not change the starting fleet's
  ship counts.
