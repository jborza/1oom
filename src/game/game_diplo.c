#include "config.h"

#include <stdlib.h> /* abs */

#include "game_diplo.h"
#include "comp.h"
#include "game.h"
#include "game_ai.h"
#include "game_num.h"
#include "game_planet.h"
#include "game_spy.h"
#include "game_tech.h"
#include "rnd.h"
#include "types.h"

/* -------------------------------------------------------------------------- */

const int16_t game_diplo_tbl_reldiff[6] = { -50, -30, -20, 0, 10, 20 };

/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */

void game_diplo_cede_planet(struct game_s *g, uint8_t pli, player_id_t from, player_id_t to)
{
    planet_t *p = &(g->planet[pli]);
    p->owner = to;
    p->prev_owner = from;
    p->rebels = 0;
    p->unrest = PLANET_UNREST_NORMAL;
    p->unrest_reported = false;
    p->reloc = pli;
    p->trans_num = 0;
    p->buildship = 0;
    p->governor = PLANET_GOVERNOR_OFF;
    p->focus = PLANET_FOCUS_BALANCED;
    g->seen[from][pli].owner = to;  /* the former owner knows at once */
    game_diplo_memory_add(g, to, from, 20, 0);
}

/* DIP-08: the holder keeps the embargo while it likes the requester at least as much as the target */
bool game_diplo_embargo_keeps(const struct game_s *g, player_id_t holder, player_id_t requester, player_id_t target)
{
    const empiretechorbit_t *e = &(g->eto[holder]);
    return (e->treaty[requester] < TREATY_WAR) && (e->treaty[target] != TREATY_ALLIANCE) && (e->relation1[requester] >= e->relation1[target]);
}

static bool game_diplo_embargo_holds(const struct game_s *g, player_id_t holder, player_id_t target)
{
    uint8_t v = g->eto[holder].embargo;
    return g->rules_embargo && ((v & 0xf) == (target + 1));
}

bool game_diplo_embargo_blocks(const struct game_s *g, player_id_t a, player_id_t b)
{
    return game_diplo_embargo_holds(g, a, b) || game_diplo_embargo_holds(g, b, a);
}

/* agree if they like the requester clearly more than the target */
bool game_diplo_embargo_request(struct game_s *g, player_id_t requester, player_id_t holder, player_id_t target)
{
    empiretechorbit_t *e = &(g->eto[holder]);
    if ((!g->rules_embargo) || (holder == target) || (requester == target) || !game_diplo_embargo_keeps(g, holder, requester, target)
      || (e->relation1[requester] < (e->relation1[target] + 20))) {
        return false;
    }
    e->embargo = (target + 1) | ((requester + 1) << 4);
    return true;
}

/* once a turn: drop embargoes that no longer hold; AIs at war ask their allies for one */
void game_diplo_embargo_turn(struct game_s *g)
{
    if (!g->rules_embargo) {
        return;
    }
    for (player_id_t h = PLAYER_0; h < g->players; ++h) {
        empiretechorbit_t *e = &(g->eto[h]);
        if (e->embargo != 0) {
            player_id_t t = (e->embargo & 0xf) - 1, r = (e->embargo >> 4) - 1;
            if ((t >= g->players) || (r >= g->players) || !IS_ALIVE(g, t) || !IS_ALIVE(g, r) || !game_diplo_embargo_keeps(g, h, r, t)) {
                e->embargo = 0;
            }
        }
    }
    for (player_id_t a = PLAYER_0; a < g->players; ++a) {
        const empiretechorbit_t *ea = &(g->eto[a]);
        if (IS_HUMAN(g, a) || !IS_ALIVE(g, a)) {
            continue;
        }
        for (player_id_t t = PLAYER_0; t < g->players; ++t) {
            if ((t == a) || (ea->treaty[t] < TREATY_WAR)) {
                continue;
            }
            for (player_id_t h = PLAYER_0; h < g->players; ++h) {
                if ((h != a) && (h != t) && IS_AI(g, h) && (ea->treaty[h] == TREATY_ALLIANCE) && (g->eto[h].embargo == 0)) {
                    game_diplo_embargo_request(g, a, h, t);
                }
            }
        }
    }
}

