# Roadmap

Order and status of every feature in [feature-wishlist.md](feature-wishlist.md).
Each feature gets a file in [features/](features/) (from [_template.md](features/_template.md)) once planning on it starts.

**Statuses:** `exists?` (1oom already has something similar; confirm the gap first), `idea` (only in wishlist) → `options` (file drafted, waiting for your picks) → `decided` (picks made) → `specced` (spec approved, ready to code) → `building` → `done`.

No code is written for a feature before it is `specced`.

## Ordering principle

Ordered by technical dependency, not by excitement:

- **Phase 0** decides the rules switch, save format and testing approach. Every later feature depends on it.
- **Phase 1** adds quality-of-life features that do not change game rules.
- **Phase 2** adds new content that fits inside the original fixed limits (`PLANETS_MAX 108`, `NUM_SHIPDESIGNS 6`, the existing tech tables).
- **Phase 3** raises those limits. That touches save format, AI and UI arrays everywhere.
- **Phase 4** adds new strategic systems.

Each mechanic's AI support is planned in the same phase as the mechanic, not deferred.

## Phase 0 — Foundations

| ID | Feature | Status | Notes |
|---|---|---|---|
| ADR-0001 | Rulesets and save compatibility | decided | [decisions/0001-rulesets-and-saves.md](decisions/0001-rulesets-and-saves.md) |
| AI-08 | AI-vs-AI simulation | done | Needed early as the balance/regression harness for everything after. |

## Phase 1 — Quality of life (no rule changes)

| ID | Feature | Status | Notes |
|---|---|---|---|
| UI-08 | Auto-save history | done | |
| UI-09 | Custom game presets | done | |
| CBT-02 | Battle speed controls | done | |
| UI-02 | Planet management dashboard | exists | Vanilla Planets screen (`uiplanets.c`); with ECO-01 governors, PLN-02 focus and PLN-03 projects shown on the starmap. |
| UI-03 | Fleet management dashboard | exists | Vanilla Fleets screen (`uifleet.c`); SHP-02 refit added via Alt+U. |
| UI-04 | Research comparison | done | Costs of all choices shown. |
| UI-05 | Colony notifications | exists | Vanilla message filters (UI Options → Add-ons → Message Filter). |
| UI-01 | Improved galaxy map | done (v1) | Production, Defense and Supply label modes (Alt+O). [features/UI-01-galaxy-map.md](features/UI-01-galaxy-map.md) |
| UI-10 | Game statistics | done | Races → Status → H: line graphs over the whole game; history saved after the end mark. |
| UI-06 | Turn history | done (v1) | Log of techs, planet changes, treaties and news; Races → Status → L. [features/UI-06-turn-history.md](features/UI-06-turn-history.md) |
| UI-07 | Undo planned orders | exists | Vanilla Undo slot saved before each turn (`undo` option, load slot 8). Finer-grained undo not planned. |
| CBT-03 | Combat statistics | done | Battle log and per-empire totals; Races → Status → B. [features/CBT-03-combat-statistics.md](features/CBT-03-combat-statistics.md) |
| ECO-02 | Production presets | done | |

## Phase 2 — New content within original limits

