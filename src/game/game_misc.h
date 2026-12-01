#ifndef INC_1OOM_GAME_MISC_H
#define INC_1OOM_GAME_MISC_H

#include "game.h"
#include "game_num.h"
#include "game_planet.h"
#include "game_types.h"
#include "types.h"

struct game_s;
struct empiretechorbit_s;

extern void game_update_have_reserve_fuel(struct game_s *g);
extern void game_update_maint_costs(struct game_s *g);
extern void game_update_production(struct game_s *g);
extern void game_update_total_research(struct game_s *g);
extern void game_update_eco_on_waste(struct game_s *g, int player_i, bool force_adjust);
extern void game_update_seen_by_orbit(struct game_s *g, player_id_t pi);
extern void game_update_within_range(struct game_s *g);
extern void game_update_reloc_dest(struct game_s *g);
extern void game_update_empire_contact(struct game_s *g);
extern void game_update_visibility(struct game_s *g);
extern void game_adjust_slider_group(int16_t *slidertbl, int slideri, int16_t value, int num, const uint16_t *locktbl);
extern void game_equalize_slider_group(int16_t *slidertbl, int num, const uint16_t *locktbl);
extern int game_get_min_dist(const struct game_s *g, int player_i, int planet_i);
extern int game_adjust_prod_by_special(int prod, planet_special_t special);
extern int game_get_pop_growth_max(const struct game_s *g, const planet_t *p, int max_pop3);
extern int game_get_pop_growth_for_eco(const struct game_s *g, const planet_t *p, int eco);
extern int game_adjust_prod_by_planet(const struct game_s *g, int prod, const planet_t *p, race_t race, planet_slider_i_t si);
extern int game_planet_focus_bonus(const struct game_s *g, const planet_t *p, planet_slider_i_t si);
/* ECO-03 empire policies */
/* ECO-04: true when the star is within supply range of one of the party's colonies (always true with the rule off or for monsters) */
extern bool game_planet_in_supply(const struct game_s *g, uint8_t pli, int party);
extern int game_supply_range(const struct game_s *g, player_id_t pi);
/* RAC-01 racial ship traits; NULL when the race has none (vanilla Mrrshan/Alkari bonuses stay as they are) */
extern const char *game_racial_ship_trait(const struct game_s *g, race_t race);
/* TEC-05 synergies */
extern int game_synergy_num(void);
extern const char *game_synergy_name(int i, char *buf, size_t bufsize);
extern bool game_synergy_have(const struct game_s *g, player_id_t pi, int i);
/* SHP-04 fleet commanders */
extern const char *game_commander_name(int name);
extern int game_commander_bonus(const struct game_s *g, player_id_t pi, uint8_t star);   /* attack bonus at that star */
extern void game_commanders_after_battle(struct game_s *g, player_id_t pi, uint8_t star, bool won);
extern void game_commanders_turn(struct game_s *g);
extern bool game_commander_move(struct game_s *g, player_id_t pi, int slot, uint8_t star);
/* PLN-03 planetary projects */
extern const char *game_project_name(int proj);
extern const char *game_project_effects(int proj);
extern bool game_project_available(const struct game_s *g, player_id_t pi, int proj);
extern bool game_project_build(struct game_s *g, uint8_t pli, int proj);
extern const char *game_policy_name(int pol);
extern const char *game_policy_effects(int pol);
extern int game_policy_bonus(const struct game_s *g, player_id_t pi, planet_slider_i_t si);
extern bool game_policy_set(struct game_s *g, player_id_t pi, int pol);
extern int game_get_tech_prod(const struct game_s *g, int prod, int slider, race_t race, const planet_t *p);
extern void game_print_prod_of_total(const struct game_s *g, player_id_t pi, int prod, char *buf, size_t bufsize);
extern bool game_xy_is_in_nebula(const struct game_s *g, int x, int y);
extern int game_calc_eta_ship(const struct game_s *g, int speed, int x0, int y0, int x1, int y1);
extern int game_calc_eta_trans(const struct game_s *g, int speed, int x0, int y0, int x1, int y1);
extern bool game_transport_dest_ok(const struct game_s *g, const planet_t *p, player_id_t api);
extern bool game_reloc_dest_ok(const struct game_s *g, uint8_t planet_i, player_id_t api);
extern void game_rng_step(struct game_s *g);
extern void game_turn_atmos_tform(struct planet_s *p);
extern void game_turn_soil_enrich(struct planet_s *p, int best_tform, bool advanced);
extern void game_ship_build_everywhere(struct game_s *g, player_id_t owner, uint8_t ship_i);
extern void game_ship_replace_everywhere(struct game_s *g, player_id_t owner, uint8_t replace_i, uint8_t ship_i);

static inline int game_planet_get_pop_oper_fact(const struct game_s *g, const struct planet_s *p)
{
    return game_num_factory_cost_fix ? p->pop_oper_fact : g->eto[p->owner].colonist_oper_factories;
}

/* terraforming max pop bonus for this planet (Toxic oceans halve it) */
static inline int game_planet_get_terraform_n(const struct empiretechorbit_s *e, const struct planet_s *p)
{
    int n = e->have_terraform_n;
    return (p->traits & PLANET_TRAIT_BIT(PLANET_TRAIT_TOXIC_OCEANS)) ? (n / 2) : n;
}

static inline int game_planet_get_fact_adj_cost(const struct game_s *g, const struct planet_s *p)
{
    const struct empiretechorbit_s *e = &g->eto[p->owner];
    int cost = (game_num_factory_cost_fix && (e->race != RACE_MEKLAR)) ? ((e->factory_cost * p->pop_oper_fact) / 2) : e->factory_adj_cost;
    if (p->traits & PLANET_TRAIT_BIT(PLANET_TRAIT_MINERAL_VEINS)) {
        cost -= cost / 4;
        if (cost < 1) { cost = 1; }
    }
    return cost;
}

#endif
