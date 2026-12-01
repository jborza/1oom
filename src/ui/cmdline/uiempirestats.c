#include "config.h"

#include <stdio.h>
#include <string.h>

#include "uiempirestats.h"
#include "comp.h"
#include "game.h"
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
