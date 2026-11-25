/* SHP-02 self-check. Build like tests/pln01_trait_effects.c (see its header), replacing the source file. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "game.h"
#include "game_design.h"

int main(void)
{
    static struct game_s g;
    empiretechorbit_t *e = &g.eto[PLAYER_0];
    shipresearch_t *srd = &g.srd[PLAYER_0];
    memset(&g, 0, sizeof(g));
    g.galaxy_stars = 2;
    g.planet[0].owner = PLAYER_0;
    g.planet[1].owner = PLAYER_NONE;
    e->shipdesigns_num = 3;
    srd->design[0].hull = SHIP_HULL_MEDIUM; srd->design[0].cost = 100;
    srd->design[1].hull = SHIP_HULL_MEDIUM; srd->design[1].cost = 150;
    srd->design[2].hull = SHIP_HULL_LARGE;  srd->design[2].cost = 300;
    e->orbit[0].ships[0] = 5; srd->shipcount[0] = 5;
    e->orbit[1].ships[0] = 2; srd->shipcount[0] += 2;
    e->reserve_bc = 1000;
    /* rule off: nothing happens */
    assert(game_design_refit(&g, PLAYER_0, 0, 0, 1, 5) == 0);
    g.rules_retrofit = true;
    /* cost: 50 difference + 15 fee */
    assert(game_design_refit_cost(&g, PLAYER_0, 0, 1) == 65);
    /* different hull, unowned planet: refused */
    assert(game_design_refit(&g, PLAYER_0, 0, 0, 2, 5) == 0);
    assert(game_design_refit(&g, PLAYER_0, 1, 0, 1, 2) == 0);
    /* reserve 1000 / 65 = 15, but only 5 in orbit; ask for 3 */
    assert(game_design_refit(&g, PLAYER_0, 0, 0, 1, 3) == 3);
    assert(e->orbit[0].ships[0] == 2 && e->orbit[0].ships[1] == 3);
    assert(srd->shipcount[0] == 4 && srd->shipcount[1] == 3);
    assert(e->reserve_bc == 1000 - 3 * 65);
    /* reserve limit: 100 BC buys 1 */
    e->reserve_bc = 100;
    assert(game_design_refit(&g, PLAYER_0, 0, 0, 1, 2) == 1);
    assert(e->reserve_bc == 35);
    /* downgrade pays only the fee */
    assert(game_design_refit_cost(&g, PLAYER_0, 1, 0) == 10);
    puts("SHP-02 refit: all checks passed");
    return 0;
}