/* DIP-05: how strongly each personality remembers bad (index 0) and good (index 1) acts, in quarters */
static const uint8_t tbl_dipmem_w[TRAIT1_NUM][2] = {
    { 4, 2 },   /* xenophobic */
    { 2, 3 },   /* ruthless */
    { 3, 3 },   /* aggressive */
    { 3, 3 },   /* erratic */
    { 6, 4 },   /* honorable */
    { 4, 5 }    /* pacifistic */
};

void game_diplo_memory_add(struct game_s *g, player_id_t observer, player_id_t actor, int v, int dtype)
{
    struct game_dipmem_s *dm = &(g->dipmem);
    int m;
    if ((!g->rules_dipmemory) || (observer >= g->players) || (actor >= g->players) || (observer == actor) || (v == 0)) {
        return;
    }
    v = (v * tbl_dipmem_w[g->eto[observer].trait1][(v > 0) ? 1 : 0]) / 8;
    if (v == 0) {
        return;
    }
    m = dm->mem[observer][actor] + v;
    SETRANGE(m, -GAME_DIPMEM_MAX, GAME_DIPMEM_MAX);
    dm->mem[observer][actor] = m;
    if ((v >= 4) || (v <= -4)) {
        struct game_dipmem_event_s *ev = dm->ev[observer][actor];
        for (int i = GAME_DIPMEM_EVENTS - 1; i > 0; --i) {
            ev[i] = ev[i - 1];
        }
        ev[0].year = g->year;
        ev[0].dtype = dtype;
        SETRANGE(v, -127, 127);
        ev[0].v = v;
        if (dm->num[observer][actor] < GAME_DIPMEM_EVENTS) {
            ++dm->num[observer][actor];
        }
    }
}

/* once a turn: memories fade by 1 point every 2 years, every 4 years for honorable and xenophobic empires */
void game_diplo_memory_decay(struct game_s *g)
{
    if (!g->rules_dipmemory) {
        return;
    }
    for (player_id_t o = PLAYER_0; o < g->players; ++o) {
        trait1_t t = g->eto[o].trait1;
        int period = ((t == TRAIT1_HONORABLE) || (t == TRAIT1_XENOPHOBIC)) ? 4 : 2;
        if ((g->year % period) != 0) {
            continue;
        }
        for (player_id_t a = PLAYER_0; a < g->players; ++a) {
            int8_t *m = &(g->dipmem.mem[o][a]);
            if (*m > 0) {
                --*m;
            } else if (*m < 0) {
                ++*m;
            }
        }
    }
}

/* the relation an AI drifts towards: its base relation shifted by what it remembers */
int game_diplo_memory_target(const struct game_s *g, player_id_t observer, player_id_t actor, int target)
{
    if (g->rules_dipmemory) {
        target += g->dipmem.mem[observer][actor];
        SETRANGE(target, -100, 100);
    }
    return target;
}

const char *game_diplo_memory_event_str(int dtype, int v)
{
    switch (dtype) {
        case GAME_DIPMEM_TYPE_TREATY: return "broke a treaty with us";
        case 1: return "signed a treaty with us";
        case 2: return "traded with us";
        case 3: return "fought our enemies";
        case 4: return "spied on us";
        case 5: return "stole our technology";
        case 6: return "were caught spying";
        case 7: return "sabotaged us";
        case 8: return "grew threatening";
        case 9: case 10: return "attacked us";
        case 11: return "used biological weapons";
        case 12: return "helped our alliance";
        case 13: return "invaded our colony";
        case 79: return "voted against us";
        case 80: return "voted for us";
        default: return (v > 0) ? "pleased us" : "offended us";
    }
}

