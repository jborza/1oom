#include "config.h"

#include <stdio.h>
#include <string.h>

#include "uiempirestats.h"
#include "comp.h"
#include "game.h"
#include "game_planet.h"
#include "game_diplo.h"
#include "game_misc.h"
#include "game_str.h"
#include "game_stat.h"
#include "lib.h"
#include "uidefs.h"
#include "util.h"

/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */

int ui_cmd_empirestats(struct game_s *g, int api, struct input_token_s *param, int num_param, void *var)
{
    struct game_stats_s st[1];
    int maxlen = 0;
    char fmt[10];
    printf("%s | %s: %i\n", game_str_ra_stats, game_str_year, g->year + YEAR_BASE);
    game_stats_all(g, api, st);
    for (int i = 0; i < st->num; ++i) {
        int len;
        player_id_t pi;
        const empiretechorbit_t *e;
        pi = st->p[i];
        e = (&g->eto[pi]);
        len = strlen(game_str_tbl_race[e->race]);
        SETMAX(maxlen, len);
    }
    lib_sprintf(fmt, sizeof(fmt), "%%-%is", maxlen);
    printf(fmt, "");
    puts("   Fleet Tech  Prod  Pop Planets Total");
    for (int i = 0; i < st->num; ++i) {
        player_id_t pi;
        const empiretechorbit_t *e;
        pi = st->p[i];
        e = (&g->eto[pi]);
        printf(fmt, game_str_tbl_race[e->race]);
        for (int s = 0; s < 6; ++s) {
            printf("   %3u", st->v[s][i]);
        }
        putchar('\n');
    }
    return 0;
}

/* UI-10: one row per recorded year, one column per known empire */
int ui_cmd_empirehistory(struct game_s *g, int api, struct input_token_s *param, int num_param, void *var)
{
    const struct game_history_s *h = &(g->hist);
    player_id_t tbl_p[PLAYER_NUM];
    int num = 0, stat = -1;
    if (num_param > 0) {
        if (param[0].type != INPUT_TOKEN_NUMBER) {
            return -1;
        }
        stat = param[0].data.num;
        if ((stat < 0) || (stat >= GAME_HISTORY_STATS)) {
            return -1;
        }
    }
    for (player_id_t pi = PLAYER_0; pi < g->players; ++pi) {
        if ((pi == api) || BOOLVEC_IS1(g->eto[api].contact, pi)) {
            tbl_p[num++] = pi;
        }
    }
    printf("Year ");
    for (int i = 0; i < num; ++i) {
        printf(" %8.8s", game_str_tbl_race[g->eto[tbl_p[i]].race]);
    }
    putchar('\n');
    for (int r = 0; r < h->num; ++r) {
        printf("%4i ", h->year0 + r * h->step + YEAR_BASE);
        for (int i = 0; i < num; ++i) {
            int v = 0;
            if (stat >= 0) {
                v = h->v[r][tbl_p[i]][stat];
            } else {
                for (int s = 0; s < GAME_HISTORY_STATS; ++s) {
                    v += h->v[r][tbl_p[i]][s];
                }
            }
            printf(" %8i", v);
        }
        putchar('\n');
    }
    return 0;
}

/* ECO-03 */
int ui_cmd_empirepolicy(struct game_s *g, int api, struct input_token_s *param, int num_param, void *var)
{
    const empiretechorbit_t *e = &(g->eto[api]);
    if (!g->rules_policies) {
        puts("Empire policies are off in this game");
        return 0;
    }
    if (num_param > 0) {
        if ((param[0].type != INPUT_TOKEN_NUMBER) || (param[0].data.num < 0) || (param[0].data.num >= EMPIRE_POLICY_NUM)) {
            return -1;
        }
        if (!game_policy_set(g, api, param[0].data.num)) {
            printf("Cannot change the policy now\n");
        }
    }
    printf("Policy: %s (%s)", game_policy_name(e->policy), game_policy_effects(e->policy));
    if (e->policy_lock > 0) {
        printf(", locked for %i more years", e->policy_lock);
    }
    putchar('\n');
    return 0;
}

