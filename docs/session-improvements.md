# Improvements made with Claude (2026-11-24 → 2026-12-02)

This session took the feature wishlist from planning to code. Every feature has its own branch (`feature/<id>-...`), and the current branch `feature/shp-03-ten-designs` contains all of them. Nothing has been pushed.

- **Plan and status:** [roadmap.md](roadmap.md)
- **Decisions:** [decisions/quick-decisions.md](decisions/quick-decisions.md), [ADR-0001](decisions/0001-rulesets-and-saves.md)
- **Per-feature details:** [features/](features/)

## How it fits together

- **Rules are per game.** Every gameplay change is a rule under **Options → Rules → Expansion (new games)**, on four pages. A rule is copied into the game when it is created and saved with it.
- **Vanilla stays vanilla.** With every rule off, games play exactly as before. 22 reference saves stay byte-identical to the master build.
- **New save data goes after the original data.** It is stored in extra blocks after the end of the original save data, so the vanilla part keeps its layout. Older builds warn about the extra bytes and ignore them.
- **AI support** is built together with each mechanic, not left for later.

### Expansion rules

| Page | Rules |
|---|---|
| 1 | Planet Traits, Ship Retrofit, Pirate Enclaves, Planet Focus, More Events, Improved AI, Fair AI, Anomalies |
| 2 | AI Personalities, Empire Policies, Diplomatic Memory, Spy Networks, Supply Lines, Planetary Projects, Tech Embargoes, Racial Events |
| 3 | Peace Terms, Racial Ships, Rogue Machines, Precursor Vaults, Space Leviathans, Fleet Commanders, Advanced Research |
| 4 | Exclusive Research, Hidden Stars, Extra Weapons, Ten Designs |

## Galaxy and planets

| ID | Feature | What it does |
|---|---|---|
| GAL-01 | Galaxy shapes | Eight galaxy shapes with the same star counts, each checked for playability. |
| GAL-02 | Larger galaxies | Gigantic size: 192 stars. |
| GAL-03 | Unique star systems | Special systems, part of the Planet Traits rule. |
| GAL-04 | Exploration anomalies | Derelicts, probes and stations, each with a yes/no choice. |
| GAL-05 | Hidden star systems | 1 star in 10 is dark until it is explored, inside scanner coverage, or within range 7 of advanced scanners. |
| PLN-01 | Planet traits | New planet traits (for example Dense Rings, Ancient Ruins), shown in the planet info box. |
| PLN-02 | Planet focus | Each planet can specialize; Alt+P. |
| PLN-03 | Planetary projects | Four projects unlocked by tech and bought from the reserve; Alt+B. |

## Economy

| ID | Feature | What it does |
|---|---|---|
| ECO-01 / ECO-05 | Colony governor | Per-planet automation; switches from factories to its goal once they are full; Alt+G. |
| ECO-02 | Production presets | Slider presets: Ctrl/Alt+1..3; `preset` command in cmdline. |
| ECO-03 | Empire-wide policies | Six policies, locked for 10 years once chosen; Alt+E. The AI picks one by its objective. |
| ECO-04 | Supply lines | Ships beyond half their fuel range from a colony get −1 attack and defense; the planet box shows NO SUPPLY. |

## Ships and combat

| ID | Feature | What it does |
|---|---|---|
| SHP-01 | Extra weapons | Five heavy weapon variants, added after the original weapon list; the AI uses them too. |
| SHP-02 | Ship retrofitting | Refit existing ships to a newer design; Alt+U on the fleet screen. |
| SHP-03 | Ten ship designs | Humans can have 10 designs (the AI keeps 6). Classic screens switch between designs 1–6 and 7–10 with TAB. |
| SHP-04 | Fleet commanders | Commanders posted at stars: attack bonus, experience and death; Alt+K. |
| RAC-01 | Racial ships | One combat trait for each race that has no original racial bonus. |
| CBT-02 | Battle speed | Option for battle animation speed. |
| CBT-03 | Combat statistics | Battle log and per-empire totals; Races → Status → B. |
| CBT-01 | Battle AI | Tried retreat and pre-battle decline; both made the AI weaker, so neither was kept. Documented. |

## Technology

| ID | Feature | What it does |
|---|---|---|
| TEC-02 | Exclusive research | The first two techs of each tier exclude each other. |
| TEC-03 / TEC-06 | Rare and lost techs | Precursor vaults give research points and a rare tech that is not on the empire's own research list. |
| TEC-05 / TEC-07 | Synergies and advanced research | Five tech synergies; advanced levels beyond the original future techs. |
| UI-04 | Research comparison | The research screen shows the cost of every choice. |
| TEC-01 / TEC-04 | More techs, prototypes | **Deferred:** tech data comes from the original game files and needs an extension first. |