void game_diplo_act(struct game_s *g, int dv, player_id_t pi, player_id_t pi2, int dtype, uint8_t pli1, int16_t dp2)
{
    empiretechorbit_t *e = &(g->eto[pi]);
    empiretechorbit_t *e2 = &(g->eto[pi2]);
    int v1;
    if (g->end == GAME_END_FINAL_WAR) {
        if (IS_AI(g, pi) && (dv < 0) && IS_HUMAN(g, pi2) && BOOLVEC_IS1(g->refuse, pi2) && (rnd_1_n(100, &g->seed) <= (dv / -10))) {
            player_id_t i = g->winner;
            e2->diplo_val[i] = 100;
            e2->diplo_type[i] = 59;
            e2->diplo_p2[i] = dp2;
            e2->diplo_p1[i] = pli1;
        }
        return;
    }
    if (0
      || (pi >= g->players) || (pi2 >= g->players)
      || (pi == pi2) || (dv == 0) || IS_HUMAN(g, pi2)
      || (e->treaty[pi2] == TREATY_FINAL_WAR)
    ) {
        return;
    }
    if (dv == -10000) {
        if (IS_HUMAN(g, pi) && (dtype != 0)) {
            e->diplo_val[pi2] = 10000;
            e->diplo_type[pi2] = dtype;
            e->diplo_p2[pi2] = dp2;
            e->diplo_p1[pi2] = pli1;
        }
        return;
    }
    if (dv > 0) {
        if (e2->relation1[pi] < 0) {
            dv *= 2;
            if ((e2->relation1[pi] + dv) > 10) {
                dv = 10 - e2->relation1[pi];
            }
        } else {
            int v4 = e2->relation1[pi] / 25 + 1;
            if (v4 == 0) {
                v4 = 1;
            }
            dv /= v4;
        }
    } else {
        if (e2->relation1[pi] > 0) {
            dv *= 2;
        } else {
            int v4 = e2->relation1[pi] / -25 + 1;
            if (v4 == 0) {
                v4 = 1;
            }
            dv /= v4;
        }
    }
    if ((e2->trait1 == TRAIT1_HONORABLE) && (dv < 0)) {
        dv *= 2;
    }
    if ((e2->trait1 == TRAIT1_XENOPHOBIC) && (dv < 0)) {
        dv = (dv * 3) / 2;
    }
    if ((e2->trait1 == TRAIT1_XENOPHOBIC) && (dv > 0)) {
        dv = (dv * 3) / 4;
    }
    v1 = dv;
    game_diplo_memory_add(g, pi2, pi, v1, dtype);    /* DIP-05 */
    if ((e->race == RACE_HUMAN) && (dv > 0)) {
        dv *= 2;
    }
    if ((e2->treaty[pi] == TREATY_WAR) && (dtype >= 4) && (dtype <= 12) && (dv < 0)) {
        if (IS_HUMAN(g, pi)) {
            e2->mood_peace[pi] += dv / 4;
            e->mood_peace[pi2] -= dv / 4;
        }
        dv = 0;
    }
    if (IS_AI(g, pi) && IS_AI(g, pi2) && (g->year > 100)) {
        if (dv > 0) {
            dv *= 2;
        }
        if (dv < 0) {
            dv /= (g->difficulty / 2 + 1);
        }
    }
    if (dv != 0) {
        int v = e2->relation1[pi];
        v += dv;
        SETRANGE(v, -100, 100);
        e2->relation1[pi] = v;
        e2->mood_treaty[pi] += dv;
        e->mood_treaty[pi2] = e2->mood_treaty[pi];
        e2->mood_trade[pi] += dv;
        e->mood_trade[pi2] = e2->mood_trade[pi];
        e2->mood_tech[pi] += dv;
        e->mood_tech[pi2] = e2->mood_tech[pi];
        if (v1 < 0) {
            e->mood_peace[pi2] -= v1 / 4;
            e2->mood_peace[pi] += v1 / 4;
        } else {
            e2->mood_peace[pi] += v1;
        }
        if (IS_HUMAN(g, pi) && (dtype != 0) && (abs(dv) > abs(e->diplo_val[pi2]))) {
            e->diplo_val[pi2] = dv;
            e->diplo_type[pi2] = dtype;
            e->diplo_p2[pi2] = dp2;
            e->diplo_p1[pi2] = pli1;
        }
    }
    if (e2->treaty[pi] >= TREATY_WAR) {
        SETMAX(e2->relation1[pi], -25);
    }
    if (e2->treaty[pi] != TREATY_ALLIANCE) {
        SETMIN(e2->relation1[pi], 65);
    }
    e->relation1[pi2] = e2->relation1[pi];
}

