# 1oom Personal Fork — Feature Wishlist

**Status:** Wishlist complete (2026-11-23)  
**Source:** Decisions made in this conversation.  
**Recommended repository location:** `docs/feature-wishlist.md`  
**Purpose:** Record the agreed feature scope without prematurely fixing implementation details, milestones, or estimates.

## Conventions

- **Accepted** = explicitly requested by the project owner.
- **Rejected** = explicitly declined; excluded from scope.
- **High priority** = explicitly emphasized by the project owner, not an implementation sequence.
- **Unselected** = offered in discussion but never accepted; excluded from this wishlist.
- Stable feature IDs (`GAL-01`, etc.) should be preserved as the document evolves.
- Related features may share an implementation, but keep separate IDs for tracking.
- This file captures requirements at a feature-concept level. Detailed behavior, balance and acceptance criteria belong in later specifications.

## 01. Galaxy generation and exploration

| ID | Accepted feature | Notes |
|---|---|---|
| GAL-01 | Galaxy shapes | Alternative placement algorithms: Classic, Elliptical, Spiral, Ring, Clusters, Irregular, Barred Spiral, Twin Galaxies. Include adjustable parameters, deterministic seeds, galaxy preview, and playability validation. Preserve original generation as Classic mode. |
| GAL-02 | Larger galaxies | Expand the maximum number of stars; precise limits TBD. |
| GAL-03 | Unique star systems | Rare systems with distinctive properties or rewards. |
| GAL-04 | Exploration anomalies | Discoverable anomalies with possible events or rewards. |
| GAL-05 | Hidden star systems | Systems revealed through exploration or improved detection. |

**Rejected:** Planetary moons; galactic geography (nebula/radiation belt/hazard mechanics as a new strategic system).

## 02. Planets, colonization, and terraforming

| ID | Accepted feature | Notes |
|---|---|---|
| PLN-01 | More planet traits | Extend existing planet characteristics. |
| PLN-02 | Planet specialization | Designate or develop colonies for different production purposes. |
| PLN-03 | Planetary projects | Major colony investments with durable benefits; exact mechanics TBD. |

**Rejected:** Additional terraforming stages; orbital infrastructure; depletable resources.

## 03. Technology and research

| ID | Accepted feature | Notes |
|---|---|---|
| TEC-01 | More technologies | Expand existing technology content. |
| TEC-02 | Mutually exclusive research choices | Research decisions may lock out alternative options. |
| TEC-03 | Rare technologies | Technologies outside ordinary availability. |
| TEC-04 | Technology prototypes | Experimental technology with limitations or drawbacks. |
| TEC-05 | Technology combinations | Synergies enabled by possessing combinations of technologies. |
| TEC-06 | Lost technology | Exceptional discoveries, potentially connected to precursor content. |
| TEC-07 | Repeatable late-game research | Research beyond the normal technology tree. |

## 04. Ship design and fleet management

| ID | Accepted feature | Notes |
|---|---|---|
| SHP-01 | Additional weapons | Extend ship weapon selection. |
| SHP-02 | Ship retrofitting | **High priority.** Upgrade existing ships instead of scrapping and rebuilding them. |
| SHP-03 | More active ship designs | Increase the number of simultaneously active designs. |
| SHP-04 | Fleet commanders | Commanders providing fleet-related effects; details TBD. |

**Rejected:** Carriers and fighters; specialized ship roles.

## 05. Tactical space combat

| ID | Accepted feature | Notes |
|---|---|---|
| CBT-01 | Improved battle AI | Better tactical decision-making. |
| CBT-02 | Battle speed controls | Control or accelerate combat animations. |
| CBT-03 | Combat statistics | Report combat outcomes and performance. |

**Rejected:** Tactical objectives; environmental hazards; subsystem damage; boarding and capture; retreat destination controls; expanded planetary defense options.

## 06. Diplomacy and interstellar politics

| ID | Accepted feature | Notes |
|---|---|---|
| DIP-01 | Diplomatic history | Record significant diplomatic actions and changes. |
| DIP-02 | Better treaty negotiations | More meaningful negotiation options. |
| DIP-03 | Non-aggression pacts | Formal diplomatic agreement. |
| DIP-04 | Peace terms | Negotiable conditions for ending wars. |
| DIP-05 | Diplomatic personalities | **High priority.** Distinctive, persistent diplomatic behaviors. |
| DIP-06 | Espionage-driven incidents | Espionage can trigger diplomatic consequences. |
| DIP-07 | Joint wars | Negotiate coordinated wars against a common enemy. Added 2026-11-25. |
| DIP-08 | Technology embargoes | Ask allies to stop trading tech with an empire. Added 2026-11-25. |

**Rejected:** Federation system.

**Rejected (2026-11-25):** Territorial agreements.