/* DIP-05 */
int ui_cmd_dipmemory(struct game_s *g, int api, struct input_token_s *param, int num_param, void *var)
{
    const struct game_dipmem_s *dm = &(g->dipmem);
    if (!g->rules_dipmemory) {
        puts("Diplomatic memory is off in this game");
        return 0;
    }
    for (player_id_t pi = PLAYER_0; pi < g->players; ++pi) {
        if ((pi == api) || BOOLVEC_IS0(g->eto[api].contact, pi)) {
            continue;
        }
        printf("%s (%s) remembers %+i\n", game_str_tbl_race[g->eto[pi].race], game_str_tbl_trait1[g->eto[pi].trait1], dm->mem[pi][api]);
        for (int i = 0; i < dm->num[pi][api]; ++i) {
            const struct game_dipmem_event_s *ev = &(dm->ev[pi][api][i]);
            printf("  %i: you %s (%+i)\n", ev->year + YEAR_BASE, game_diplo_memory_event_str(ev->dtype, ev->v), ev->v);
        }
    }
    return 0;
}

/* ESP-03/04 */
int ui_cmd_spynet(struct game_s *g, int api, struct input_token_s *param, int num_param, void *var)
{
    empiretechorbit_t *e = &(g->eto[api]);
    if (!g->rules_spynet) {
        puts("Spy networks are off in this game");
        return 0;
    }
    if (num_param > 0) {
        int n;
        if (param[0].type != INPUT_TOKEN_NUMBER) {
            return -1;
        }
        n = param[0].data.num;
        if ((n < 0) || (n > g->players) || (n == (api + 1)) || ((n > 0) && BOOLVEC_IS0(e->contact, n - 1))) {
            return -1;
        }
        e->spy_watch = n;
    }
    for (player_id_t pi = PLAYER_0; pi < g->players; ++pi) {
        if ((pi == api) || BOOLVEC_IS0(e->contact, pi)) {
            continue;
        }
        printf("%i %-10s our network %3i%%, their network %3i%%%s\n", pi + 1, game_str_tbl_race[g->eto[pi].race],
               g->spynet[api][pi], g->spynet[pi][api], (e->spy_watch == (pi + 1)) ? "  (watched)" : "");
    }
    return 0;
}

/* CBT-03 */
static const char *ui_battle_party_name(const struct game_s *g, int party)
{
    static const char *monsters[] = { "Space Crystal", "Space Amoeba", "Guardian" };
    if (party < PLAYER_NUM) {
        return game_str_tbl_race[g->eto[party].race];
    }
    party -= PLAYER_NUM;
    return (party < 3) ? monsters[party] : "?";
}

int ui_cmd_battles(struct game_s *g, int api, struct input_token_s *param, int num_param, void *var)
{
    const struct game_battlelog_s *bl = &(g->battlelog);
    int shown = 0;
    puts("Empire      Battles  Won  Ships lost  Ships destroyed");
    for (player_id_t pi = PLAYER_0; pi < g->players; ++pi) {
        if ((pi != api) && BOOLVEC_IS0(g->eto[api].contact, pi)) {
            continue;
        }
        printf("%-10s %8u %4u %11u %16u\n", game_str_tbl_race[g->eto[pi].race], bl->fought[pi], bl->won[pi], bl->ships_lost[pi], bl->ships_killed[pi]);
    }
    for (int i = 0; (i < bl->num) && (shown < 15); ++i) {
        const struct game_battle_rec_s *r = &(bl->rec[i]);
        if ((r->att != api) && (r->def != api) && (!BOOLVEC_IS1(g->planet[r->planet].explored, api))) {
            continue;   /* battles you would not have heard of */
        }
        printf("%i %-12s %s (%u->%u) vs %s (%u->%u, bases %u->%u): %s won\n", r->year + YEAR_BASE, g->planet[r->planet].name,
               ui_battle_party_name(g, r->att), r->att_before, r->att_after,
               ui_battle_party_name(g, r->def), r->def_before, r->def_after, r->bases_before, r->bases_after,
               ui_battle_party_name(g, r->winner));
        ++shown;
    }
    return 0;
}

/* PLN-03 */
int ui_cmd_planet_project(struct game_s *g, int api, struct input_token_s *param, int num_param, void *var)
{
    uint8_t pli = g->planet_focus_i[api];
    planet_t *p = &(g->planet[pli]);
    if (!g->rules_projects) {
        puts("Planetary projects are off in this game");
        return 0;
    }
    if (num_param > 0) {
        if ((param[0].type != INPUT_TOKEN_NUMBER) || (p->owner != api)) {
            return -1;
        }
        if (!game_project_build(g, pli, param[0].data.num)) {
            puts("Cannot build that here now (locked, already built or not enough reserve)");
        }
    }
    printf("%s: %s", p->name, (p->project != PLANET_PROJECT_NONE) ? game_project_name(p->project) : "no project");
    if (p->project != PLANET_PROJECT_NONE) {
        printf(" (%s)", game_project_effects(p->project));
    }
    printf("; reserve %u BC, available:", g->eto[api].reserve_bc);
    for (int i = 1; i < PLANET_PROJECT_NUM; ++i) {
        if (game_project_available(g, api, i)) {
            printf(" %i %s", i, game_project_name(i));
        }
    }
    putchar('\n');
    return 0;
}

