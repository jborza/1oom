/* DIP-05 self-check. Build like tests/pln01_trait_effects.c (see its header), replacing the source file. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "game.h"
#include "game_diplo.h"

int main(void)
{
    static struct game_s g;
    struct game_dipmem_s *dm = &g.dipmem;
    memset(&g, 0, sizeof(g));
    g.players = 3;
    g.year = 100;
    g.eto[1].trait1 = TRAIT1_HONORABLE;
    g.eto[2].trait1 = TRAIT1_RUTHLESS;
    /* off: nothing recorded, target unchanged */
    game_diplo_memory_add(&g, 1, 0, -40, 9);
    assert((dm->mem[1][0] == 0) && (game_diplo_memory_target(&g, 1, 0, 10) == 10));
    g.rules_dipmemory = true;
    /* the same attack weighs more on an honorable empire than on a ruthless one */
    game_diplo_memory_add(&g, 1, 0, -40, 9);
    game_diplo_memory_add(&g, 2, 0, -40, 9);
    assert((dm->mem[1][0] == -30) && (dm->mem[2][0] == -10));
    assert((dm->num[1][0] == 1) && (dm->ev[1][0][0].dtype == 9) && (dm->ev[1][0][0].v == -30) && (dm->ev[1][0][0].year == 100));
    /* small acts change the score but are not listed */
    game_diplo_memory_add(&g, 1, 0, 4, 2);
    assert((dm->mem[1][0] == -28) && (dm->num[1][0] == 1));
    /* clamped, newest event first, at most GAME_DIPMEM_EVENTS kept */
    for (int i = 0; i < 10; ++i) {
        g.year = 101 + i;
        game_diplo_memory_add(&g, 1, 0, -40, GAME_DIPMEM_TYPE_TREATY);
    }
    assert((dm->mem[1][0] == -GAME_DIPMEM_MAX) && (dm->num[1][0] == GAME_DIPMEM_EVENTS) && (dm->ev[1][0][0].year == 110));
    /* the drift target moves by the memory, within -100..100 */
    assert(game_diplo_memory_target(&g, 1, 0, 10) == -50);
    assert(game_diplo_memory_target(&g, 1, 0, -60) == -100);
    /* honorable empires forget every 4 years, others every 2 */
    for (g.year = 112; g.year < 120; ++g.year) {
        game_diplo_memory_decay(&g);
    }
    assert((dm->mem[1][0] == -GAME_DIPMEM_MAX + 2) && (dm->mem[2][0] == -10 + 4));
    puts("dip05_memory: ok");
    return 0;
}
