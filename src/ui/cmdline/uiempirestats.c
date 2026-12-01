#include "config.h"

#include <stdio.h>
#include <string.h>

#include "uiempirestats.h"
#include "comp.h"
#include "game.h"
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