## 07. Espionage and intelligence

All eight proposals accepted.

| ID | Accepted feature | Notes |
|---|---|---|
| ESP-01 | Intelligence reports | Improved reports about other empires. |
| ESP-02 | Spy missions | New missions including sabotage. |
| ESP-03 | Counterintelligence policies | Direct defensive efforts against specific adversaries. |
| ESP-04 | Spy networks | Develop infiltration over time. |
| ESP-05 | Technology theft targeting | Target fields or specific technologies. |
| ESP-06 | Disinformation | Mislead opposing empires. |
| ESP-07 | Reconnaissance ships | Ships used for intelligence gathering. |
| ESP-08 | Covert planetary operations | Support rebellions or other covert activities. |

## 08. Races and empire identity

| ID | Accepted feature | Notes |
|---|---|---|
| RAC-01 | Racial technologies and ships | A few unique techs, hull bonuses or components per existing race. Added 2026-11-25. |
| RAC-02 | Racial events | Events specific to individual races. Added 2026-11-25. |

**Rejected:** Additional playable races; race subfactions; custom race creator; biological adaptation; cultural evolution.

## 09. Economy and logistics

| ID | Accepted feature | Notes |
|---|---|---|
| ECO-01 | Colony governor | Automate routine colony allocations and management. |
| ECO-02 | Production presets | Reusable production configurations. |
| ECO-03 | Empire-wide policies | Strategic empire-wide economic or administrative choices. |
| ECO-04 | Supply lines | Introduce fleet logistical support mechanics. |
| ECO-05 | Colony development automation | Automate adjustments as colonies complete development goals. |

## 10. Random events and galactic threats

| ID | Accepted feature | Notes |
|---|---|---|
| EVT-01 | Additional random events | More event variety. |
| EVT-02 | Space monsters | Additional hostile or unusual space entities. |
| EVT-03 | Ancient ruins | Ruins and discoverable ancient content. |
| EVT-04 | Rogue AI civilizations | Machine civilizations appearing in the galaxy. |
| EVT-05 | Pirate enclaves | **High priority.** Pirate factions/enclaves. |
| EVT-06 | Precursor civilizations | Connected explicitly to rare technology discoveries (`TEC-03`, `TEC-06`). |
| EVT-07 | Multiple Orion-like mysteries | Multiple distinct mysteries, each with a unique Guardian and reward. |

**Rejected:** Galactic pandemics; environmental changes; galactic crisis.

**Rejected (2026-11-25):** Multi-turn events.

## 11. AI opponents and difficulty

All nine proposals accepted.

| ID | Accepted feature | Notes |
|---|---|---|
| AI-01 | Improved strategic AI | Better expansion, research, and fleet coordination. |
| AI-02 | AI personalities | Different strategic dispositions. |
| AI-03 | Adaptive AI | Respond to the opponent's strategy. |
| AI-04 | Specialized AI profiles | Configurable AI approaches. |
| AI-05 | Stronger ship-design AI | Better ship component selection. |
| AI-06 | Better invasion planning | Coordinate invasion fleets and transports. |
| AI-07 | Difficulty without bonuses | Increase difficulty through decisions rather than extra resources. |
| AI-08 | AI-vs-AI simulation | Unattended games for testing and balancing. |
| AI-09 | External AI interface | Expose game observations and actions to alternative agents. |

## 12. User interface, quality of life, and replayability

All proposals accepted except mod support.

| ID | Accepted feature | Notes |
|---|---|---|
| UI-01 | Improved galaxy map | Filters and informative overlays. |
| UI-02 | Planet management dashboard | Consolidated colony information. |
| UI-03 | Fleet management dashboard | Consolidated fleet information. |
| UI-04 | Research comparison | Compare research choices and costs. |
| UI-05 | Colony notifications | Configurable colony alerts. |
| UI-06 | Turn history | Review previous-turn events and decisions. |
| UI-07 | Undo planned orders | Undo changes before advancing a turn. |
| UI-08 | Auto-save history | Multiple historical autosaves. |
| UI-09 | Custom game presets | Reuse new-game configurations. |
| UI-10 | Game statistics | Historical empire statistics. |
| UI-11 | Achievements | In-game achievements or challenges. |
| UI-12 | Custom scenarios | Preset game situations. |
| UI-13 | Challenge modes | Games with special restrictions or objectives. |

**Rejected:** Mod support.

## Next use of this wishlist

- Treat the **Accepted** entries as the scope baseline.
- Scope additions require an explicit decision and a new stable ID.
- When specifying a feature, reference its ID, define behavior, UI, AI implications, save compatibility, balancing, and acceptance tests.
- Group work by technical dependencies only after inspecting the fork's current code.
- No deadlines, estimates, implementation order, or exact numerical balancing values have been approved.