void game_diplo_break_treaty(struct game_s *g, player_id_t breaker, player_id_t victim)
{
    empiretechorbit_t *eb, *ev;
    int w;
    if ((breaker >= PLAYER_NUM) || (victim >= PLAYER_NUM)) {
        return;
    }
    eb = &(g->eto[breaker]);
    ev = &(g->eto[victim]);
    if (ev->treaty[breaker] >= TREATY_WAR) {
        return;
    }
    w = 0;
    if (eb->treaty[victim] == TREATY_NONAGGRESSION) {
        w = -10;
    }
    if (eb->treaty[victim] == TREATY_ALLIANCE) {
        w = -20;
    }
    if (g->ai_id != GAME_AI_CLASSIC) {
        w = -w;
    }
    if (eb->trait1 == TRAIT1_HONORABLE) {
        w *= 2;
    }
    eb->trust[victim] -= w;
    if (w != 0) {
        game_diplo_memory_add(g, victim, breaker, -40, GAME_DIPMEM_TYPE_TREATY); /* DIP-05 */
    }
    if (eb->treaty[victim] == TREATY_ALLIANCE) {
        int v = eb->relation2[victim];
        v -= w;
        SETMAX(v, -100);
        eb->relation2[victim] = v;
        ev->relation2[breaker] = v;
    }
    if (w != 0) {
        int v;
        eb->broken_treaty[victim] = eb->treaty[victim];
        if (g->ai_id == GAME_AI_CLASSIC) {
            /* WASBUG MOO1 blames both parties for breaking treaties */
            ev->broken_treaty[breaker] = eb->treaty[victim];
        }
        v = eb->relation1[victim] - rnd_1_n(20, &g->seed);
        SETMAX(v, -100);
        eb->relation1[victim] = v;
        ev->relation1[breaker] = v;
    }
    eb->treaty[victim] = TREATY_NONE;
    ev->treaty[breaker] = TREATY_NONE;
    eb->attack_bounty[victim] = PLAYER_NONE;
    ev->attack_bounty[breaker] = PLAYER_NONE;
    eb->mood_treaty[victim] = -200;
    eb->mood_trade[victim] = -200;
    eb->mood_tech[victim] = -200;
    eb->mood_peace[victim] = -200;
    ev->mood_treaty[breaker] = -200;
    ev->mood_trade[breaker] = -200;
    ev->mood_tech[breaker] = -200;
    ev->mood_peace[breaker] = -200;
}

void game_diplo_start_war(struct game_s *g, player_id_t pi, player_id_t pi2)
{
    empiretechorbit_t *e, *e2;
    if ((pi >= PLAYER_NUM) || (pi2 >= PLAYER_NUM)) {
        return;
    }
    e = &(g->eto[pi]);
    e2 = &(g->eto[pi2]);
    if (IS_HUMAN(g, pi) && (e->have_met[pi2] == 0)) {
        e->have_met[pi2] = 1;
    }
    if (IS_HUMAN(g, pi2) && (e2->have_met[pi] == 0)) {
        e2->have_met[pi] = 1;
    }
    if (e->treaty[pi2] >= TREATY_WAR) {
        return;
    }
    /*6165b*/
    game_diplo_break_trade(g, pi, pi2);
    game_diplo_break_treaty(g, pi, pi2);
    e->relation2[pi2] -= 5;
    e2->relation2[pi] -= 5;
    e2->relation1[pi] = e->relation1[pi2] = -75 - rnd_1_n(25, &g->seed);
    e->treaty[pi2] = TREATY_WAR;
    e2->treaty[pi] = TREATY_WAR;
    e->mood_treaty[pi2] = -200;
    e->mood_trade[pi2] = -200;
    e->mood_tech[pi2] = -200;
    e->mood_peace[pi2] = -130;
    e2->mood_treaty[pi] = -200;
    e2->mood_trade[pi] = -200;
    e2->mood_tech[pi] = -200;
    e2->mood_peace[pi] = -130;
}

void game_diplo_start_war_swap(struct game_s *g, player_id_t pi, player_id_t pi2)
{
    if (g->ai_id != GAME_AI_CLASSIC) {
        /* WASBUG? game_diplo_start_war is called in a few places using odd order of parameters */
        player_id_t t = pi; pi = pi2; pi2 = t;
    }
    game_diplo_start_war(g, pi, pi2);
}

void game_diplo_break_trade(struct game_s *g, player_id_t pi, player_id_t pi2)
{
    empiretechorbit_t *e, *e2;
    if ((pi >= PLAYER_NUM) || (pi2 >= PLAYER_NUM)) {
        return;
    }
    e = &(g->eto[pi]);
    e2 = &(g->eto[pi2]);
    e->trade_bc[pi2] = 0;
    e2->trade_bc[pi] = 0;
    e->trade_established_bc[pi2] = 0;
    e2->trade_established_bc[pi] = 0;
    e->trade_percent[pi2] = 0;
    e2->trade_percent[pi] = 0;
    e->attack_bounty[pi2] = PLAYER_NONE;
    e2->attack_bounty[pi] = PLAYER_NONE;
    SETMAX(e->relation1[pi2], -100);
    e2->relation1[pi] = e->relation1[pi2];
    if (e->treaty[pi2] >= TREATY_WAR) {
        return;
    }
#if 0
    if (e->trade_bc[pi2] != 0) { /* never true */
        /* ignored */
    }
#endif
}