## Events and threats

| ID | Feature | What it does |
|---|---|---|
| EVT-01 | More random events | Six new text-only events; the original events are untouched. |
| EVT-02 | Space leviathans | Roaming monsters, built on the pirate-base mechanics. |
| EVT-04 | Rogue machines | Machine hives arrive in 2399 and spread. |
| EVT-05 | Pirate enclaves | Pirate bases that raid; fights against them are resolved automatically; the AI handles them. |
| EVT-06 / EVT-07 | Precursor vaults | Guarded vaults holding lost precursor technology. |
| EVT-03 | Ancient ruins | Covered by the Ancient Ruins trait and the derelict/station anomalies. |
| RAC-02 | Racial events | One event for each race. |

## Diplomacy and espionage

| ID | Feature | What it does |
|---|---|---|
| DIP-05 / DIP-01 | Diplomatic memory | Empires remember acts for a long time, weighted by personality; Races → Report → M lists them. |
| DIP-04 | Peace terms | Offer a planet in exchange for peace. |
| DIP-08 | Tech embargoes | Audience → Propose Treaty → Tech Embargo. |
| ESP-03 / ESP-04 | Counterintelligence and spy networks | Watch one rival closely; spy networks build up over time. |

## AI

| ID | Feature | What it does |
|---|---|---|
| AI-01 | Strategic AI | Combines fleets from several planets for an attack. In head-to-head tests it ended with 56 % of planets. |
| AI-02 / AI-04 | Personalities | The AI's original personality and objective now set its attack margin, treaty breaking, war declarations and use of spare industry. |
| AI-03 | Adaptive AI | Builds ships when a hostile fleet outgrows its own: +2 points head-to-head. |
| AI-05 | Ship-design AI | Picks the best of 6 designs by combat value: +3 points head-to-head in real battles. |
| AI-06 | Invasion planning | Pools fleets for invasions and plans troop counts from the exact ground-combat odds. |
| AI-07 | Fair AI | Difficulty without production, research or cost bonuses; the AI builds its own colony ships. |
| AI-08 | AI-vs-AI simulation | Runs all-AI games without a window: `-simturns N`. |
| AI-09 | External AI interface | The cmdline `state` command prints a machine-readable snapshot; example client in `tests/tools/ai_client_example.py`. |

## Interface

| ID | Feature | What it does |
|---|---|---|
| UI-01 | Galaxy map labels | Production, defense and supply label modes; Alt+O. |
| UI-06 | Turn history | Log of techs, planet changes, treaties and news; Races → Status → L. |
| UI-08 | Autosave history | Limit on how many autosaves are kept; Load Autosave menu in the classic interface. |
| UI-09 | Game presets | Three slots for custom game settings. |
| UI-10 | Game statistics | Line graphs over the whole game; Races → Status → H. |
| UI-11 | Achievements | Ten achievements, kept per user; Races → Status → A. |
| UI-12 | Scenarios | Six built-in setups under Custom Game → Scenario. |
| UI-13 | Challenge modes | Lone Wolf, Poor Start, Slow Science. |

Already in 1oom, so not rebuilt: planet and fleet dashboards (UI-02/03), colony notifications (UI-05), undo (UI-07), non-aggression pacts, joint wars and treaty sweeteners (DIP-02/03/07), espionage incidents and missions (DIP-06, ESP-01/02/05–08).

## Developer tools

- **`tests/tools/ui_shot.sh`:** screenshots of the classic interface without a window, driven by a key and click script.
- **`tests/tools/gen_saves.sh`:** generates the reference saves used to check that vanilla games are unchanged.
- **`tests/tools/ai_h2h.sh`:** head-to-head runs of the improved AI against the classic AI.
- **`-realbattles`:** AI-only games fight real tactical battles instead of auto-resolving them.
- **`-aiimproved`:** turns on the improved AI for chosen players.
- **Unit and self-check programs:** in `tests/` for traits, governor, projects, refit, diplomatic memory, history and ten-design saves.
- **Other scripts:** in `tests/tools/` for exploring saves, the star map and traits.

## Known gaps

- A tactical battle with more than 6 ship stacks per side (SHP-03) has not been played.
- **Bug in the original code:** the address sanitizer reports a memory read past the end of a table in `src/ui/cmdline/uiinput.c:241` when the cmdline main menu reads input after a game ends. Not fixed.
- Many features are marked "v1" in the roadmap: they cover the core of the wish, and possible extensions are listed in each feature file.