| ID | Feature | Status | Notes |
|---|---|---|---|
| GAL-01 | Galaxy shapes | done | Same star counts; new placement in `game_new.c`. |
| PLN-01 | More planet traits | done | [features/PLN-01-planet-traits.md](features/PLN-01-planet-traits.md) |
| GAL-03 | Unique star systems | done | Part of the Planet Traits rule. |
| GAL-04 | Exploration anomalies | done | Derelict, probe, station; yes/no choice. |
| EVT-01 | Additional random events | done (v1) | Six text-only events; vanilla events untouched. |
| EVT-02 | Space monsters | done (v1) | Roaming space leviathans on the pirate-base mechanics. [features/EVT-02-space-leviathans.md](features/EVT-02-space-leviathans.md) |
| EVT-07 | Multiple Orion-like mysteries | done (v1) | Guarded precursor vaults with lost-tech rewards. [features/EVT-07-precursor-vaults.md](features/EVT-07-precursor-vaults.md) |
| SHP-02 | Ship retrofitting | done | **High priority.** |
| SHP-01 | Additional weapons | done (v1) | Five heavy variants appended after the vanilla table; the AI swaps them in after its normal pick. [features/SHP-01-extra-weapons.md](features/SHP-01-extra-weapons.md) |
| ECO-01 | Colony governor | done | |
| ECO-05 | Colony development automation | done via ECO-01 | The governor switches from factories to its goal when they are full. |
| PLN-02 | Planet specialization | done | |
| PLN-03 | Planetary projects | done (v1) | Four tech-unlocked projects bought from the reserve; Alt+B. [features/PLN-03-planetary-projects.md](features/PLN-03-planetary-projects.md) |
| CBT-01 | Improved battle AI | tried, nothing kept | Retreat and pre-battle decline both made the AI weaker; see feature file. |
| AI-05 | Stronger ship-design AI | done | Best-of-6 by combat value; +3 pts head-to-head in real battles. |
| AI-06 | Better invasion planning | done (improved with AI-01) | AIs rarely invade at all; see feature file. |

## Phase 3 — Raising original limits

| ID | Feature | Status | Notes |
|---|---|---|---|
| SHP-03 | More active ship designs | deferred | `NUM_SHIPDESIGNS` (6) sizes arrays stored in every save (orbits, fleets, ship counts). 10 needs a save-format version bump with a converter, plus every 6-slot screen. |
| GAL-02 | Larger galaxies | done | Gigantic: 192 stars. |
| GAL-05 | Hidden star systems | done (v1) | 1 in 10 dark stars, revealed by exploring, scanner coverage or range-7 scanners. [features/GAL-05-hidden-stars.md](features/GAL-05-hidden-stars.md) |
| TEC-01 | More technologies | idea | |
| TEC-05, TEC-07 | Tech combinations, repeatable research | done (v1) | Five synergies. Repeatable research is vanilla (future techs to level 100); advanced levels only add past that. [features/TEC-advanced-research.md](features/TEC-advanced-research.md) |
| TEC-02 | Exclusive research | done (v1) | First two techs of each tier exclude each other. [features/TEC-02-exclusive-research.md](features/TEC-02-exclusive-research.md) |
| TEC-03, 06 | Rare and lost techs | done via EVT-07 | Precursor vaults give lost knowledge (RP) and a rare tech that is not on the empire's own research list. |
| TEC-01, 04 | More technologies, prototypes | deferred | Tech names, groups and effects come from the original data files (`gaux` tech tables); new techs need a data extension first. |

## Phase 4 — New systems