void game_diplo_annoy(struct game_s *g, player_id_t p1, player_id_t p2, int n)
{
    empiretechorbit_t *e1 = &(g->eto[p1]);
    n *= 10;
    e1->mood_trade[p2] -= n;
    e1->mood_treaty[p2] -= n;
    e1->mood_tech[p2] -= n;
    e1->mood_peace[p2] -= n;
}

void game_diplo_battle_finish(struct game_s *g, int def, int att, int popdiff, uint32_t app_def, uint16_t biodamage, uint32_t app_att, uint8_t planet_i)
{
    player_id_t claim, side_z, side_ai;
    uint32_t app_ai;
    planet_t *p;
    int offense;
    if ((att >= PLAYER_NUM) || (def >= PLAYER_NUM)) {
        return;
    }
    p = &(g->planet[planet_i]);
    claim = p->claim;
    if ((claim == PLAYER_NONE) || ((claim != att) && (claim != def))) {
        if (IS_AI(g, att)) {
            side_z = def;
            side_ai = att;
            app_ai = app_att;
        } else {
            side_z = att;
            side_ai = def;
            app_ai = app_def;
        }
    } else {
        if (claim == att) {
            side_z = def;
            side_ai = att;
            app_ai = app_att;
        } else {
            side_z = att;
            side_ai = def;
            app_ai = app_def;
        }
    }
    if (biodamage) {
        for (player_id_t i = PLAYER_0; i < g->players; ++i) {
            if ((i != side_z) && IS_AI(g, i)) {
                game_diplo_act(g, -10, side_z, i, 11, planet_i, 0);
            }
        }
    }
    popdiff *= 5;
    SETMIN(app_ai, 50);
    biodamage *= 10;
    offense = MAX(popdiff, app_ai);
    SETMAX(offense, biodamage);
    if (IS_AI(g, side_ai)) {
        int extra;
        if (biodamage > 0) {
            extra = 11;
        } else if (popdiff > 0) {
            extra = 10;
        } else {
            extra = 9;
        }
        game_diplo_act(g, -offense, side_z, side_ai, extra, planet_i, 0);
    }
    if ((offense >= 30) && IS_HUMAN(g, side_z)) {
        empiretechorbit_t *ea = &(g->eto[side_ai]);
        empiretechorbit_t *ez = &(g->eto[side_z]);
        for (player_id_t i = PLAYER_0; i < g->players; ++i) {
            if (1
              && (i != side_z) && (i != side_ai) && IS_AI(g, i)
              && ((ea->treaty[i] >= TREATY_WAR) || (ez->bounty_collect[i] == side_ai)) /* FIXME BUG? should be attack_bounty? */
            ) {
                if (ez->attack_bounty[i] == side_ai) {
                    ez->bounty_collect[i] = i;
                } else if (game_planet_get_random(g, side_ai) == PLANET_NONE) {
                    game_diplo_act(g, offense, side_z, i, 3, planet_i, 0);
                }
            }
        }
    }
}

void game_diplo_set_treaty(struct game_s *g, player_id_t p1, player_id_t p2, treaty_t treaty)
{
    empiretechorbit_t *e1 = &(g->eto[p1]);
    empiretechorbit_t *e2 = &(g->eto[p2]);
    if ((g->evn.challenge == GAME_CHALLENGE_LONE_WOLF) && (IS_HUMAN(g, p1) || IS_HUMAN(g, p2))
      && ((treaty == TREATY_NONAGGRESSION) || (treaty == TREATY_ALLIANCE))) {
        return; /* UI-13: nobody signs with a lone wolf */
    }
    e1->treaty[p2] = treaty;
    e2->treaty[p1] = treaty;
}

