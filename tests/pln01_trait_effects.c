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

int main(void)
{
    static struct game_s g;
    planet_t *p = &g.planet[0];
    memset(&g, 0, sizeof(g));
    p->owner = PLAYER_0;
    p->special = PLANET_SPECIAL_RICH;
    /* no traits: same as vanilla */
    assert(game_adjust_prod_by_planet(100, p, RACE_HUMAN) == 200);
    assert(game_get_tech_prod(100, 100, RACE_HUMAN, p) == 100);
    /* Volcanic Rich = Rich x 1.25 */
    p->traits = PLANET_TRAIT_BIT(PLANET_TRAIT_VOLCANIC);
    assert(game_adjust_prod_by_planet(100, p, RACE_HUMAN) == 250);
    /* Crystalline: +25%, Silicoid +50% */
    p->special = PLANET_SPECIAL_NORMAL;
    p->traits = PLANET_TRAIT_BIT(PLANET_TRAIT_CRYSTALLINE);
    assert(game_adjust_prod_by_planet(100, p, RACE_HUMAN) == 125);
    assert(game_adjust_prod_by_planet(100, p, RACE_SILICOID) == 150);
    /* Low gravity -20% */
    p->traits = PLANET_TRAIT_BIT(PLANET_TRAIT_LOW_GRAVITY);
    assert(game_adjust_prod_by_planet(100, p, RACE_HUMAN) == 80);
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
    puts("PLN-01 trait effects: all checks passed");
    return 0;
}