| ID | Feature | Status | Notes |
|---|---|---|---|
| DIP-05 | Diplomatic personalities | done (v1) | Lasting memory weighted by personality; Races → Report → M. [features/DIP-05-diplomatic-memory.md](features/DIP-05-diplomatic-memory.md) |
| DIP-01 | Diplomatic history | done via DIP-05 | The memory panel lists each empire's remembered acts. |
| DIP-03 | Non-aggression pacts | exists | Vanilla treaty. |
| DIP-07 | Joint wars | exists | Vanilla audience "Declaration of War on Another Race"; allies join wars. |
| DIP-08 | Tech embargoes | done (v1) | Audience → Propose Treaty → Tech Embargo. [features/DIP-08-tech-embargoes.md](features/DIP-08-tech-embargoes.md) |
| DIP-02 | Better treaty negotiations | exists | Vanilla sweeteners (BC or tech when the AI hesitates); DIP-04 adds planets for peace, DIP-08 adds embargoes. |
| DIP-04 | Peace terms | done (v1) | Cede a planet for peace; tech transfer and ceasefire are vanilla. [features/DIP-04-peace-terms.md](features/DIP-04-peace-terms.md) |
| DIP-06 | Espionage-driven incidents | exists / DIP-05 | Vanilla: caught or framed spies hurt relations; DIP-05 makes them lasting. |
| ESP-03, ESP-04 | Counterintelligence focus, spy networks | done (v1) | Watch one rival; networks build over time. ESP-05 targeting exists in vanilla. [features/ESP-spy-networks.md](features/ESP-spy-networks.md) |
| ESP-01 | Intelligence reports | exists | Vanilla empire report; plus UI-10 history, CBT-03 battles and DIP-05 memory panel. |
| ESP-02, 06, 07, 08 | Spy missions, disinformation, recon ships, covert ops | exists | Vanilla: sabotage (factories, bases, incite revolt), framing other empires, scouts and scanners. Policy-level control added by ESP-03/04. |
| AI-01 | Improved strategic AI | done (first step) | Fleet concentration: 56 % of planets head-to-head. |
| AI-07 | Difficulty without bonuses | done | The fair AI builds its own colony ships. |
| AI-02, AI-04 | AI personalities, specialized profiles | done (v1) | Vanilla traits set attack margin, treaty breaking, war declarations, spare-industry use. [features/AI-02-personalities.md](features/AI-02-personalities.md) |
| AI-09 | External AI interface | done (v1) | cmdline `state` snapshot + example client. [features/AI-09-external-ai.md](features/AI-09-external-ai.md) |
| AI-03 | Adaptive AI | done (v1) | Improved AI builds ships when a hostile fleet outgrows its own: +2 pts head-to-head. [features/AI-03-adaptive-ai.md](features/AI-03-adaptive-ai.md) |
| ECO-03 | Empire-wide policies | done (v1) | Six policies, 10-year lock, Alt+E; AI picks by objective. [features/ECO-03-empire-policies.md](features/ECO-03-empire-policies.md) |
| ECO-04 | Supply lines | done (v1) | −1 attack/defense outside half fuel range of a colony; planet box shows NO SUPPLY. [features/ECO-04-supply-lines.md](features/ECO-04-supply-lines.md) |
| SHP-04 | Fleet commanders | done (v1) | Commanders posted at stars: attack bonus, XP, death; Alt+K. [features/SHP-04-fleet-commanders.md](features/SHP-04-fleet-commanders.md) |
| EVT-05 | Pirate enclaves | done (v1) | **High priority.** See feature file. |
| EVT-03 | Ancient ruins | done via PLN-01 / GAL-04 | Ancient Ruins trait (tech on colonizing) and derelict/station anomalies. |
| EVT-04 | Rogue AI civilizations | done (v1) | Machine hives that arrive in 2399 and spread; built on pirate bases. [features/EVT-04-rogue-machines.md](features/EVT-04-rogue-machines.md) |
| EVT-06 | Precursors | done via EVT-07 | Precursor vaults hold lost precursor knowledge. |
| UI-11 | Achievements | done (v1) | Ten built-in achievements kept per user; Races → Status → A. [features/UI-11-achievements.md](features/UI-11-achievements.md) |
| UI-13 | Challenge modes | done (v1) | Lone Wolf, Poor Start, Slow Science. [features/UI-13-challenge-modes.md](features/UI-13-challenge-modes.md) |
| UI-12 | Scenarios | done (v1) | Six built-in setups under Custom Game → Scenario. [features/UI-12-scenarios.md](features/UI-12-scenarios.md) |
| RAC-01 | Racial techs and ships | done (v1, ship traits) | One combat trait per race without a vanilla bonus. [features/RAC-01-racial-ships.md](features/RAC-01-racial-ships.md) |
| RAC-02 | Racial events | done (v1) | One event per race. [features/RAC-02-racial-events.md](features/RAC-02-racial-events.md) |

## Scope changes

Resolved 2026-11-25 (see [decisions/quick-decisions.md](decisions/quick-decisions.md)):
- Races: RAC-01 racial techs/ships and RAC-02 racial events added (Phase 4).
- Joint wars (DIP-07) and tech embargoes (DIP-08) added (Phase 4); territorial agreements and multi-turn events rejected.