/* AI-09: machine-readable state for external programs; only what player api may know */
static void ui_state_word(const char *key, const char *str)
{
    printf(" %s=", key);
    for (; *str; ++str) {
        putchar(((*str == ' ') || (*str == '=')) ? '_' : *str);
    }
}

static void ui_state_ships(const shipcount_t *ships, int num)
{
    printf(" ships=");
    for (int i = 0; i < num; ++i) {
        printf("%s%u", i ? "," : "", ships[i]);
    }
}

int ui_cmd_state(struct game_s *g, int api, struct input_token_s *param, int num_param, void *var)
{
    const empiretechorbit_t *e = &(g->eto[api]);
    const shipresearch_t *srd = &(g->srd[api]);
    printf("game year=%i player=%i players=%i stars=%i", g->year + YEAR_BASE, api, g->players, g->galaxy_stars);
    ui_state_word("race", game_str_tbl_race[e->race]);
    printf(" reserve=%u tax=%i security=%i fuel_range=%i scanner_range=%i production=%u research=%u\n",
           e->reserve_bc, e->tax, e->security, e->fuel_range, e->scanner_range, e->total_production_bc, e->total_research_bc);
    for (tech_field_t f = 0; f < TECH_FIELD_NUM; ++f) {
        printf("tech");
        ui_state_word("field", game_str_tbl_te_field[f]);
        printf(" level=%i slider=%i researching=%i\n", e->tech.percent[f], e->tech.slider[f], e->tech.project[f]);
    }
    for (int i = 0; i < e->shipdesigns_num; ++i) {
        const shipdesign_t *sd = &(srd->design[i]);
        printf("design id=%i", i);
        ui_state_word("name", sd->name);
        ui_state_word("hull", game_str_tbl_st_hull[sd->hull]);
        printf(" cost=%i count=%u\n", sd->cost, srd->shipcount[i]);
    }
    for (player_id_t pi = PLAYER_0; pi < g->players; ++pi) {
        if ((pi == api) || BOOLVEC_IS0(e->contact, pi)) {
            continue;
        }
        printf("contact player=%i", pi);
        ui_state_word("race", game_str_tbl_race[g->eto[pi].race]);
        ui_state_word("treaty", game_str_tbl_ra_treaty[e->treaty[pi]]);
        printf(" relation=%i trade=%i spies=%i\n", e->relation1[pi], e->trade_bc[pi], e->spies[pi]);
    }
    for (int i = 0; i < g->galaxy_stars; ++i) {
        const planet_t *p = &(g->planet[i]);
        bool explored = BOOLVEC_IS1(p->explored, api);
        if (game_planet_hidden(g, i, api)) {
            continue;   /* GAL-05 */
        }
        printf("planet id=%i", i);
        ui_state_word("name", p->name);
        printf(" x=%i y=%i explored=%i", p->x, p->y, explored ? 1 : 0);
        if (p->owner == api) {
            printf(" owner=%i type=%i maxpop=%i pop=%i factories=%i bases=%i prod=%i ship=%i def=%i ind=%i eco=%i tech=%i build=%i",
                   api, p->type, p->max_pop3, p->pop, p->factories, p->missile_bases, p->prod_after_maint,
                   p->slider[PLANET_SLIDER_SHIP], p->slider[PLANET_SLIDER_DEF], p->slider[PLANET_SLIDER_IND], p->slider[PLANET_SLIDER_ECO], p->slider[PLANET_SLIDER_TECH], p->buildship);
        } else {
            const seen_t *s = &(g->seen[api][i]);
            if (explored) {
                printf(" type=%i maxpop=%i", p->type, p->max_pop3);
            }
            if (s->owner != PLAYER_NONE) {
                printf(" owner=%i seen_pop=%i seen_bases=%i", s->owner, s->pop, s->bases);
            }
        }
        printf(" in_range=%i\n", BOOLVEC_IS1(p->within_srange, api) ? 1 : 0);
        for (player_id_t pi = PLAYER_0; pi < g->players; ++pi) {
            const shipcount_t *os = g->eto[pi].orbit[i].ships;
            bool any = false;
            if ((pi != api) && BOOLVEC_IS0(p->within_srange, api)) {
                continue;
            }
            for (int j = 0; j < g->eto[pi].shipdesigns_num; ++j) {
                any |= (os[j] != 0);
            }
            if (any) {
                printf("orbit planet=%i owner=%i", i, pi);
                ui_state_ships(os, g->eto[pi].shipdesigns_num);
                putchar('\n');
            }
        }
    }
    for (int i = 0; i < g->enroute_num; ++i) {
        const fleet_enroute_t *r = &(g->enroute[i]);
        if ((r->owner != api) && BOOLVEC_IS0(r->visible, api)) {
            continue;
        }
        printf("fleet id=%i owner=%i x=%i y=%i speed=%i", i, r->owner, r->x, r->y, r->speed);
        if (r->owner == api) {
            printf(" dest=%i", r->dest);
        }
        ui_state_ships(r->ships, g->eto[r->owner].shipdesigns_num);
        putchar('\n');
    }
    for (int i = 0; i < g->transport_num; ++i) {
        const transport_t *t = &(g->transport[i]);
        if ((t->owner != api) && BOOLVEC_IS0(t->visible, api)) {
            continue;
        }
        printf("transport id=%i owner=%i x=%i y=%i", i, t->owner, t->x, t->y);
        if (t->owner == api) {
            printf(" dest=%i pop=%i", t->dest, t->pop);
        }
        putchar('\n');
    }
    puts("end");
    return 0;
}