void game_diplo_set_trade(struct game_s *g, player_id_t p1, player_id_t p2, int bc)
{
    empiretechorbit_t *e1 = &(g->eto[p1]);
    empiretechorbit_t *e2 = &(g->eto[p2]);
    int v;
    if ((bc == 0) || ((g->evn.challenge == GAME_CHALLENGE_LONE_WOLF) && (IS_HUMAN(g, p1) || IS_HUMAN(g, p2)))) {
        return;
    }
    if (e1->trade_established_bc[p2] < bc) {
        v = ((e1->trade_percent[p2] * e1->trade_established_bc[p2]) - (bc * 30)) / (e1->trade_established_bc[p2] + bc);
    } else {
        v = e1->trade_percent[p2];
    }
    SETMIN(v, 100);
    e1->trade_bc[p2] = bc;
    e1->trade_established_bc[p2] = bc;  /* FIXME BUG? should be < bc to make the variable have a purpose */
    e1->trade_percent[p2] = v;
    e2->trade_bc[p1] = bc;
    e2->trade_established_bc[p1] = bc;
    e2->trade_percent[p1] = v;
}

void game_diplo_stop_war(struct game_s *g, player_id_t p1, player_id_t p2)
{
    empiretechorbit_t *e1 = &(g->eto[p1]);
    empiretechorbit_t *e2 = &(g->eto[p2]);
    game_diplo_set_treaty(g, p1, p2, TREATY_NONE);
    ADDSATT(e1->relation1[p2], 40, 100);
    e2->relation1[p1] = e1->relation1[p2];
    if (IS_HUMAN(g, p1) /* && IS_AI(g, p2) */) {
        g->evn.ceasefire[p1][p2] = rnd_0_nm1(6, &g->seed) + 8;
    }
    if (IS_HUMAN(g, p2) /* && IS_AI(g, p1) */) {
        g->evn.ceasefire[p2][p1] = rnd_0_nm1(6, &g->seed) + 8;
    }
}

void game_diplo_esp_frame(struct game_s *g, player_id_t framed, player_id_t victim)
{
    int v;
    v = -(rnd_1_n(12, &g->seed) + rnd_1_n(12, &g->seed));
    game_diplo_act(g, v, framed, victim, 5, 0, 0);
}

void game_diplo_limit_mood_treaty(struct game_s *g)
{
    for (player_id_t p1 = PLAYER_0; p1 < g->players; ++p1) {
        empiretechorbit_t *e = &(g->eto[p1]);
        for (player_id_t p2 = PLAYER_0; p2 < g->players; ++p2) {
            if (p1 != p2) {
                SETRANGE(e->mood_treaty[p2], -200, 120);
            }
        }
    }
}

void game_diplo_mood_relax(struct game_s *g)
{
    for (player_id_t p1 = PLAYER_0; p1 < g->players; ++p1) {
        empiretechorbit_t *e = &(g->eto[p1]);
        for (player_id_t p2 = PLAYER_0; p2 < g->players; ++p2) {
            if (p1 != p2) {
                if (e->mood_treaty[p2] < 100) {
                    e->mood_treaty[p2] += 10;
                }
                if (e->mood_trade[p2] < 100) {
                    e->mood_trade[p2] += 10;
                }
                if (e->mood_tech[p2] < 100) {
                    e->mood_tech[p2] += 10;
                }
                if (e->mood_peace[p2] < 100) {
                    e->mood_peace[p2] += 10;
                }
            }
        }
    }
}

int16_t game_diplo_get_mood(struct game_s *g, player_id_t p1, player_id_t p2)
{
    if (g->end == GAME_END_FINAL_WAR) {
        return 0;
    } else {
        empiretechorbit_t *e = &(g->eto[p1]);
        int16_t vmin, v;
        vmin = e->mood_treaty[p2];
        v = e->mood_trade[p2];
        SETMIN(vmin, v);
        v = e->mood_tech[p2];
        SETMIN(vmin, v);
        v = e->mood_peace[p2];
        SETMIN(vmin, v);
        return vmin;
    }
}

bool game_diplo_is_gone(struct game_s *g, player_id_t api, player_id_t pi)
{
    if (IS_HUMAN(g, pi)) {
        return false;   /* FIXME remote multiplayer */
    } else {
        const empiretechorbit_t *e = &(g->eto[api]);
        int16_t v, vr;
        vr = game_diplo_get_mood(g, api, pi);
        v = e->trust[pi] /*+ e->relation1[pi]*/ + vr + game_diplo_tbl_reldiff[g->eto[pi].trait1];
        if (((v /*- e->relation1[pi]*/) <= -100) || (vr <= -100)) {
            return true;
        }
    }
    return false;
}
