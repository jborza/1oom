/* ECO-01 self-check. Build like tests/pln01_trait_effects.c (see its header), replacing the source file. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "game.h"
#include "game_planet.h"

static int sum(const planet_t *p)
{
    int s = 0;
    for (int i = 0; i < PLANET_SLIDER_NUM; ++i) { s += p->slider[i]; }
    return s;
}

int main(void)
{
    static struct game_s g;
    planet_t *p = &g.planet[0];
    empiretechorbit_t *e = &g.eto[PLAYER_0];
    memset(&g, 0, sizeof(g));
    g.players = 2;
    BOOLVEC_SET1(g.is_ai, PLAYER_1);
    p->owner = PLAYER_0;
    p->pop = 50; p->prod_after_maint = 100;
    e->colonist_oper_factories = 2; p->pop_oper_fact = 2;
    e->ind_waste_scale = 10; e->have_eco_restoration_n = 1;
    p->factories = 40;  /* max 100 */
    p->slider_lock[PLANET_SLIDER_SHIP] = 1;
    /* off: untouched */
    p->slider[PLANET_SLIDER_SHIP] = 100;
    game_planet_govern(&g, 0);
    assert(p->slider[PLANET_SLIDER_SHIP] == 100);
    /* factories not full: eco cleans 40 BC waste of 100 BC, rest to IND */
    p->governor = PLANET_GOVERNOR_TECH;
    game_planet_govern(&g, 0);
    assert(p->slider[PLANET_SLIDER_ECO] == 40 && p->slider[PLANET_SLIDER_IND] == 60 && sum(p) == 100);
    assert(p->slider_lock[PLANET_SLIDER_SHIP] == 0);
    /* factories full: rest to the goal */
    p->factories = 100;
    p->prod_after_maint = 400;  /* 100 BC waste = 25 % ECO */
    game_planet_govern(&g, 0);
    assert(p->slider[PLANET_SLIDER_ECO] == 25 && p->slider[PLANET_SLIDER_IND] == 0 && p->slider[PLANET_SLIDER_TECH] == 75 && sum(p) == 100);
    p->governor = PLANET_GOVERNOR_DEF;
    game_planet_govern(&g, 0);
    assert(p->slider[PLANET_SLIDER_DEF] > 0 && p->slider[PLANET_SLIDER_TECH] == 0 && sum(p) == 100);
    /* AI-owned planets are never governed */
    p->owner = PLAYER_1;
    p->slider[PLANET_SLIDER_DEF] = 0; p->slider[PLANET_SLIDER_SHIP] = 77;
    game_planet_govern(&g, 0);
    assert(p->slider[PLANET_SLIDER_SHIP] == 77);
    puts("ECO-01 governor: all checks passed");
    return 0;
}
