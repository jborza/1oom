/* SHP-03 self-check: designs 7..10 and their ships survive a save and load.
   Build like tests/pln01_trait_effects.c (see its header), replacing the source file.
   usage: shp03_test SAVE [OUT] (a native save with at least one fleet in flight is best;
   OUT keeps a playable save with 10 designs for player 1, ships of designs 7..10 at home
   and the homeworld building design 9) */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "game.h"
#include "game_aux.h"
#include "game_design.h"
#include "game_save.h"
#include "lib.h"

static struct game_s g, g2;
static struct game_aux_s gaux;

int main(int argc, char **argv)
{
    const char *tmp = "/tmp/shp03_roundtrip.bin";
    player_id_t pi = PLAYER_0;
    uint8_t home;
    char name[64];
    assert(argc > 1);
    gaux.savebuflen = sizeof(struct game_s) + 64;
    gaux.savebuf = lib_malloc(gaux.savebuflen);
    g.gaux = &gaux;
    g2.gaux = &gaux;
    assert(game_save_do_load_fname(argv[1], name, &g) == 0);
    home = g.evn.home[pi];
    BOOLVEC_SET0(g.is_ai, pi);
    g.evn.rules4 |= GAME_RULES4_TEN_DESIGNS;
    while (g.eto[pi].shipdesigns_num < NUM_SHIPDESIGNS) {
        shipdesign_t sd = g.srd[pi].design[1];
        lib_sprintf(sd.name, sizeof(sd.name), "EXTRA%i", g.eto[pi].shipdesigns_num);
        assert(game_design_add(&g, pi, &sd, false));
    }
    assert(!game_design_add(&g, pi, &g.srd[pi].design[1], false));  /* the limit is 10 */
    for (int k = 6; k < NUM_SHIPDESIGNS; ++k) {
        g.eto[pi].orbit[home].ships[k] = 10 + k;
        g.srd[pi].year[k] = 100 + k;
        g.evn.new_ships[pi][k] = 20 + k;
    }
    g.eto[pi].orbit[(home + 1) % g.galaxy_stars].ships[9] = 3;  /* a planet with ships only in slot 10 */
    g.planet[home].buildship = 8;
    if (g.enroute_num > 0) {
        g.enroute[0].ships[7] = 5;
    }
    assert(game_save_do_save_fname(tmp, "shp03", &g, 0) == 0);
    assert(game_save_do_load_fname(tmp, name, &g2) == 0);
    assert(g2.eto[pi].shipdesigns_num == NUM_SHIPDESIGNS);
    assert(strcmp(g2.srd[pi].design[9].name, "EXTRA9") == 0);
    for (int k = 6; k < NUM_SHIPDESIGNS; ++k) {
        assert(g2.eto[pi].orbit[home].ships[k] == 10 + k);
        assert(g2.srd[pi].year[k] == 100 + k);
        assert(g2.evn.new_ships[pi][k] == (shipsum_t)(20 + k));
    }
    assert(g2.eto[pi].orbit[(home + 1) % g.galaxy_stars].ships[9] == 3);
    assert(g2.planet[home].buildship == 8);
    if (g.enroute_num > 0) {
        assert(g2.enroute[0].ships[7] == 5);
    }
    if (argc > 2) {
        for (int k = 1; k <= 3; ++k) {
            g.eto[pi].orbit[home].ships[k] = 5;   /* 9 kinds at home, so lists need two pages */
        }
        assert(game_save_do_save_fname(argv[2], "Ten designs", &g, 0) == 0);
    }
    /* the stargate keeps its meaning */
    g.planet[home].buildship = BUILDSHIP_STARGATE;
    assert(game_save_do_save_fname(tmp, "shp03", &g, 0) == 0);
    assert(game_save_do_load_fname(tmp, name, &g2) == 0);
    assert(g2.planet[home].buildship == BUILDSHIP_STARGATE);
    remove(tmp);
    printf("shp03_save_roundtrip: ok (%i fleets in flight)\n", g.enroute_num);
    return 0;
}
