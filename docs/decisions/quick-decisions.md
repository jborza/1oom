# Quick decisions (rapid Q&A, 2026-11-25)

Answers from the fast decision rounds. Each feature file's spec is written from these; anything not listed uses Claude's proposed defaults, marked ⚑ in the feature file.

## Foundations (ADR-0001)
- Rules switch: **one Rules-screen toggle per feature**.
- Rule settings: **stored in the save**, fixed at new-game time.
- With all new toggles off: **exactly vanilla** (same seed → same galaxy and AI moves).

## Galaxy
- PLN-01 planet traits: **defaults accepted** → specced.
- GAL-01 shapes: **all 8 in the first version**.
- GAL-02 larger galaxies: **~200 stars max** (new size, scrolling map).
- GAL-03/04 unique systems & anomalies: **popup with a choice** (2 options).
- GAL-05 hidden systems: **revealed by scanner tech**.

## Planets
- PLN-02 specialization: **player sets the focus** (Industrial/Research/Military/Growth/Balanced, ~10–15% bonus; Balanced = vanilla).
- PLN-03 planetary projects: **unlocked by tech**.

## Technology
- TEC-02 exclusive research: **paired techs** (researching one removes the other; still stealable/tradeable).
- TEC-01/03/06/07 tech content: **large** (~10 new per field, plus rare, lost and repeatable techs).

## Ships
- SHP-02 retrofitting: **derive a new design from an old one; old-design ships at a colony with a shipyard convert in one turn, paying the cost difference plus a small fee**.
- SHP-03 active designs: **10** (vanilla 6).
- SHP-03 ten designs (2026-12-02): **trailer block** for designs 7–10 (vanilla layout keeps 1–6), **per-game rule**, classic screens get **two pages**, **AI keeps 6 designs**.
- SHP-04 fleet commanders: **offered for hire occasionally, assigned to a fleet for a small combat bonus, gain XP, can die**.
- SHP-01 weapons: **fill gaps in existing tiers, all weapon types, existing visual effects; no new weapon mechanics**.

## Diplomacy and espionage
- DIP-05 personalities: **AIs remember what you did, weighted by personality; shown in diplomatic history**.
- DIP-04 peace terms: **cede planets, tech transfer, ceasefire period**. No reparations.
- Previously undecided: **joint wars and tech embargoes added** (new IDs DIP-07, DIP-08). **Territorial agreements and multi-turn events rejected.**
- ESP-* espionage: **policy only**: set a focus per empire (steal / sabotage / defend, with targeting); outcomes resolve automatically like vanilla. The 8 ESP features are delivered inside that model.

## Races (section 8)
- **Racial techs/ships** (RAC-01) and **racial events** (RAC-02) added.
- Rejected: custom race creator, new playable races, subfactions, biological adaptation, cultural evolution.

## Economy and events
- ECO-01 governor: **per planet, goal-based**: stop waste with ECO, fill factories, then the rest goes to a chosen goal (ships / tech / defense).
- ECO-04 supply lines: **combat penalty outside supply range**, no attrition.
- EVT-05 pirates: **pirate bases in empty systems that raid nearby colonies and transports; destroying a base gives loot/tech**.

## AI and UI
- AI-02/04 personalities: **extend the vanilla per-AI traits** so they change strategy.
- AI-07 difficulty: **new "Fair" level**, no bonuses; vanilla levels unchanged.
- AI-09 external AI: **extend the cmdline UI** (text state + text commands).
- UI-11/12/13 achievements, scenarios, challenges: **built-in list only**.

## Everything else
Not asked; Claude proposes defaults in each feature's spec, marked ⚑, for review when that feature comes up.