/* UI-06 */
int ui_cmd_turnlog(struct game_s *g, int api, struct input_token_s *param, int num_param, void *var)
{
    const struct game_turnlog_s *tl = &(g->turnlog);
    for (int i = 0; i < tl->num; ++i) {
        if (tl->e[i].mask & (1 << api)) {
            printf("%i: %s\n", tl->e[i].year + YEAR_BASE, tl->e[i].text);
        }
    }
    return 0;
}

/* UI-11 */
int ui_cmd_achievements(struct game_s *g, int api, struct input_token_s *param, int num_param, void *var)
{
    for (int i = 0; i < GAME_ACHIEVEMENT_NUM; ++i) {
        int y = game_achievement_year(i);
        printf("[%c] %-22s %s", y ? 'x' : ' ', game_achievement_name(i), game_achievement_desc(i));
        if (y) {
            printf(" (%i)", y);
        }
        putchar('\n');
    }
    return 0;
}

/* SHP-04 */
int ui_cmd_commanders(struct game_s *g, int api, struct input_token_s *param, int num_param, void *var)
{
    if (!(g->evn.rules3 & GAME_RULES3_COMMANDERS)) {
        puts("Fleet commanders are off in this game");
        return 0;
    }
    if (num_param > 0) {
        if ((param[0].type != INPUT_TOKEN_NUMBER) || (param[0].data.num < 1) || (param[0].data.num > GAME_COMMANDERS_PER_EMPIRE)
          || !game_commander_move(g, api, param[0].data.num - 1, g->planet_focus_i[api])) {
            return -1;
        }
    }
    for (int k = 0; k < GAME_COMMANDERS_PER_EMPIRE; ++k) {
        const struct game_commander_s *c = &(g->commander[api][k]);
        if (c->name) {
            printf("%i %-8s level %i (xp %i) at %s, +%i attack there\n", k + 1, game_commander_name(c->name), c->level, c->xp, g->planet[c->star].name, game_commander_bonus(g, api, c->star));
        } else {
            printf("%i (none)\n", k + 1);
        }
    }
    return 0;
}

/* TEC-05/07 */
int ui_cmd_advanced(struct game_s *g, int api, struct input_token_s *param, int num_param, void *var)
{
    char buf[96];
    if (!(g->evn.rules3 & GAME_RULES3_ADVANCED)) {
        puts("Advanced research is off in this game");
        return 0;
    }
    for (tech_field_t f = 0; f < TECH_FIELD_NUM; ++f) {
        printf("%-12s level %2i, advanced level %i\n", game_str_tbl_te_field[f], g->eto[api].tech.percent[f], g->advanced[api][f]);
    }
    for (int i = 0; i < game_synergy_num(); ++i) {
        printf("[%c] %s\n", game_synergy_have(g, api, i) ? 'x' : ' ', game_synergy_name(i, buf, sizeof(buf)));
    }
    return 0;
}
