#include "config.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "game_stat.h"
#include "comp.h"
#include "game.h"
#include "game_misc.h"
#include "game_num.h"
#include "game_str.h"
#include "types.h"

/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */

int game_stat_fleet(const struct game_s *g, player_id_t pi)
{
    const empiretechorbit_t *e = &(g->eto[pi]);
    const shipresearch_t *srd = &(g->srd[pi]);
    int v2, v4, va, ve = 0, sum;
    sum = 0;
    for (int i = 0; i < e->shipdesigns_num; ++i) {
        sum += srd->shipcount[i] * game_num_tbl_hull_w[srd->design[i].hull];
    }
    SETMIN(sum, 0x319750);
    v4 = 0;
    va = 125;
    while (sum > va) {
        sum -= va;
        ++v4;
        ve = va;
        va <<= 1;
    }
    v2 = (sum * 10) / (va - ve) + v4 * 10;
    SETRANGE(v2, 0, 100);
    return v2;
}

int game_stat_tech(const struct game_s *g, player_id_t pi)
{
    const uint8_t *p = g->eto[pi].tech.percent;
    int sum = 0;
    for (tech_field_t f = TECH_FIELD_COMPUTER; f < TECH_FIELD_NUM; ++f) {
        sum += p[f];
    }
    return sum;
}

int game_stat_prod(const struct game_s *g, player_id_t pi)
{
    uint32_t va, ve = 0, prod = g->eto[pi].total_production_bc;
    int si = 0;
    va = 100;
    while (prod > va) {
        prod -= va;
        ++si;
        ve = va;
        va <<= 1;
    }
    return (prod * 10) / (va - ve) + si * 10;
}

int game_stat_pop(const struct game_s *g, player_id_t pi)
{
    int sum = 0, num = g->galaxy_stars;
    for (int i = 0; i < num; ++i) {
        const planet_t *p = &(g->planet[i]);
        if (p->owner == pi) {
            sum += p->pop;
        }
    }
    return sum / ((num * 3) / 2 + 1);
}

int game_stat_planets(const struct game_s *g, player_id_t pi)
{
    int sum = 0, num = g->galaxy_stars;
    for (int i = 0; i < num; ++i) {
        const planet_t *p = &(g->planet[i]);
        if (p->owner == pi) {
            ++sum;
        }
    }
    return (sum * 100) / (num + 1);
}

int game_stat_sample(const struct game_s *g, player_id_t pi, int s)
{
    int v = 0;
    switch (s) {
        case 0:
            v = game_stat_fleet(g, pi);
            break;
        case 1:
            v = game_stat_tech(g, pi) / 3;
            break;
        case 2:
            v = game_stat_prod(g, pi);
            break;
        case 3:
            v = game_stat_pop(g, pi);
            break;
        case 4:
            v = game_stat_planets(g, pi);
            break;
        default:
            break;
    }
    SETRANGE(v, 0, 100);
    return v;
}

void game_stat_history_record(struct game_s *g)
{
    struct game_history_s *h = &(g->hist);
    int idx;
    if ((h->num == 0) || (h->step == 0) || (g->year < h->year0)) {
        h->num = 0;
        h->year0 = g->year;
        h->step = 1;
    }
    if ((g->year - h->year0) % h->step) {
        return;
    }
    idx = (g->year - h->year0) / h->step;
    if (idx < h->num) {
        h->num = idx;   /* an earlier year again: drop the samples after it */
    }
    while ((idx >= GAME_HISTORY_MAX) || (h->num >= GAME_HISTORY_MAX)) {
        /* keep every other sample at half the resolution */
        for (int i = 0; i < GAME_HISTORY_MAX / 2; ++i) {
            memcpy(h->v[i], h->v[i * 2], sizeof(h->v[0]));
        }
        h->num = (h->num + 1) / 2;
        h->step *= 2;
        if ((g->year - h->year0) % h->step) {
            return;
        }
        idx = (g->year - h->year0) / h->step;
    }
    while (h->num < idx) {  /* a gap: repeat the last sample */
        memcpy(h->v[h->num], h->v[h->num - 1], sizeof(h->v[0]));
        ++h->num;
    }
    for (player_id_t pi = PLAYER_0; pi < PLAYER_NUM; ++pi) {
        for (int s = 0; s < GAME_HISTORY_STATS; ++s) {
            h->v[idx][pi][s] = (pi < g->players) ? game_stat_sample(g, pi, s) : 0;
        }
    }
    h->num = idx + 1;
}

