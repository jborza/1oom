#ifndef INC_1OOM_UIEMPIRESTATS_H
#define INC_1OOM_UIEMPIRESTATS_H

#include "types.h"

struct game_s;
struct input_token_s;

extern int ui_cmd_empirehistory(struct game_s *g, int api, struct input_token_s *param, int num_param, void *var);
extern int ui_cmd_empirepolicy(struct game_s *g, int api, struct input_token_s *param, int num_param, void *var);
extern int ui_cmd_dipmemory(struct game_s *g, int api, struct input_token_s *param, int num_param, void *var);
extern int ui_cmd_spynet(struct game_s *g, int api, struct input_token_s *param, int num_param, void *var);
extern int ui_cmd_battles(struct game_s *g, int api, struct input_token_s *param, int num_param, void *var);
extern int ui_cmd_planet_project(struct game_s *g, int api, struct input_token_s *param, int num_param, void *var);
extern int ui_cmd_state(struct game_s *g, int api, struct input_token_s *param, int num_param, void *var);
extern int ui_cmd_turnlog(struct game_s *g, int api, struct input_token_s *param, int num_param, void *var);
extern int ui_cmd_achievements(struct game_s *g, int api, struct input_token_s *param, int num_param, void *var);
extern int ui_cmd_commanders(struct game_s *g, int api, struct input_token_s *param, int num_param, void *var);
extern int ui_cmd_advanced(struct game_s *g, int api, struct input_token_s *param, int num_param, void *var);
extern int ui_cmd_empirestats(struct game_s *g, int api, struct input_token_s *param, int num_param, void *var);

#endif
