/* PLN-03 self-check. Build like tests/pln01_trait_effects.c (see its header), replacing the source file. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "game.h"
#include "game_misc.h"

int main(void)
{
    static struct game_s g;
    planet_t *p = &g.planet[0];
    empiretechorbit_t *e = &g.eto[PLAYER_0];
    memset(&g, 0, sizeof(g));
    g.players = 2;
    g.galaxy_stars = 1;
    p->owner = PLAYER_0;
    p->special = PLANET_SPECIAL_NORMAL;
    e->reserve_bc = 600;
    e->tech.percent[TECH_FIELD_CONSTRUCTION] = 8;
    /* rule off: nothing */
    assert(!game_project_build(&g, 0, PLANET_PROJECT_SHIPYARD));
    g.rules_projects = true;
    /* locked by tech */
    assert(!game_project_build(&g, 0, PLANET_PROJECT_INSTITUTE));
    /* built, paid, bonus on ships only */
    assert(game_project_build(&g, 0, PLANET_PROJECT_SHIPYARD) && (e->reserve_bc == 350) && (p->project == PLANET_PROJECT_SHIPYARD));
    assert((game_planet_focus_bonus(&g, p, PLANET_SLIDER_SHIP) == 25) && (game_planet_focus_bonus(&g, p, PLANET_SLIDER_TECH) == 0));
    assert(game_adjust_prod_by_planet(&g, 100, p, RACE_HUMAN, PLANET_SLIDER_SHIP) == 125);
    /* same project again: refused, nothing paid */
    assert(!game_project_build(&g, 0, PLANET_PROJECT_SHIPYARD) && (e->reserve_bc == 350));
    /* replacing costs again; not enough reserve refuses */
    e->tech.percent[TECH_FIELD_COMPUTER] = 8;
    assert(game_project_build(&g, 0, PLANET_PROJECT_INSTITUTE) && (e->reserve_bc == 100));
    assert((game_planet_focus_bonus(&g, p, PLANET_SLIDER_SHIP) == 0) && (game_planet_focus_bonus(&g, p, PLANET_SLIDER_TECH) == 25));
    e->tech.percent[TECH_FIELD_CONSTRUCTION] = 8;
    assert(!game_project_build(&g, 0, PLANET_PROJECT_SHIPYARD) && (p->project == PLANET_PROJECT_INSTITUTE));
    /* the bonus stays with the planet whoever owns it, but only with the rule on */
    g.rules_projects = false;
    assert(game_planet_focus_bonus(&g, p, PLANET_SLIDER_TECH) == 0);
    puts("pln03_projects: ok");
    return 0;
}