void game_stats_all(struct game_s *g, player_id_t api, struct game_stats_s *d)
{
    int sum[PLAYER_NUM];

    game_update_production(g);
    game_update_empire_contact(g);
    game_update_maint_costs(g);

    d->num = 1;
    d->p[0] = api;
    for (player_id_t pi = PLAYER_0; pi < g->players; ++pi) {
        if ((pi != api) && BOOLVEC_IS1(g->eto[api].contact, pi)) {
            d->p[d->num++] = pi;
        }
    }
    for (int i = 0; i < d->num; ++i) {
        sum[i] = 0;
    }
    for (int s = 0; s < 5; ++s) {
        for (int i = 0; i < d->num; ++i) {
            player_id_t pi;
            int v;
            pi = d->p[i];
            v = game_stat_sample(g, pi, s);
            d->v[s][i] = v;
            sum[i] += v;
        }
    }
    {
        int maxstats = 0;
        for (int i = 0; i < d->num; ++i) {
            SETMAX(maxstats, sum[i]);
        }
        for (int i = 0; i < d->num; ++i) {
            d->v[5][i] = maxstats ? ((sum[i] * 100) / maxstats) : 100;
        }
    }
}

/* -------------------------------------------------------------------------- */
/* UI-06 turn log */

void game_turnlog_add(struct game_s *g, uint8_t mask, const char *fmt, ...)
{
    struct game_turnlog_s *tl = &(g->turnlog);
    va_list ap;
    for (player_id_t pi = PLAYER_0; pi < g->players; ++pi) {
        if (!IS_HUMAN(g, pi)) {
            mask &= ~(1 << pi); /* the log is for human players; AIs would crowd it out */
        }
    }
    if (mask == 0) {
        return;
    }
    memmove(&(tl->e[1]), &(tl->e[0]), sizeof(tl->e[0]) * (GAME_TURNLOG_MAX - 1));
    tl->e[0].year = g->year;
    tl->e[0].mask = mask;
    va_start(ap, fmt);
    vsnprintf(tl->e[0].text, GAME_TURNLOG_LEN, fmt, ap);
    va_end(ap);
    for (char *c = tl->e[0].text; *c; ++c) {
        if ((*c == '\n') || (*c == '\r')) {
            *c = ' ';   /* multi-line news on one line */
        }
    }
    if (tl->num < GAME_TURNLOG_MAX) {
        ++tl->num;
    }
}

static struct {
    player_id_t owner[PLANETS_MAX];
    treaty_t treaty[PLAYER_NUM][PLAYER_NUM];
} turnlog_old;

void game_turnlog_begin_turn(struct game_s *g)
{
    for (int i = 0; i < g->galaxy_stars; ++i) {
        turnlog_old.owner[i] = g->planet[i].owner;
    }
    for (player_id_t a = PLAYER_0; a < g->players; ++a) {
        for (player_id_t b = PLAYER_0; b < g->players; ++b) {
            turnlog_old.treaty[a][b] = g->eto[a].treaty[b];
        }
    }
}

/* log planets changing hands (for players who explored them) and treaty changes (for the players involved) */
void game_turnlog_end_turn(struct game_s *g)
{
    for (int i = 0; i < g->galaxy_stars; ++i) {
        const planet_t *p = &(g->planet[i]);
        player_id_t o = turnlog_old.owner[i], n = p->owner;
        uint8_t mask = 0;
        if (o == n) {
            continue;
        }
        for (player_id_t pi = PLAYER_0; pi < g->players; ++pi) {
            if (BOOLVEC_IS1(p->explored, pi) || (pi == o) || (pi == n)) {
                mask |= (1 << pi);
            }
        }
        if (o == PLAYER_NONE) {
            game_turnlog_add(g, mask, "%s colonize %s.", game_str_tbl_races[g->eto[n].race], p->name);
        } else if (n == PLAYER_NONE) {
            game_turnlog_add(g, mask, "The %s colony on %s is lost.", game_str_tbl_race[g->eto[o].race], p->name);
        } else {
            game_turnlog_add(g, mask, "%s take %s from the %s.", game_str_tbl_races[g->eto[n].race], p->name, game_str_tbl_races[g->eto[o].race]);
        }
    }
    for (player_id_t a = PLAYER_0; a < g->players; ++a) {
        for (player_id_t b = a + 1; b < g->players; ++b) {
            treaty_t t = g->eto[a].treaty[b];
            if (t != turnlog_old.treaty[a][b]) {
                game_turnlog_add(g, (1 << a) | (1 << b), "%s and %s: %s.", game_str_tbl_races[g->eto[a].race], game_str_tbl_races[g->eto[b].race], game_str_tbl_ra_treaty[t]);
            }
        }
    }
}
