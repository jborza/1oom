#ifndef INC_1OOM_GAME_STAT_H
#define INC_1OOM_GAME_STAT_H

#include "game_types.h"

struct game_s;

extern int game_stat_fleet(const struct game_s *g, player_id_t pi);
extern int game_stat_tech(const struct game_s *g, player_id_t pi);
extern int game_stat_prod(const struct game_s *g, player_id_t pi);
extern int game_stat_pop(const struct game_s *g, player_id_t pi);
extern int game_stat_planets(const struct game_s *g, player_id_t pi);

struct game_stats_s {
    player_id_t p[PLAYER_NUM];
    uint8_t v[6][PLAYER_NUM];
    int num;
};

extern void game_stats_all(struct game_s *g, player_id_t api, struct game_stats_s *d);
extern int game_stat_sample(const struct game_s *g, player_id_t pi, int s); /* s: 0..4 as in game_stats_s, 0..100 */
extern void game_stat_history_record(struct game_s *g);
/* UI-06 */
extern void game_turnlog_add(struct game_s *g, uint8_t mask, const char *fmt, ...);
extern void game_turnlog_begin_turn(struct game_s *g);
extern void game_turnlog_end_turn(struct game_s *g);

#endif
