/* Build from build-native/src after `make` (links the cmdline game objects):
 *   gcc -DHAVE_CONFIG_H -I. -I../../src -I../../src/game -o pln01_test ../../tests/pln01_trait_effects.c \
 *     -Wl,--allow-multiple-definition cfg.o gfxaux.o lbx.o lbxfont.o lbxgfx.o lbxpal.o lib.o log.o main.o menu.o \
 *     options.o pbx.o rnd.o util.o util_cstr.o util_math.o game/libgamemain.a game/libgame.a \
 *     ui/cmdline/libuicmdline.a game/libgame.a hw/nop/libhwnop.a os/unix/libos.a -lreadline && ./pln01_test
 */
/* PLN-01 self-check: production, research and factory cost trait effects. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "game.h"
#include "game_misc.h"
#include "game_planet.h"
#include "game_num.h"
#include "game_battle.h"
/* static battle priority functions are tested directly */
#include "../src/game/game_battle_human.c"

int main(void)
{
    static struct game_s g;
    planet_t *p = &g.planet[0];
    memset(&g, 0, sizeof(g));
    p->owner = PLAYER_0;
    p->special = PLANET_SPECIAL_RICH;
    /* no traits: same as vanilla */
    assert(game_adjust_prod_by_planet(100, p, RACE_HUMAN, PLANET_SLIDER_IND) == 200);
    assert(game_get_tech_prod(100, 100, RACE_HUMAN, p) == 100);
    /* Volcanic Rich = Rich x 1.25 */
    p->traits = PLANET_TRAIT_BIT(PLANET_TRAIT_VOLCANIC);
    assert(game_adjust_prod_by_planet(100, p, RACE_HUMAN, PLANET_SLIDER_IND) == 250);
    /* Crystalline: +25%, Silicoid +50% */
    p->special = PLANET_SPECIAL_NORMAL;
    p->traits = PLANET_TRAIT_BIT(PLANET_TRAIT_CRYSTALLINE);
    assert(game_adjust_prod_by_planet(100, p, RACE_HUMAN, PLANET_SLIDER_IND) == 125);
    assert(game_adjust_prod_by_planet(100, p, RACE_SILICOID, PLANET_SLIDER_IND) == 150);
    /* Low gravity -20% */
    p->traits = PLANET_TRAIT_BIT(PLANET_TRAIT_LOW_GRAVITY);
    assert(game_adjust_prod_by_planet(100, p, RACE_HUMAN, PLANET_SLIDER_IND) == 80);
    /* research +50% each for biosphere and magnetic */
    p->traits = PLANET_TRAIT_BIT(PLANET_TRAIT_UNUSUAL_BIOSPHERE);
    assert(game_get_tech_prod(100, 100, RACE_HUMAN, p) == 150);
    /* factory cost -25% */
    g.eto[PLAYER_0].factory_adj_cost = 20;
    p->traits = 0;
    assert(game_planet_get_fact_adj_cost(&g, p) == 20);
    p->traits = PLANET_TRAIT_BIT(PLANET_TRAIT_MINERAL_VEINS);
    assert(game_planet_get_fact_adj_cost(&g, p) == 15);
    /* toxic oceans halve terraforming */
    g.eto[PLAYER_0].have_terraform_n = 30;
    p->traits = PLANET_TRAIT_BIT(PLANET_TRAIT_TOXIC_OCEANS);
    assert(game_planet_get_terraform_n(&g.eto[PLAYER_0], p) == 15);
    /* size changes from add_trait, magnetic acts as nebula */
    memset(p, 0, sizeof(*p));
    p->max_pop1 = p->max_pop2 = p->max_pop3 = 100; p->battlebg = 3;
    game_planet_add_trait(p, PLANET_TRAIT_LOW_GRAVITY);
    assert(p->max_pop3 == 120);
    game_planet_add_trait(p, PLANET_TRAIT_MAGNETIC_ANOMALY);
    assert(p->battlebg == 0);
    /* hidden traits */
    p->traits = PLANET_TRAIT_BIT(PLANET_TRAIT_ANCIENT_RUINS) | PLANET_TRAIT_BIT(PLANET_TRAIT_VOLCANIC);
    p->traits_revealed = false;
    assert(game_planet_get_visible_traits(p) == PLANET_TRAIT_BIT(PLANET_TRAIT_VOLCANIC));
    {
        char buf[17];
        /* must not die on a small buffer */
        p->traits_revealed = true;
        assert(game_planet_get_traits_text(p, buf, sizeof(buf)) == 8 && strcmp(buf, "VOLCANIC") == 0);
    }
    /* forbidden pair */
    p->type = PLANET_TYPE_INFERNO; p->max_pop1 = 40;
    p->traits = PLANET_TRAIT_BIT(PLANET_TRAIT_LOW_GRAVITY);
    assert(!game_planet_trait_allowed(p, PLANET_TRAIT_VOLCANIC));
    p->traits = 0;
    assert(game_planet_trait_allowed(p, PLANET_TRAIT_VOLCANIC));
    /* Dense rings: the side attacking the planet owner loses 1 priority */
    {
        static struct battle_s bt;
        memset(&bt, 0, sizeof(bt));
        bt.items_num = 2;
        bt.planet_side = SIDE_L;
        bt.item[0].side = SIDE_NONE;    /* planet */
        bt.item[1].side = SIDE_L; bt.item[1].complevel = 2; /* defender */
        bt.item[2].side = SIDE_R; bt.item[2].complevel = 2; /* attacker, equal */
        bt.s[SIDE_L].race = RACE_HUMAN;
        bt.s[SIDE_R].race = RACE_HUMAN;
        assert(game_battle_get_priority(&bt, &bt.item[2], RACE_HUMAN) == 2);
        bt.dense_rings = true;
        assert(game_battle_get_priority(&bt, &bt.item[2], RACE_HUMAN) == 1);
        assert(game_battle_get_priority(&bt, &bt.item[1], RACE_HUMAN) == 2);
        assert(game_battle_get_priority(&bt, &bt.item[0], RACE_HUMAN) == 0);
        game_battle_build_priority(&bt);
        assert(bt.priority[0] == 1);    /* defender now moves first */
    }
    /* PLN-02 focus: +15 % on its sliders only, stacks with traits */
    {
        static planet_t q;
        memset(&q, 0, sizeof(q));
        q.special = PLANET_SPECIAL_NORMAL;
        q.focus = PLANET_FOCUS_INDUSTRIAL;
        assert(game_adjust_prod_by_planet(100, &q, RACE_HUMAN, PLANET_SLIDER_IND) == 115);
        assert(game_adjust_prod_by_planet(100, &q, RACE_HUMAN, PLANET_SLIDER_SHIP) == 100);
        q.focus = PLANET_FOCUS_MILITARY;
        assert(game_adjust_prod_by_planet(100, &q, RACE_HUMAN, PLANET_SLIDER_DEF) == 115);
        q.focus = PLANET_FOCUS_RESEARCH;
        assert(game_get_tech_prod(100, 100, RACE_HUMAN, &q) == 115);
        q.traits = PLANET_TRAIT_BIT(PLANET_TRAIT_UNUSUAL_BIOSPHERE);
        assert(game_get_tech_prod(100, 100, RACE_HUMAN, &q) == 172);   /* 150 + 15 % */
    }
    puts("PLN-01 trait effects: all checks passed");
    return 0;
}
