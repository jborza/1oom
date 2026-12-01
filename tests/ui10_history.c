/* UI-10 self-check of the history table. Build like tests/pln01_trait_effects.c (see its header), replacing the source file. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "game.h"
#include "game_stat.h"

int main(void)
{
    static struct game_s g;
    struct game_history_s *h = &g.hist;
    memset(&g, 0, sizeof(g));
    g.players = 2;
    g.galaxy_stars = 1;
    g.planet[0].owner = PLAYER_0;
    for (g.year = 2; g.year < 2 + GAME_HISTORY_MAX; ++g.year) {
        g.eto[0].tech.percent[0] = g.year % 251;    /* tech stat = sum / 3, so a known per-year marker */
        game_stat_history_record(&g);
    }
    assert((h->num == GAME_HISTORY_MAX) && (h->step == 1) && (h->year0 == 2));
    /* the next year halves the table and keeps every other sample */
    g.eto[0].tech.percent[0] = 99;
    game_stat_history_record(&g);
    assert((h->step == 2) && (h->num == GAME_HISTORY_MAX / 2 + 1));
    assert(h->v[1][0][1] == ((2 + 2) % 251) / 3);
    assert(h->v[h->num - 1][0][1] == 99 / 3);
    /* odd years are skipped now */
    ++g.year;
    game_stat_history_record(&g);
    assert(h->num == GAME_HISTORY_MAX / 2 + 1);
    /* going back to an earlier year (loading an older save in place) truncates */
    g.year = 12;
    game_stat_history_record(&g);
    assert(h->num == 6);
    /* a gap repeats the last sample */
    g.year = 18;
    game_stat_history_record(&g);
    assert((h->num == 9) && (h->v[7][0][1] == h->v[5][0][1]));
    puts("ui10_history: ok");
    return 0;
}
