# What this fork adds to 1oom

A player's and developer's guide to everything built on top of vanilla 1oom (Master of Orion 1) between 2026-11-24 and 2026-12-03. For each feature it says what it does in play, how to switch it on, which keys and commands it uses, how the AI treats it, and what it does not do.

- **Plan and status of every wishlist item:** [roadmap.md](roadmap.md)
- **Full specs, measurements and test notes for each feature:** [features/](features/)
- **Why things were decided as they were:** [decisions/quick-decisions.md](decisions/quick-decisions.md), [ADR-0001](decisions/0001-rulesets-and-saves.md)
- **Every original Rules-screen setting:** [../doc/rules.md](../doc/rules.md)

Contents: [1. Turning features on](#1-turning-features-on) · [2. Rule reference](#2-rule-reference) · [3. Galaxy and planets](#3-galaxy-and-planets) · [4. Economy](#4-economy) · [5. Ships and combat](#5-ships-and-combat) · [6. Technology](#6-technology) · [7. Events and threats](#7-events-and-threats) · [8. Diplomacy and espionage](#8-diplomacy-and-espionage) · [9. The AI](#9-the-ai) · [10. Screens and quality of life](#10-screens-and-quality-of-life) · [11. New game setup](#11-new-game-setup) · [12. Keys and commands](#12-keys-and-commands) · [13. Saves and compatibility](#13-saves-and-compatibility) · [14. Developer tools](#14-developer-tools) · [15. Limits and open items](#15-limits-and-open-items)

---

## 1. Turning features on

### The rules are per game

Almost every gameplay change is a **rule** that you choose before you start a new game. When the game is created the rule is copied into it and saved with it, so a game keeps the rules it started with, and each save of it knows which rules it uses.

- **Where:** main menu → **Rules** → **Expansion (new games)**. It has four pages; the **More** button on each page opens the next. (**Back** goes back one page.)
- **What the screen does:** it changes the *defaults for the next new game*. It does not change a game you are already playing, and it does not change a loaded save.
- **Old saves stay vanilla.** A save made before a rule existed has that rule off, and nothing in this fork turns it on afterwards. Several rules set things up when the galaxy is made (planet traits, anomalies, vaults, hidden stars, pirate bases), and cannot be added to a running game. To play with the features, **start a new game** after switching them on.
- **With every rule off, the game is vanilla.** 22 reference saves (4 galaxy sizes × 3 seeds, at start and after 20 turns) come out byte-identical to the master build. That check was repeated after every feature.
- **List items cycle.** In the Rules and Options screens, a click on a list-type item (Challenge, Difficulty, Size, Shape...) moves to the next value, and after the last one it **wraps back to the first**. To step back instead, with the pointer over the item press `-` or `Esc`, or press Shift + the item's hotkey (Shift+C for Challenge, no mouse needed). The mouse wheel works too if you have one. `Alt` jumps to the first or last value.

### The four pages

| Page | Items |
|---|---|
| **1** | Planet Traits · Ship Retrofit · Pirate Enclaves · Planet Focus · More Events · Improved AI · Fair AI · Anomalies |
| **2** | AI Personalities · Empire Policies · Diplomatic Memory · Spy Networks · Supply Lines · Planetary Projects · Tech Embargoes · Racial Events |
| **3** | Challenge · Peace Terms · Racial Ships · Rogue Machines · Precursor Vaults · Space Leviathans · Fleet Commanders · Advanced Research |
| **4** | Exclusive Research · Hidden Stars · Extra Weapons · Ten Designs |

### Turning them all on at once

Click through the four pages, or close the game and edit `~/.config/1oom/1oom_config_game_classic_sdl2.txt` (the game rewrites that file when it quits). The keys are `game.rules_<name>`, listed in section 2. For example, to enable the rules of pages 3 and 4:

```bash
sed -i -E 's/^(game\.rules_(peace_terms|racial_ships|machines|vaults|leviathans|commanders|advanced|exclusive|hidden|weapons|ten_designs)) = false/\1 = true/' ~/.config/1oom/1oom_config_game_classic_sdl2.txt
```

### Things that need no rule

These are always available and never change how a game plays: the statistics graphs, the turn log, the battle log, achievements, research costs on the research screen, slider presets, the autosave menu, game presets, scenarios, battle speed, the extra galaxy shapes and the Gigantic size (both chosen in Custom Game), and the `state` command.

### Two things to know before you start

- **Challenge** (page 3) is a setting with four values: None, Lone Wolf, Poor Start, Slow Science. It stays at whatever you last chose, in the config file, for every new game. If your games feel too hard, check that it says *None*.
- **Fair AI** (page 1) removes the AI's production, research and cost bonuses, so the AI is easier at the higher difficulty levels. Turn it off if you want the usual difficulty.

---

## 2. Rule reference

One line per rule. "Config key" is the name in the config file, written `game.<key>`.

| Rule (menu label) | Page | Config key | In one sentence |
|---|---|---|---|
| Planet Traits | 1 | `rules_planet_traits` | Thirteen planet traits (volcanic, ruins, dense rings...) and three unique star systems. → [3.2](#32-planet-traits-and-unique-systems) |
| Ship Retrofit | 1 | `rules_retrofit` | Convert old ships to a newer design of the same hull at a colony. → [5.2](#52-ship-retrofit) |
| Pirate Enclaves | 1 | `rules_pirates` | Pirate bases appear, raid colonies, and pay out when destroyed. → [7.1](#71-pirate-enclaves) |
| Planet Focus | 1 | `rules_specialization` | Give each planet an Industrial, Military, Research or Growth focus. → [3.3](#33-planet-focus) |
| More Events | 1 | `rules_more_events` | Six extra random events that can repeat. → [7.5](#75-more-random-events) |
| Improved AI | 1 | `rules_ai_improved` | Smarter AI: concentrates fleets, plans invasions, designs better ships, reacts to threats. → [9.1](#91-improved-ai) |
| Fair AI | 1 | `rules_fair_ai` | AI loses its production, research and cost bonuses. → [9.2](#92-fair-ai) |
| Anomalies | 1 | `rules_anomalies` | Derelicts, probes and stations at about 1 star in 12, with a yes/no choice. → [3.4](#34-exploration-anomalies) |
| AI Personalities | 2 | `rules_ai_personality` | The AI's personality and objective change how it attacks, declares war and spends. → [9.3](#93-ai-personalities) |
| Empire Policies | 2 | `rules_policies` | One empire-wide policy at a time (War Economy, Research Drive...). → [4.3](#43-empire-policies) |
| Diplomatic Memory | 2 | `rules_dipmemory` | AIs remember what you did and hold grudges or gratitude. → [8.1](#81-diplomatic-memory) |
| Spy Networks | 2 | `rules_spynet` | Spy networks build up per empire; you can watch one rival. → [8.4](#84-spy-networks-and-counterintelligence) |
| Supply Lines | 2 | `rules_supply` | Ships far from your colonies fight at −1. → [4.4](#44-supply-lines) |
| Planetary Projects | 2 | `rules_projects` | Buy one tech-unlocked project per planet for a bonus there. → [4.5](#45-planetary-projects) |
| Tech Embargoes | 2 | `rules_embargo` | Get an AI to stop trading technology with a third empire. → [8.3](#83-tech-embargoes) |
| Racial Events | 2 | `rules_racial_events` | One special event for each race. → [7.6](#76-racial-events) |
| Challenge | 3 | `rules_challenge` | None / Lone Wolf / Poor Start / Slow Science. → [11.3](#113-challenge-modes) |
| Peace Terms | 3 | `rules_peace_terms` | Cede a planet to an AI to buy peace. → [8.2](#82-peace-terms) |
| Racial Ships | 3 | `rules_racial_ships` | A combat trait for each race that has no original one. → [5.3](#53-racial-ship-traits) |
| Rogue Machines | 3 | `rules_machines` | A machine civilization wakes in 2399 and spreads hives. → [7.3](#73-rogue-machines) |
| Precursor Vaults | 3 | `rules_vaults` | Guarded vaults with lost knowledge and a rare tech. → [7.4](#74-precursor-vaults) |
| Space Leviathans | 3 | `rules_leviathans` | Roaming monsters from 2349. → [7.2](#72-space-leviathans) |
| Fleet Commanders | 3 | `rules_commanders` | Commanders posted at stars: attack bonus, experience, death. → [5.4](#54-fleet-commanders) |
| Advanced Research | 3 | `rules_advanced` | Five tech synergies, and advanced levels past the vanilla future techs. → [6.1](#61-tech-synergies-and-advanced-research) |
| Exclusive Research | 4 | `rules_exclusive` | The first two techs of each tier lock each other out. → [6.2](#62-exclusive-research) |
| Hidden Stars | 4 | `rules_hidden` | About 1 star in 10 is dark until you find it. → [3.5](#35-hidden-stars) |
| Extra Weapons | 4 | `rules_weapons` | Five heavy weapon variants. → [5.5](#55-extra-weapons) |
| Ten Designs | 4 | `rules_ten_designs` | Humans can keep 10 ship designs instead of 6. → [5.1](#51-ten-ship-designs) |

---

## 3. Galaxy and planets

### 3.1 Galaxy shapes and Gigantic size

![The eight shapes](features/img/GAL-01-shapes.png)

*Top: Elliptical, Spiral (3 arms), Ring, Clusters. Bottom: Irregular, Barred, Twin, Spiral at 100 % strength.*

**Shapes (GAL-01).** Eight shapes: Classic, Elliptical, Spiral, Ring, Clusters, Irregular, Barred Spiral and Twin Galaxies.
- **Classic** is the original generator unchanged, so classic galaxies are identical to vanilla.
- **The others** place the same number of stars as the chosen size inside the same area, using a density map for the shape, with a minimum spacing of 11 units (vanilla uses 10).
- **Two extra settings:** *spiral arms* (2–4, default 2) and *shape strength* (25–100 %, default 75), which blends the shape toward an even spread.
- **Always playable:** after generation, every star must be reachable from every other in hops of at most 6 parsecs. If not, the generator retries (up to 30 times, loosening the strength by 15 % after every 6 failures) and finally falls back to the classic layout.
- **Same seed, same galaxy** on every platform. The shape math avoids the C math library on purpose.
- **Where:** main menu → Game → Custom Game → Galaxy → Shape, Spiral arms, Shape strength %. Command line: `-galaxyshape 0..7`, `-shapearms`, `-shapestrength`. The standard New Game screen still makes classic galaxies.

**Gigantic (GAL-02).** A fifth galaxy size with 192 stars (16 × 12 cells; Huge has 108). It works with every shape.
- **Where:** Custom Game → Galaxy → Size. The standard New Game screen keeps the four original sizes.
- **Names:** the original 108 star names keep their order; stars beyond 108 reuse them with a " B" suffix ("Galos B").
- **Graphics:** it uses the Huge map background (the game has art for only four sizes).
- **Fixes it needed:** the tech-message field that held a planet number was 8-bit and overflowed past 127, so it is now 16-bit. The Death Ray found at Orion was reported as found at planet 107; it now names Orion.
- **MOO1 1.3 export** refuses galaxies over 108 stars.

![Gigantic galaxy](features/img/GAL-02-gigantic.png)

### 3.2 Planet traits and unique systems

*Rule: **Planet Traits** (page 1). Specs: [PLN-01](features/PLN-01-planet-traits.md), [GAL-03](features/GAL-03-unique-systems.md).*

Vanilla describes a planet by type, growth and a single "special" (Rich, Poor, Artifacts...). With the rule on, about **12 % of habitable planets** also get one or two **traits**, which stack with the special. Traits are rolled after the whole vanilla galaxy is built, so the same seed gives the same galaxy with traits off. Homeworlds and Orion never get traits. Some pairs are never combined (Volcanic + Low gravity, Heavy + Low gravity, Temperate pocket + Toxic oceans, Unusual biosphere + Toxic oceans).

| Trait | Effect | Where it appears | Visible |
|---|---|---|---|
| Volcanic | industry +25 %, max population −10 % | Inferno, Toxic, Barren, Dead | always |
| Heavy gravity | industry +20 %, max population −20 %, invaders −10 ground force | any habitable, size 60+ | always |
| Low gravity | max population +20 %, industry −20 % | any habitable, size 50 or less | always |
| Mineral veins | factories cost 25 % less | Barren, Tundra, Dead, Desert | always |
| Unusual biosphere | research +50 % | Ocean, Jungle, Terran, Arid | always |
| Ancient ruins | the first human empire to colonize gets one free tech, then the trait is gone | Minimal to Ocean | after colonization |
| Magnetic anomaly | research +50 %, but the planet acts like a nebula: no ship shields in battle there, no planetary shield | any, more often near neutron or blue stars | always |
| Unstable geology | earthquakes hit it three times as often | Inferno and similar | after colonization |
| Toxic oceans | terraforming adds only half the population | Ocean, Toxic | after colonization |
| Temperate pocket | counts one growth level better until terraformed to it | Hostile types | always |
| Natural fortress | defenders +10 ground force, missile bases +25 % hit points | any habitable | always |
| Dense rings | all ships of the side attacking the planet's owner lose 1 point of battle priority (turn order) | planets with many rocks | always |
| Crystalline | industry +25 %, Silicoids +50 % | Barren, Radiated, Dead | always |

*"After colonization" means that once any empire colonizes the planet, every empire that has explored it sees the trait.* Traits can change in play: ruins are used up, Toxic oceans go away at Gaia, a Temperate pocket goes once terraforming reaches Normal, and a quake on Unstable geology can add Volcanic.

**Unique systems (GAL-03).** With traits on, each galaxy also gets 2 unique systems (3 on Large and bigger), at least 4 parsecs from every homeworld, on plain habitable planets:

| System | What it is |
|---|---|
| Garden world | Terran, Gaia, max population 110 |
| Treasure world | Barren, Hostile, Ultra Rich, Crystalline, max population 50 |
| Ancient capital | Jungle, Normal, Artifacts, Unusual biosphere, max population 80 |

**Where you see traits.** The planet panel shows the first trait. On the starmap, a `*` after a star's name marks visible traits, and the label mode (Alt+O, see 10.2) has a **Traits** setting that lists them. The cmdline planet view lists all of them. The AI counts research traits and production traits when it chooses a planet's sliders, and only uses traits it could see.

### 3.3 Planet focus

*Rule: **Planet Focus** (page 1). Spec: [PLN-02](features/PLN-02-planet-specialization.md).*

Give each planet a focus. A focus adds **+15 %** to one thing on that planet; *Balanced* is vanilla.

| Focus | Bonus |
|---|---|
| Industrial | +15 % industry spending |
| Military | +15 % ship and defense spending |
| Research | +15 % research |
| Growth | +15 % ecology spending (waste cleanup, terraforming, growth) |
| Balanced | none |

Bonuses stack by addition with traits, policies, projects and synergies, and apply after the Rich/Poor and Artifacts multipliers. **In the classic UI**, select one of your planets on the starmap and press **Alt+P** to cycle Balanced → IND → MIL → RES → GRO; the planet picture shows the focus. **Cmdline:** `focus [b|i|m|r|g]`. **AI:** each turn, every AI planet takes the focus that matches whatever it spends most on. In four 120-turn all-AI seeds this raised total production by 8 % and research levels by 12.5 %. (A test of the Industrial focus on screen raised a factory rate from 2.9 to 3.3 per year.)

### 3.4 Exploration anomalies

*Rule: **Anomalies** (page 1). Spec: [GAL-04](features/GAL-04-exploration-anomalies.md).*

About **1 star in 12** (never a homeworld or Orion) hides an anomaly. The first empire whose **ships** explore the star (scanners do not count) is asked one yes/no question, and then the anomaly is gone. The value *v* is 50 + year / 2.

| Anomaly | Yes: exploit it now | No: study it |
|---|---|---|
| Derelict warship | +*v* BC | +2*v* research points in a random field |
| Ancient probe | star charts: every star within 6 parsecs becomes explored | +2*v* research points |
| Abandoned station | +*v* BC | +2*v* research points |

![Anomaly dialog](features/img/GAL-04-anomaly.png)

The classic UI shows the standard yes/no dialog over the explore screen; the cmdline UI asks yes/no. The AI always studies. Anomalies are placed after the galaxy is built, on their own random stream, so the galaxy is unchanged.

### 3.5 Hidden stars

*Rule: **Hidden Stars** (page 4). Spec: [GAL-05](features/GAL-05-hidden-stars.md).*

About **1 star in 10** (never a homeworld or Orion) is *dark*: invisible to you until you discover it. Which stars are dark follows from the galaxy seed, so nothing extra is saved. A dark star is revealed for an empire when:
- it colonizes or explores the star, **or**
- its scanner coverage reaches the star (colonies and ships), **or**
- its scanners reach **range 7** (Improved Space Scanner or better), which reveals every dark star.

Until then a dark star is not drawn on the starmap or galaxy map and cannot be clicked, so no fleet can be sent there. The cmdline `v` and `state` skip it, and the AI neither scouts nor colonizes it. Dark stars still count for galaxy size, the Orion search and events.

![Galaxy map without and with hidden stars](features/img/GAL-05-hidden-stars.png)

---

## 4. Economy

### 4.1 Colony governor

*No rule; works for human planets. Spec: [ECO-01](features/ECO-01-colony-governor.md).*

The old governor that was removed from 1oom 1.10 is back, per planet and goal-based. At the end of each turn, and when you set it, a governed planet gets:
1. **ECO** set to the amount that cleans this turn's waste (the same number the planet screen shows as CLEAN);
2. **IND** takes everything else while factories are below population × factories per colonist (overflow goes to the planet reserve, as in vanilla);
3. once factories are full, everything else goes to the **goal** you chose: ships, tech or defense.

Slider locks on governed planets are cleared. This also covers the wishlist item "colony development automation" (ECO-05). AI planets are never governed. **Classic UI:** select your planet and press **Alt+G** to cycle off → ships → tech → defense (the picture shows `GOV S`, `GOV T` or `GOV D`). **Cmdline:** `gov [s|t|d|off]`. It does not plan terraforming or growth spending.

### 4.2 Slider presets

*No rule. Spec: [ECO-02](features/ECO-02-production-presets.md).*

Three presets store a complete slider setting (ship, defense, industry, ecology, tech). They are kept in your config file because they are your preference, not part of any game, so they work in every game.
- **Ctrl+1 / 2 / 3** saves the selected planet's sliders; **Alt+1 / 2 / 3** applies one. Applying clears locks and switches the governor off, which would otherwise overwrite the sliders next turn.
- **Cmdline:** `preset save N` and `preset N`.

### 4.3 Empire policies

*Rule: **Empire Policies** (page 2). Spec: [ECO-03](features/ECO-03-empire-policies.md).*

Each empire has one policy at a time. Its bonuses and penalties apply to **every planet** of the empire and add to the focus bonus.

| Policy | Effect |
|---|---|
| Balanced (default) | none |
| War Economy | ships +20 %, research −10 % |
| Research Drive | research +15 %, ships and defense −10 % |
| Industrial Drive | industry +25 %, defense −10 % |
| Fortress | defense +30 %, ships −10 % |
| Growth | ecology +25 %, defense −10 % |

After you change policy it is **locked for 10 years**. **Alt+E** on the starmap offers the next policy (the dialog shows the current policy and the years left while it is locked); **cmdline:** `policy`, `policy N`.

![Policy dialog](features/img/ECO-03-policy.png)

**AI:** the AI's objective picks its peacetime policy (Militarist → War Economy; Technologist and Diplomat → Research Drive; Industrialist → Industrial Drive until year 80, then Research Drive; others → Growth). At war, Pacifistic and Honorable AIs switch to Fortress and the rest to War Economy.

*Balance note:* the first numbers made Industrial Drive and Growth net losses, because their penalty lasted all game while the bonus only mattered while building factories. They now put their penalty on defense. Over 48 paired seeds, galaxy totals stay within ±4 % of the rule being off; Research Drive still helps Technologists (+6.9 tech levels).

### 4.4 Supply lines

*Rule: **Supply Lines** (page 2). Spec: [ECO-04](features/ECO-04-supply-lines.md).*

A star is *in supply* for an empire if it is within **half the empire's fuel range** of one of its colonies, with a minimum of 3 parsecs (fuel range 4 gives 3, fuel range 10 gives 5). Ships fighting at a star **outside** their supply get **−1 attack, −1 beam defense and −1 missile defense** (each point is 10 % to hit, as in vanilla). Planets and monsters are always in supply. Quick-resolved AI-vs-AI battles count an out-of-supply side at 85 % strength. The AI wants 20 % more force when it attacks a target outside its supply. There is no attrition and allies' colonies do not supply you.

The planet box shows "Range N, **NO SUPPLY**" in red for stars outside your supply, and the Supply label mode (4.6) marks every star.

![Out of supply](features/img/ECO-04-no-supply.png)

In four 150-turn games, 23–63 % of battle sides fought out of supply. Against the same seeds with the rule off, battles rose 9 % at the same attacker success rate.

### 4.5 Planetary projects

*Rule: **Planetary Projects** (page 2). Spec: [PLN-03](features/PLN-03-planetary-projects.md).*

Each planet can have **one project**, bought for **250 BC** from the empire reserve. Building another replaces it (and costs again). Projects are unlocked by technology:

| Project | Unlocked at | Bonus on that planet | Picture tag |
|---|---|---|---|
| Orbital Shipyard | Construction 8 | ships +25 % | YARD |
| Research Institute | Computers 8 | research +25 % | INST |
| Deep Core Mine | Planetology 10 | industry +30 % | MINE |
| Planetary Fortress | Force Fields 10 | defense +50 % | FORT |

The bonus adds to focus and policy bonuses, and the project stays with the planet when it changes hands. **Alt+B** on one of your planets offers the next unlocked project with its cost and the reserve (if none is unlocked it lists the unlock levels). **Cmdline:** `project` shows it, `project N` builds. **AI:** once a turn, with at least 350 BC in reserve, it builds on its most productive planet (over 30 production) the project that matches the planet's biggest slider. Across 48 paired games AIs built about 3.6 projects each. Galaxy production barely changes (+0.7 %): the price roughly pays for the bonus, so projects shift where an empire is strong.

![Project dialog](features/img/PLN-03-projects.png)

### 4.6 Galaxy map labels

*No rule (needs UI Extra, see 10.2). Spec: [UI-01](features/UI-01-galaxy-map.md).*

Three new label modes join the vanilla ones (Name, Population, Distance, Environment, Special) and **Traits**; cycle them with **Alt+O**:
- **Production:** your planets show their production after maintenance, e.g. `43 BC`.
- **Defense:** visible owned planets show missile bases and shield, e.g. `12 bases S10`.
- **Supply:** every star that is not yours shows `supply` or `no supply` for your empire. Skipped in games without the Supply Lines rule.

Stars a mode has nothing for show their name as usual.

![Supply labels](features/img/UI-01-supply-labels.png)

---

## 5. Ships and combat

### 5.1 Ten ship designs

*Rule: **Ten Designs** (page 4). Spec: [SHP-03](features/SHP-03-ten-designs.md).*

Vanilla allows 6 active designs. With the rule, **human players can keep 10**. **AIs still use 6.** Without the rule the limit is 6 and the game is vanilla.

- **Paging in the classic UI.** Every screen that has one row or column per design is built for 6, so each now shows designs 1–6 and switches to 7–10 with **TAB**. The chosen page is shared between screens. A "TAB 7-10" hint is shown where the art leaves room.

| Screen | How it pages |
|---|---|
| Fleets | design columns of the page; the sort and scrap click areas follow it; the hint replaces the STATION label |
| Ship specs / scrap | rows of the page; number keys 1–6 are relative to the page |
| Build choice (starmap ships panel) | opens on the page of the planet's current choice |
| Fleet deployment (own orbit) | lists only designs present; title becomes "SHIPS 1-6 / 7-10 TAB" |
| Enemy orbit, fleet in flight | the grid of designs present pages the same way |
| New ships report | with more than 6 designs, boxes follow the designs that got ships; more than 6 kinds take a second view |
| Star view | shows at most 6 kinds (decorative) |

![Fleet screen, designs 7–10](features/img/SHP-03-fleet-page2.png)

![Build and fleet-deployment panels](features/img/SHP-03-panels.png)

- **Cmdline:** orbit and fleet lines show `max(6, designs)` columns, so normal output is unchanged; `fs` takes up to 10 ship counts.
- **Battles:** stacks 7–10 start in a second column at the field edge (rows 0 and 7), and asteroids are never placed on a ship.
- **Saves:** designs 7–10 and the ships using them are stored in an `SD10` block after the vanilla data, written only when an empire has more than 6 designs. The MOO1 1.3 export refuses games with more than 6.
- **Two bugs fixed on the way.** Sending ships from orbit passed a fixed list of 6 design types: in the classic UI ships of designs 7–10 could never leave a star, and in the cmdline UI they would have been counted as design 1. Both now pass all 10.
- **Not played:** a tactical battle with more than 6 stacks on one side was reviewed in the code but not run.

### 5.2 Ship retrofit

*Rule: **Ship Retrofit** (page 1). Spec: [SHP-02](features/SHP-02-retrofitting.md).*

Vanilla designs cannot be edited and old ships can only be scrapped (for 25 % of their cost). With the rule, ships of design A in orbit around **one of your colonies** become design B of the **same hull**, immediately.

- **Cost per ship:** the cost difference (if positive) plus 10 % of the new design's cost, paid from the reserve. Downgrades pay only the fee. If the reserve cannot cover everyone, only as many ships as it pays for are refitted.
- **Classic UI:** select one of your colonies and press **Alt+U**. It refits every ship orbiting there into the newest design of the same hull (never into a colony ship), after a yes/no dialog with the total cost and the reserve.
- **Cmdline:** `refit FROM TO [NUM]`.
- **AI:** before scrapping an old design it refits its ships into the newest same-hull warship design. In 250-turn all-AI tests that meant 7–33 refits per game (up to 261 ships).

### 5.3 Racial ship traits

*Rule: **Racial Ships** (page 3). Spec: [RAC-01](features/RAC-01-racial-ships.md).*

Every ship of a race gets a combat trait, on top of vanilla's Mrrshan +4 attack and Alkari +3 defense (which have no new trait).

| Race | Trait |
|---|---|
| Human | Diplomatic hulls: +1 missile defense |
| Silicoid | Crystal armor: +25 % hit points |
| Sakkra | Regenerating hulls: at least 15 % repair per turn |
| Psilon | Advanced computers: +2 attack |
| Klackon | Swarm crews: +1 beam defense |
| Bulrathi | Heavy hulls: +20 % hit points |
| Meklar | Cybernetic crews: +1 attack, +1 defense |
| Darlok | Stealth plating: +2 missile defense |

Quick-resolved AI battles use the same +12 design weight that vanilla gives Mrrshan and Alkari. The classic empire report shows the trait name under the race's personality and objective; the cmdline UI does not show it. Only hull traits exist; there are no new racial technologies or components.

### 5.4 Fleet commanders

*Rule: **Fleet Commanders** (page 3). Spec: [SHP-04](features/SHP-04-fleet-commanders.md).*

1oom has no persistent fleet objects, only ships in orbit at each star and groups in flight, so a commander is **posted at a star** and commands whatever ships of the empire fight there.

- **Hiring:** each empire has 2 commander slots. From year 20, an empire with a free slot gets a commander with a 1 in 25 chance each turn, posted at its largest fleet. Humans get a message.
- **Bonus:** ships fighting at the commander's star get **+1 attack, plus 1 more per 3 levels** (levels 1–9; +4 at level 9). In quick AI battles that side counts 10 % stronger per point.
- **Experience:** every battle at the star gives XP (2 for a win, 1 for a loss). A level needs 3 × level XP.
- **Death:** a lost battle kills the commander with a 1 in 4 chance.
- **Moving:** **Alt+K** on one of your planets posts your next commander there (**cmdline:** `cmdr [N]` lists them or posts number N). The AI's first commander follows its largest fleet every turn.
- **Display:** a planet with one of your commanders shows `CMDR Ln` in the planet box. Hires, level-ups and deaths go to the turn log. Commanders do not travel with ships in flight and have no traits or portraits.

![Commander tag](features/img/SHP-04-commander-tag.png)

### 5.5 Extra weapons

*Rule: **Extra Weapons** (page 4). Spec: [SHP-01](features/SHP-01-extra-weapons.md).*

Five **heavy** (range 2) variants of weapons that had none. Each uses three times the cost, space and power of its base weapon, like vanilla's Heavy Laser, keeps its base's special effect, graphics and sound, and is unlocked by the base weapon's tech.

| Weapon | Base | Damage | Special |
|---|---|---|---|
| Heavy Mass Driver | Mass Driver | 5–8 | halves enemy shields |
| Heavy Gatling Laser | Gatling Laser | 1–4 | fires 4 times a turn |
| Heavy Pellet Gun | Neutron Pellet Gun | 2–5 | halves enemy shields |
| Heavy Graviton | Graviton Beam | 1–15 | streaming |
| Heavy Particle | Particle Beam | 10–20 | halves shield strength |

They are appended after the vanilla weapons, so saved designs keep their numbers; the MOO1 1.3 export refuses games whose designs use them. The AI swaps in a heavy variant after picking a weapon when one exists, but in tests this happened rarely, because AIs design around their newest weapon, which seldom has a heavy variant. The classic design screen was not checked with the new entries.

### 5.6 Battle speed and combat statistics

**Battle speed (CBT-02).** *Options → UI Options → Misc → Battle Speed 1–4.* Divides the battle-screen animation delays; 1 is the original timing. A click still skips an animation. Only the classic UI has animations.

**Combat statistics (CBT-03).** *No rule, always recorded.* Every space battle (quick-resolved and tactical) is logged with year, star, attacker, defender, winner, ships before and after each side, and missile bases before and after. The 64 latest battles are kept, plus per-empire totals: battles fought and won, ships lost, ships destroyed. **Races → Status → B** shows the totals table and the latest battles you would know of (those you fought in or that happened at a star you have explored). **Cmdline:** `battles`. Ground combat is not logged.

![Battles view](features/img/CBT-03-battles.png)

**Battle AI (CBT-01) — tried, nothing kept.** Retreating earlier and declining hopeless fights before the first shot both made the improved AI weaker in 24 seeds × 2 placements × 200 turns of real battles (planet share 54 % without the change, 51–53 % with it). The original "fight on" behavior stays; the experiment is documented in the feature file.

---

## 6. Technology

### 6.1 Tech synergies and advanced research

*Rule: **Advanced Research** (page 3). Spec: [TEC-advanced-research](features/TEC-advanced-research.md).*

**Synergies.** When two fields reach given levels, **every planet of the empire** gets a bonus, adding to focus, policy and project bonuses.

| Synergy | Needs | Bonus |
|---|---|---|
| Automated Shipyards | Construction 20 + Computers 15 | ships +10 % |
| Gaia Engineering | Planetology 25 + Construction 15 | ecology +15 % |
| Phase Shielding | Force Fields 20 + Weapons 15 | defense +15 % |
| Neural Networks | Computers 25 + Planetology 15 | research +10 % |
| Warp Logistics | Propulsion 20 + Construction 15 | industry +5 % |

**Advanced levels.** Vanilla already has repeatable research: once a field's list is used up it offers future techs at levels 55, 60, ... up to 100. After level 100 vanilla research decays by 10 % a turn. With the rule, such a field instead buys **advanced levels**: level *n* costs 5000 × *n* RP, up to level 10, and each level gives +3 % to one slider (Computers → research, Construction → industry, Force Fields → defense, Planetology → ecology, Propulsion and Weapons → ships). Level-ups go to the turn log. **Cmdline:** `adv` lists field levels, advanced levels and active synergies.

*In play, the synergies are the feature:* no AI got anywhere near level 100 in 200–350-turn games, so advanced levels were never seen in an AI game.

### 6.2 Exclusive research

*Rule: **Exclusive Research** (page 4). Spec: [TEC-02](features/TEC-02-exclusive-research.md).*

1oom already gives every empire its own research list with up to three techs per tier and field. With the rule, the **first two techs of each tier are a pair**: once you have one, the other is no longer offered as a research choice. The third tech of a tier is unaffected. A locked tech can still be gained by **trade, espionage or a gift**. Because it uses each empire's own lists, pairs differ between games and empires. The AI picks from the reduced list automatically. Over 48 paired seeds, total tech was 1.1 % lower. The research screen does not say which tech a choice will lock out.

### 6.3 Rare and lost techs

*Delivered through Precursor Vaults (7.4).* The vault reward includes a rare technology, up to 10 levels above the empire's level in a random field, from outside its own research list (so it could never have been researched). This covers the wishlist items "rare techs" and "lost techs".

### 6.4 Research costs on the research screen

*No rule. Spec: [UI-04](features/UI-04-research-comparison.md).* When a project completes, the "choose the area of research" popup lists each option with its cost, e.g. "Deep Space Scanner (480)", so you no longer move the highlight over each option to compare. Cmdline shows `Name (N RP)`. The usual cost multipliers apply.

### 6.5 Not built: new technologies and prototypes

Wishlist items TEC-01 (more technologies) and TEC-04 (prototypes) are **deferred**: technology names, groups and effects come from the original data files, so new techs need a data extension first.

---

## 7. Events and threats

Pirate bases, leviathans, machine hives and vaults all share one mechanism, the **pirate base** (a strength value on an unowned star). A base blocks colonization of its star, can be fought, and AIs attack bases they clearly outgun. The kinds differ in how they grow, raid and pay out.

| | Pirate base | Leviathan | Machine hive | Precursor vault |
|---|---|---|---|---|
| Appears | from year 30 | year 50 (2349) | year 100 (2399) | at game start |
| Start strength | 20 + year / 4 | 120 | 150 | 220 |
| Growth | +1 / turn | +1 / turn | +2 / turn (max 250) | none |
| Raids colonies | yes | yes | yes | no |
| Moves | no | every 5 turns | spreads new hives | no |
| Reward | BC (5 per strength) + a tech roll | BC (5 per strength) | BC + RP | RP + planet + rare tech |

### 7.1 Pirate enclaves

*Rule: **Pirate Enclaves** (page 1). Spec: [EVT-05](features/EVT-05-pirate-enclaves.md).*

- **Spawning:** from year 30, a 1 in 25 chance each turn while there are at most *players / 2* bases. It picks an unowned, fleet-free star 3–7 parsecs from the nearest colony. Humans get a message.
- **Raids:** each turn a base hits the nearest colony within 4 parsecs and destroys *strength / 25 + 1* factories.
- **Fights:** after normal battles, every player with armed ships orbiting a base fights it automatically. Power is armed ships × hull weight (1 / 5 / 25 / 125). If your power is at least the base's strength, the base is destroyed; you lose *strength × 50 / power* percent of the armed ships there and gain 5 BC per strength point (humans also get one Artifacts-style tech roll). Otherwise your ships there are lost and the base loses half your power in strength.
- **AI:** with armed ships at a colony worth 1.5 × a reachable base's strength, it sends them.
- **Display:** "Pirates" in the classic planet panel, `PIRATE BASE (strength N)` in cmdline. There is no battle screen; fights are auto-resolved. Transports are not raided.

### 7.2 Space leviathans

*Rule: **Space Leviathans** (page 3). Spec: [EVT-02](features/EVT-02-space-leviathans.md).*

In **year 50 (2349)**, one leviathan per two empires (rounded up) appears at an empty star at least 4 parsecs from every homeworld; everyone gets a message and a turn-log entry. It blocks its star, raids the nearest colony within 4 parsecs (factories), fights fleets in orbit, and **roams**: every 5 turns it moves to a random empty star within 4 parsecs that has no fleets in orbit, keeping its strength. Killing one pays 5 BC per strength point. The planet box shows `LEVIATHAN n`. The vanilla Space Crystal and Amoeba are unchanged.

### 7.3 Rogue machines

*Rule: **Rogue Machines** (page 3). Spec: [EVT-04](features/EVT-04-rogue-machines.md).*

In **year 100 (2399)**, once per game, a machine hive of strength 150 awakens at an empty star at least 4 parsecs from every homeworld. Hives grow **2 per turn** (up to 250) and raid like pirates (factories). **Every 10 years each hive of strength 100 or more seeds a new hive** (strength 40) at the nearest empty star within 4 parsecs. Destroying a hive gives the usual loot plus 5 RP per strength point in a random field. The box shows `MACHINE HIVE n`. Hives have no fleets and never invade colonies. In AI-only games each civilization founded 2–3 hives before the AIs destroyed them all.

### 7.4 Precursor vaults

*Rule: **Precursor Vaults** (page 3). Spec: [EVT-07](features/EVT-07-precursor-vaults.md).*

At new game, 1 vault (small galaxy), 2 (medium) or 3 (large and up) are placed on habitable empty stars, at least 5 parsecs from every homeworld and 4 from each other (never Orion). Each is guarded by a strength-220 guardian that **neither grows nor raids**: failed attacks wear it down (half the attacking power each time), and AIs attack it when clearly stronger. The empire that destroys it gets:
- **Lost precursor knowledge:** 1500 + 10 × year research points in each of its two weakest fields;
- **The planet**, which becomes Ultra Rich (still to be colonized);
- **A rare technology** (see 6.3).

The planet box shows `PRECURSOR VAULT n`. This covers the wishlist items "multiple Orion-like mysteries" (EVT-07) and "precursors" (EVT-06). All vaults have the same guardian and reward kind.

### 7.5 More random events

*Rule: **More Events** (page 1). Spec: [EVT-01](features/EVT-01-more-events.md).*

From year 10, a 1 in 15 chance each turn that a random living empire gets one of these at a random planet of theirs. They can repeat, are reported as turn messages, and need no new artwork. The 16 vanilla events are unchanged.

| Event | Effect |
|---|---|
| Refugees | +up to 10 population (not above max) |
| Mineral strike | +50 + year / 2 BC |
| Solar flare | half the planet's missile bases destroyed |
| Research breakthrough | one turn of the empire's research (at least 20 RP) into a random field |
| Trade windfall | 20 % of total production (at least 10 BC) |
| Industrial strike | 10 % of the planet's factories destroyed |

### 7.6 Racial events

*Rule: **Racial Events** (page 2). Spec: [RAC-02](features/RAC-02-racial-events.md).*

From year 15, each turn has a 1 in 12 chance that one random empire gets **its race's event** at one of its planets. It is independent of the events above. Humans get a turn message, and every event is logged.

| Race | Event | Effect |
|---|---|---|
| Human | Diplomatic Corps | relations +10 with every known empire |
| Mrrshan | Hunting Fleet | 2 ships of the newest armed design |
| Silicoid | Lithic Surge | +20 factories |
| Sakkra | Spawning Season | up to +15 population |
| Psilon | Eureka | 2 × the empire's research (at least 40 RP) into a random field |
| Alkari | Wind Riders | the empire's research (at least 30 RP) into Propulsion |
| Klackon | Hive Surge | a third of production (at least 20 BC) to the reserve |
| Bulrathi | War Games | +2 missile bases |
| Meklar | Self-Repairing Factories | +10 % factories, up to what the population can operate |
| Darlok | Shadow Network | +1 spy in every known empire |

---

## 8. Diplomacy and espionage

### 8.1 Diplomatic memory

*Rule: **Diplomatic Memory** (page 2). Spec: [DIP-05](features/DIP-05-diplomatic-memory.md).*

In vanilla every diplomatic act moves an AI's relation, but the relation then drifts back toward a fixed base, so AIs effectively forget. With the rule, each empire keeps a **memory score** (−60 to +60) for every other empire.

- **How it is built:** each diplomatic act adds to it, weighted by the observer's personality (bad acts / good acts): Honorable ×0.75 / ×0.5, Xenophobic ×0.5 / ×0.25, Pacifistic ×0.5 / ×0.625, Aggressive and Erratic ×0.375 / ×0.375, Ruthless ×0.25 / ×0.375. Breaking a treaty adds −40 first.
- **What it does:** the relation now drifts toward *base + memory* instead of the plain base, so grudges keep relations low long after the act and gratitude keeps them high.
- **Fading:** memory fades 1 point every 2 years (every 4 years for Honorable and Xenophobic empires).
- **Where to see it:** **Races → Report** on an AI empire → **M** (or click "(M) Memory") swaps the tech lists for "What the … remember": their feeling toward you, how fast they forget, and the 6 latest acts worth at least 4 points (attacks, invasions, spying, sabotage, theft, treaty breaking, votes, trade, alliance help). **Cmdline:** `memory`.
- **Limits:** AIs do not quote their memory in messages, and declaring war is not recorded on its own (vanilla does not say who declared). The feature is about how AIs treat *you*: in AI-only games it changed almost nothing (342 vs 340 wars).

![Memory panel](features/img/DIP-05-memory.png)

### 8.2 Peace terms

*Rule: **Peace Terms** (page 3). Spec: [DIP-04](features/DIP-04-peace-terms.md).*

Vanilla already has tech sweeteners ("If you also offer us ... tech we would accept") and an 8–13 turn ceasefire after every peace. The rule adds **ceding a planet**: in an audience at war, *Propose Treaty → Peace Treaty*; if the AI still refuses after any sweetener, it asks "Would a planet buy peace?" and lists up to four of your colonies nearest to its territory (never your homeworld). Ceding one makes peace at once, with the usual ceasefire. The planet keeps its population, factories and bases; unrest, transports, ship building and governor/focus settings reset. The receiver remembers the gift (+20 before personality weighting). AIs never offer or demand planets themselves.

### 8.3 Tech embargoes

*Rule: **Tech Embargoes** (page 2). Spec: [DIP-08](features/DIP-08-tech-embargoes.md).*

In an audience, *Propose Treaty → Tech Embargo on Another Race*, then pick the target. (The option takes the "Peace Treaty" slot, which only applies at war, while embargoes only apply outside war.)
- **The AI agrees if** it likes you at least 20 points more than the target, is not at war with you, and is not allied to the target. Otherwise it refuses, and asking annoys it a little.
- **Each empire holds at most one embargo.** It is dropped when the holder likes the target as much as the requester, goes to war with the requester, allies with the target, or either one dies.
- **Effect:** the holder and the target trade no technology. AIs do not swap tech between them and may form a trade agreement instead; for a human, "Exchange Technology" is unavailable in that audience.
- **AI:** each turn an AI at war asks its AI allies to embargo its enemy. AIs never ask you. Tech stolen by spies is not covered.

Joint wars (asking an AI to declare war on a third empire) already exist in vanilla ("Declaration of War on Another Race"), and allies join each other's wars.

![Treaty menu with Tech Embargo](features/img/DIP-08-embargo.png)

### 8.4 Spy networks and counterintelligence

*Rule: **Spy Networks** (page 2). Spec: [ESP-spy-networks](features/ESP-spy-networks.md).*

Vanilla already has per-empire spending and Hide / Sabotage / Espionage, and lets you pick the technology field to steal. The rule adds two levers:
- **Spy networks (0–100 %)** per other empire. Each turn: active spies (Sabotage or Espionage) add 5 + the number of spies; hiding spies hold the level; with no spies it falls by 10; each caught spy costs 20. The level adds *level / 5* (up to +20) to the mission success roll. A network takes time to build and collapses when spies are caught.
- **Counterintelligence focus:** you may watch **one rival**; that rival's spies get +20 on the roll that decides whether they are caught.

**Races screen:** the security help text becomes "Watching: <race> (W) change"; **W** or a click cycles nobody → each known empire, and each race box shows `Net N %`, your network in that empire. **Cmdline:** `spies` lists both networks for each empire; `spies N` watches player N (0 = nobody). **AI:** watches the empire with the most spies planted on it. AIs rarely spy on each other, so networks peaked at 12–24 % in test games.

![Races screen](features/img/ESP-spy-networks.png)

*Already in vanilla, not rebuilt:* intelligence reports, spy missions, disinformation (framing), recon via scouts and scanners, and sabotage/incite-revolt operations.

---

## 9. The AI

### 9.1 Improved AI

*Rule: **Improved AI** (page 1); testing option `-aiimproved MASK`. Specs: [AI-06](features/AI-06-invasion-planning.md), [AI-01](features/AI-01-strategic-ai.md), [AI-03](features/AI-03-adaptive-ai.md), [AI-05](features/AI-05-ship-design-ai.md).*

The flag is per AI player, fixed at new game and stored in the save. Every improvement below checks it, so with it off the classic code runs unchanged. The rule turns it on for **every AI**; `-aiimproved MASK` (bit 0 = player 1) lets improved and classic AIs share one game for tests.

- **Concentrated attacks (AI-01).** The classic AI attacks only from a few "front" planets and only if one planet's fleet beats the target. Since its fleets are spread out, six AIs planned 3 invasions in 200 turns. The improved AI **adds up its forces at every planet within range of a target**, and if the total beats the target's defense by 25 % (no alliance or pact), fleets launch from all of them at once.
- **Invasion planning (AI-06).** Classic: sends half a planet's population to any enemy planet with its ships in orbit, ignoring missile bases and fleets that shoot transports. Improved: invades only targets without enemy ships in orbit; pools troops (half the population) from up to 3 nearby planets; each missile base adds 3 troops to the requirement; and it sends only what the **exact ground-combat odds** need (each round both sides roll d100 plus tech force, defender +5; the AI solves for the expected losses and adds a 25 % margin).
- **Reacts to threats (AI-03).** Each time it re-plans budgets, it compares its fleet with every empire at war with it or disliked (relation below −20). If the strongest is more than 1.5 × its own, every planet moves up to 10 budget points from research to ships. (Moving budget back to research when safe made it weaker, so only the threat response is kept.)
- **Better ship designs (AI-05).** It generates 6 candidate designs with the classic generator and keeps the best by *damage × effective HP / cost²* (Lanchester's square law), counting weapon damage and shots, missile ammo, bombs, computers, shields and maneuver. Colony ships and classic AIs keep the original single design.

**Measured head-to-head** (improved AI on alternating empires, share of planets; 50 % = no difference):

| Change | Result |
|---|---|
| Concentration, 8 seeds × 250 turns | 56 % |
| + exact troop odds (fresh seeds) | 55 % (was 52 %) |
| + threat response (8 seeds × 150) | 57 % (was 55 %) |
| Best-of-6 designs in real battles (8 seeds × 200) | 55 % (was 52 %) |

### 9.2 Fair AI

*Rule: **Fair AI** (page 1). Spec: [AI-07](features/AI-07-fair-ai.md).*

Vanilla AIs get bonuses by difficulty: production (Easy ×0.8, Average +25 %, Hard +50 %, Impossible +100 %), cheaper missile bases, cheaper research than humans pay, and free colony ships. With the rule on, the **production bonus, the missile-base discount and the human research penalty are removed** (everyone pays the AI rate). The difficulty level still sets AI behavior; only the bonuses go.

- **Colony ships.** Taking away the free colony ships collapsed the AI (it rarely builds them), so the fair AI **builds them itself**: while a reachable colonizable star exists and it has fewer than 2 + planets / 6 colony ships, its two most productive planets build the colony design at 60 % or more on ships. It reaches about 90 % of the cheating AI's planet count (302 vs 337 over 200 turns); production is lower, which is the real cost of ships that used to be free.
- Combine with **Improved AI** for the strongest fair opponent.

### 9.3 AI personalities

*Rule: **AI Personalities** (page 2). Spec: [AI-02](features/AI-02-personalities.md).*

Every AI already has a **personality** (Xenophobic, Ruthless, Aggressive, Erratic, Honorable, Pacifistic) and an **objective** (Diplomat, Militarist, Expansionist, Technologist, Industrialist, Ecologist), both shown on the race report. In vanilla they mostly drive diplomacy. With the rule they change strategy:

- **Attack margin:** the defense an AI must beat before attacking a planet: Aggressive 75 %, Ruthless 90 %, Erratic 100 %, Xenophobic 110 %, Honorable 120 %, Pacifistic 150 %.
- **Treaties:** an Honorable AI never breaks an alliance or pact to attack; a Ruthless one always does (vanilla is a random chance). Classic attack logic only; the improved AI never targets treaty partners.
- **War declarations:** Aggressive and Ruthless AIs may also declare the fleet-strength war that vanilla limits to Militarists and Expansionists; a Pacifistic AI needs a much worse relation to declare a war over production (−250 instead of −150).
- **Spare industry:** once a planet's factories are full, **Technologists** put all the spare share into research, **Militarists** half into ships, a quarter into defense and a quarter into research; everyone else keeps the vanilla split.

*Results over 48 paired seeds:* Technologists gain about +9 tech levels; Aggressive and Erratic AIs launch more attacks and Pacifistic ones fewer; total galaxy production is −2.8 % (earlier versions that boosted early ship or tech budgets starved industry and cost up to −14 %, so they were dropped).

### 9.4 External AI interface

*No rule. Spec: [AI-09](features/AI-09-external-ai.md).*

`1oom_cmdline` already accepts every player action as a text command. The new **`state`** command prints a machine-readable snapshot of everything the current player may know: one record per line (record kind first, then `key=value` fields; spaces and `=` in names become `_`), ending with a line `end`.

| Record | Fields |
|---|---|
| `game` | year, player, players, stars, race, reserve, tax, security, fuel_range, scanner_range, production, research |
| `tech` | field, level, slider, researching |
| `design` | id, name, hull, cost, count |
| `contact` | player, race, treaty, relation, trade, spies |
| `planet` | id, name, x, y, explored, in_range; own planets add owner, type, maxpop, pop, factories, bases, prod, the five sliders, build; explored ones add type and maxpop; known owners add owner, seen_pop, seen_bases |
| `orbit` | planet, owner, ships (count per design); own orbits always, others only within scanner range |
| `fleet` | id, owner, x, y, speed, ships (own fleets add dest; others appear only when visible) |
| `transport` | id, owner, x, y (own transports add dest and pop) |

Every prompt ends in `> ` without a newline (the main prompt is `Emperor | YEAR | Planet > `), and questions list their options as `X) text`. **Example client:** `tests/tools/ai_client_example.py BINARY TURNS [options]` plays through this protocol (answers questions from their options, sends fleets in orbit to the nearest unexplored stars, ends the turn; set `TRACE=1` to watch). There is no strict protocol for questions, no turn-result records and no socket mode.

### 9.5 AI-versus-AI simulation

*No rule; developer feature. Spec: [AI-08](features/AI-08-ai-simulation.md).*

`-simturns N` (meant for `1oom_cmdline`) runs a game with **no human**, then logs one line per empire and quits:

```
Sim: year 2400
Sim: player 0 Psilon planets 18 pop 837 prod 2412 tech 94 ships 20
```

```bash
1oom_cmdline -new 632:0:0:0x1234:0 -simturns 100 </dev/null
grep Sim: 1oom_log.txt
```

The same seed gives the same result. To make this work three vanilla problems were fixed: a crash on turn 1 when no human is alive, fleets that never moved without a human, and an uninitialized council voter. Human games take exactly the same code paths as before. `-realbattles` makes AI-vs-AI battles run through the full tactical engine instead of the quick estimate, and `tests/tools/ai_h2h.sh` (see 14) compares improved and classic AIs.

---

## 10. Screens and quality of life

### 10.1 Races → Status and Report screens

All new history screens hang off the vanilla **Races → Status** screen, whose header now reads `(H)(B)(L)(A)`:

| Key | View | Spec |
|---|---|---|
| **H** | **History:** line graphs of fleet, tech, production, population and planets over the whole game, replacing the bars | [UI-10](features/UI-10-game-statistics.md) |
| **B** | **Battles:** totals per empire and the latest battles | [CBT-03](features/CBT-03-combat-statistics.md) |
| **L** | **Log:** the 64 latest events | [UI-06](features/UI-06-turn-history.md) |
| **A** | **Achievements:** the ten achievements | [UI-11](features/UI-11-achievements.md) |

On **Races → Report** of an AI empire, **M** shows the diplomatic memory (8.1), and on the Races screen **W** picks the empire you watch (8.4).

**Game statistics (UI-10).** At the end of every turn each empire's five Racial Stats values (each 0–100, as the vanilla Empire Status screen computes them) are recorded. The table holds 400 samples; when it fills, it keeps every other sample and then records every 2nd year, so a whole game always fits. Each graph is scaled to its own peak so small values stay readable, and only empires you have contact with are shown. **Cmdline:** `history [STAT]`.

![History view](features/img/UI-10-history.png)

**Turn log (UI-06).** The 64 most recent entries, newest first, each with a year and up to 99 characters. Recorded: technologies you gain and how (researched, traded, stolen), planets colonized/taken/lost (shown to the empires involved and to everyone who explored the star), treaty changes (to both parties), all vanilla galactic news, and the EVT-01 / RAC-02 event messages for the empire concerned. Only human players' entries are kept, so AIs cannot crowd it out. **Cmdline:** `log`. (Battles have their own log, 5.6.)

![Turn log](features/img/UI-06-turn-log.png)

**Achievements (UI-11).** Checked after every turn for every human, and unlocked **once per user, not per game**; the unlock list is kept in `1oom_achievements.txt` in your user folder (one `key year` line each). Unlocking gives a turn message and a log entry. **Cmdline:** `achievements`.

| Achievement | Condition |
|---|---|
| First Colony | own 2 planets |
| Expansionist | own 10 planets |
| Galactic Power | own a quarter of all stars |
| Scholar | tech levels summing to 150 |
| Conqueror | take a planet from another empire |
| Admiral | win 10 space battles |
| Statesman | allied with two empires at once |
| Survivor | reach the year 2400 |
| Orion | hold Orion |
| Emperor of the Galaxy | win the game |

![Achievements](features/img/UI-11-achievements.png)

### 10.2 Options

- **UI Extra** (Options → UI Options → Add-ons → UI Extra) must be on for the label modes of Alt+O (4.6) and the other extra starmap features.
- **Battle Speed**, **Yearly Autosave** and **Autosaves Kept** are on Options → UI Options → Misc.
- **Autosave history (UI-08).** Vanilla's yearly saves piled up forever and could only be loaded from the command line. Now `yearsave_keep` (shown as *Autosaves Kept (0=all)*, default 0 = keep all) deletes the save from that many years earlier after each yearly save, and **Main menu → Game → Load Autosave** (shown when yearly saves exist) lets you pick a year and load it. Toggling the option off and on can leave older saves outside the limit.

### 10.3 Dialog fix

A second yes/no dialog on the starmap used to draw only its buttons and then ignore input, because the shared Alt-key handler did not re-enter the starmap screen like vanilla's. This affected the policy and refit dialogs; every starmap mode now rebuilds its screen after a dialog.

---

## 11. New game setup

### 11.1 Game presets

*Spec: [UI-09](features/UI-09-game-presets.md).* Main menu → Game → Custom Game has **Preset** (1–3), **Save Preset** and **Load Preset**. They store all Custom Game settings (galaxy, homeworlds, players, races, AI, seed) in `1oom_presetN.bin` in your user folder. Loaded presets are range-checked; missing, corrupt or old-format files are ignored with a log warning.

### 11.2 Scenarios

*Spec: [UI-12](features/UI-12-scenarios.md).* Custom Game → **Scenario**: each click applies the next scenario at once (after the last comes *None*, which leaves your options alone), and you can still adjust everything before pressing Next. Each scenario first resets shape and starting fighters, so scenarios don't stack.

| Scenario | Setup |
|---|---|
| Crowded Galaxy | 6 empires, small galaxy |
| Lonely Giants | 2 empires, huge galaxy, rich homeworlds |
| Armada | 4 empires, medium galaxy, 6 starting fighters, armed colony ships |
| Spiral War | 6 empires, large two-armed spiral galaxy |
| Twin Empires | 2 empires, large twin galaxy |
| Pirate Frontier | 4 empires, medium galaxy; switches on Pirate Enclaves, Anomalies and Planet Traits (these change the saved Expansion defaults like any rule change) |

![Custom Game with a scenario](features/img/UI-12-scenarios.png)

Scenarios have no scripted positions, events or victory conditions.

### 11.3 Challenge modes

*Spec: [UI-13](features/UI-13-challenge-modes.md).* Rules → Expansion → page 3 → **Challenge**. Affects **human players only**; AIs are unaffected. Stored in the game, so a game keeps its challenge.

| Challenge | Effect |
|---|---|
| None | vanilla |
| Lone Wolf | no AI signs a non-aggression pact, alliance or trade agreement with you; audience offers are refused and AI-initiated ones never take effect; peace treaties still work |
| Poor Start | your homeworld starts with half its factories (15 instead of 30) |
| Slow Science | your research costs 25 % more (first choices 112 / 750 RP instead of 90 / 600) |

There are no objectives (time limits, win conditions) and no Ironman mode. Lone Wolf was checked only by reading the code, not in a played game.

---

## 12. Keys and commands

### Classic UI

| Key | Where | Action |
|---|---|---|
| **Alt+G** | starmap, own planet | cycle colony governor: off / ships / tech / defense |
| **Alt+P** | starmap, own planet | cycle planet focus (needs the Planet Focus rule) |
| **Alt+B** | starmap, own planet | buy the next planetary project (needs the rule) |
| **Alt+U** | starmap, own colony | refit all orbiting ships to the newest design of the same hull |
| **Alt+E** | starmap | change empire policy (needs the rule) |
| **Alt+K** | starmap, own planet | post your next fleet commander here (needs the rule) |
| **Alt+O** | starmap | cycle label modes (needs UI Extra) |
| **Ctrl+1/2/3** | starmap, own planet | save the planet's sliders as preset 1/2/3 |
| **Alt+1/2/3** | starmap, own planet | apply slider preset 1/2/3 |
| **TAB** | fleets, specs, build panel, orbit and in-flight panels | switch between designs 1–6 and 7–10 (Ten Designs) |
| **H / B / L / A** | Races → Status | history graphs / battles / turn log / achievements |
| **M** | Races → Report | diplomatic memory |
| **W** | Races | choose the empire to watch |

(The vanilla Alt+G in your config may differ if you changed keys; the original game already uses the Alt letters for a few cheats, see "Cheats" in the rules reference.)

### Command-line UI

`gov`, `focus`, `preset`, `policy`, `project`, `refit FROM TO [NUM]`, `cmdr [N]`, `adv`, `spies [N]`, `memory`, `battles`, `log`, `history [STAT]`, `achievements`, `state`, `fs` (accepts up to 10 ship counts). Research choices list `(N RP)`, and the planet view shows traits, focus, bases and other states as text.

---

## 13. Saves and compatibility

- **Vanilla part unchanged.** The original save layout is kept; new per-planet, per-empire and per-game values use bytes that vanilla always wrote as zero (padding), so an older save loads as "all rules off, no traits, Balanced focus, no project".
- **Rules in the save.** The rules are stored in padding bytes: the header, a second rules byte, and a third and fourth in the events block. About 12 padding bytes are left in the events block.
- **Trailer blocks.** Larger data goes in blocks after the end of the original save data: `HST1` (statistics history), `DIP1` (diplomatic memory), `ESP1` (spy networks), `BTL1` (battle log), `LOG1` (turn log), `CMD1` (commanders), `ADV1` (advanced research), `SD10` (designs 7–10). A block is written only when its rule is on or its data exists, and old saves simply start with an empty one.
- **Other 1oom builds** warn about the extra bytes and ignore them. A build that does not know designs 7–10 refuses such a save rather than silently dropping ships.
- **MOO1 1.3 export** (`1oom_saveconv`) refuses games that use more than 108 stars, more than 6 designs, or extra weapons.
- **Text export drops the extras.** `1oom_saveconv -o t` writes a readable save, but converting back loses the trailer blocks and some rule settings. Use it only for games without these features; for editing a save while keeping everything, load, change and re-save through the game's own code (see the pattern in `tests/shp03_save_roundtrip.c`).
- **Identity check.** `tests/tools/gen_saves.sh BIN OUTDIR` regenerates the 22 reference saves; compare them with `cmp -n` against the vanilla build for the vanilla length.

---

## 14. Developer tools

| Tool | What it does |
|---|---|
| `tests/tools/ui_shot.sh SAVE OUTDIR "SCRIPT"` | Headless screenshots of the classic UI. Script steps: `w MS` wait, `k KEY` key (`k TAB`, `k ESC`), `a KEY` Alt+key, `^ KEY` Ctrl+key, `c X Y` click, `s NAME` screenshot, `q` quit. SAVE `-` starts at the main menu. Env: `BIN`, `DATA`, `CFG` (config lines, e.g. `CFG="ui.uiextra = true"`). |
| `tests/tools/gen_saves.sh` | Generates the 22 reference saves for the vanilla-identity check. |
| `tests/tools/ai_h2h.sh BIN TURNS SEEDS...` | Runs every seed twice (improved AI on players 1, 3, 5, then 2, 4, 6) and prints the improved empires' share of planets and population. `EXTRA=-realbattles` passes extra options. |
| `tests/tools/ai_client_example.py` | Example external AI over the `state` protocol (9.4). |
| `tests/tools/starmap.py`, `traits.py`, `save_explore_all.py` | Draw a galaxy, list traits, explore all stars of a save. |
| `-simturns N`, `-realbattles`, `-aiimproved MASK` | All-AI simulation, real AI battles, per-player improved AI (section 9). |
| Self-checks in `tests/` | `pln01_trait_effects.c` (traits and focus numbers), `eco01_governor.c`, `pln03_projects.c`, `shp02_refit.c`, `dip05_memory.c`, `ui10_history.c`, `shp03_save_roundtrip.c` (designs 7–10 survive save and load; also writes a playable 10-design save). Build lines are in each file's header. |

**Cheats for development** (from the original game): hold Alt on the starmap and type `galaxy` (reveal the map), `events`, or `p` (reroll traits); on the planets screen `moola` (+100 BC). The `/` search box also accepts `/galaxy`, `/events`, `/moola`, `/elections`, `/spyhint`, `/stars`, `/techhint`, `/news`, `/p`, `/oracle0..2`. Cmdline: `galaxy`, `events`, `moola`.

---

## 15. Limits and open items

**Not built (decided or deferred):**
- **TEC-01 / TEC-04** (new technologies, prototypes): need new tech data first (6.5).
- **Unique racial technologies and components** (RAC-01 delivered hull traits only).
- **Per-battle damage and design statistics, ground-combat log** (CBT-03).
- **A real battle screen against pirate bases**, raiding transports (EVT-05); **hives that invade** (EVT-04).
- **AIs offering or demanding planets** in treaties (DIP-04); **AI embargo requests to you** (DIP-08); **AI messages quoting their memory** (DIP-05).
- **A galaxy preview / seed browser** on the New Game screen (GAL-01).
- **Colored territory overlays** on the map (UI-01); a permanent on-screen display of your policy (ECO-03); a research screen that says which tech a choice will lock out (TEC-02).

**Not exercised in play:**
- A tactical battle with more than 6 stacks per side (SHP-03).
- Lone Wolf in a played game, the classic design screen with the heavy weapons, and the classic Peace Terms dialog.
- Advanced research levels (no AI reached the level needed), and how grudges feel in a game with a human (DIP-05).

**Measured, not guessed:** AI-focused features were measured over dozens of paired seeds; the numbers in sections 4 and 9 and the "Findings" in each feature file come from those runs. The effect of many economy features on AI-only games is small (within about ±4 % of total production); they mainly matter for how a human plays against the AI.

**Known upstream bug:** AddressSanitizer reports a read past the end of a shortcut table in `src/ui/cmdline/uiinput.c:241` when the cmdline main menu reads input after a game ends (also in a fresh game with plain "quit"). It is in vanilla code and not fixed.

**Fixed along the way:** the classic menu kept at most 4 nested pages, so More on Expansion page 2 did nothing and pages 3 and 4 were unreachable (now 8); the second-dialog problem (10.3); the fleet-send design lists (5.1); the Death Ray naming and the 8-bit planet field for 192 stars (3.1).
