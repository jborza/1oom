#include "config.h"

#include <stdio.h>
#include <stdlib.h>

#include "ui.h"
#include "game.h"
#include "game_save.h"
#include "game_shipdesign.h"
#include "game_turn_start.h"
#include "lib.h"
#include "log.h"
#include "types.h"
#include "uicheat.h"
#include "uicmds.h"
#include "uidefs.h"
#include "uidesign.h"
#include "uiempire.h"
#include "uiempirereport.h"
#include "uiempirestats.h"
#include "uifinished.h"
#include "uifleet.h"
#include "uihelp.h"
#include "uiinput.h"
#include "uiload.h"
#include "uiplanet.h"
#include "uiraces.h"
#include "uispecs.h"
#include "uiswitch.h"
#include "uitech.h"
#include "uiview.h"
#include "util.h"

/* -------------------------------------------------------------------------- */

static int cmd_next(struct game_s *g, int api, struct input_token_s *param, int num_param, void *var)
{
    return 0;
}

static const struct input_cmd_s * const cmdsptr_turn[3];

static const struct input_cmd_s cmds_turn[] = {
    { "?", NULL, "Help", 0, 0, 0, ui_cmd_help, (void *)cmdsptr_turn },
    { "n", NULL, "Next turn", 0, 0, 0, cmd_next, 0 },
    { "v", "[RANGE] [+DIST] [FILTERS]", "View galaxy up to RANGE and or DIST from planet\nFILTERS: Planet, Fleet, Transport,\n         mY, Opponent,\n         Unexplored, eXplored,\n         uNcolonized, Colonized", 0, 3, 0, ui_cmd_view, 0 },
    { "l", "[PLANET|*]", "Look at planet", 0, 1, 0, ui_cmd_planet_look, 0 },
    { "g", "PLANET", "Go to planet", 1, 1, 0, ui_cmd_planet_go, 0 },
    { "s", "SLIDER VALUE", "Set planet slider\nSLIDER is s, d, i, e or t\nVALUE can be +N or -N for relative adjustment", 2, 2, 0, ui_cmd_planet_slider, 0 },
    { "sl", "SLIDER", "Toggle planet slider lock", 1, 1, 0, ui_cmd_planet_slider_lock, 0 },
    { "b", "[SHIP]", "Select ship to build", 0, 1, 0, ui_cmd_planet_build, 0 },
    { "bscrap", "VALUE", "Scrap missile bases", 1, 1, 0, ui_cmd_planet_scrap_bases, 0 },
    { "preset", "[save] N", "Apply slider preset N (1..3) to this planet, or save its sliders as preset N", 1, 2, 0, ui_cmd_planet_preset, 0 },
    { "focus", "[b|i|m|r|g]", "Planet focus (if the rule is on): balanced, industrial,\nmilitary, research or growth; +15% to those sliders", 0, 1, 0, ui_cmd_planet_focus, 0 },
    { "spies", "[0..6]", "Spy networks (if the rule is on): show network levels; N watches player N\nwith counterintelligence (0 = nobody)", 0, 1, 0, ui_cmd_spynet, 0 },
    { "memory", NULL, "Diplomatic memory (if the rule is on): what each empire you know remembers about you", 0, 0, 0, ui_cmd_dipmemory, 0 },
    { "adv", NULL, "Advanced research (if the rule is on): advanced levels of finished fields and tech synergies", 0, 0, 0, ui_cmd_advanced, 0 },
    { "cmdr", "[N]", "Fleet commanders (if the rule is on): list, or post commander N to this planet", 0, 1, 0, ui_cmd_commanders, 0 },
    { "project", "[1..4]", "Planetary project (if the rule is on): show, or build 1 shipyard, 2 institute,\n3 mine, 4 fortress here for 250 BC from the reserve", 0, 1, 0, ui_cmd_planet_project, 0 },
    { "policy", "[0..5]", "Empire policy (if the rule is on): show, or set 0 balanced, 1 war economy,\n2 research drive, 3 industrial drive, 4 fortress, 5 growth; locked 10 years after a change", 0, 1, 0, ui_cmd_empirepolicy, 0 },
    { "gov", "[s|t|d|off]", "Colony governor: clean waste, build factories,\nthen put the rest into ships, tech or defense", 0, 1, 0, ui_cmd_planet_governor, 0 },
    { "reloc", "[PLANET]", "Relocate built ships to", 0, 1, 0, ui_cmd_planet_reloc, 0 },
    { "trans", "[PLANET NUM]", "Transport troops to", 0, 2, 0, ui_cmd_planet_trans, 0 },
    { "res", "[BC]", "Transfer reserves", 0, 1, 0, ui_cmd_planet_reserve, 0 },
    { "fs", "PLANET [NUM]*", "Send fleet to\nAll ships are sent if no NUM given", 1, 1 + NUM_SHIPDESIGNS, 0, ui_cmd_fleet_send, 0 },
    { "des", NULL, "Ship design", 0, 0, 0, ui_cmd_design, 0 },
    { "fleet", NULL, "Display fleets", 0, 0, 0, ui_cmd_fleet_list, 0 },
    { "scrap", "[SHIP]", "Scrap ship", 0, 1, 0, ui_cmd_fleet_scrap, 0 },
    { "refit", "FROM TO [NUM]", "Refit ships orbiting this planet from design FROM to TO\n(same hull; paid from reserve)", 2, 3, 0, ui_cmd_fleet_refit, 0 },
    { "specs", "[SHIP]", "Show fleet specs", 0, 1, 0, ui_cmd_fleet_specs, 0 },
    { "redir", "[#Fn|#Tn PLANET]", "Redirect fleet/transport to planet\nShows redirectable items if no params given", 0, 2, 0, ui_cmd_fleet_redir, 0 },
    { "t", "[FIELD]", "View technology\nFIELD is c, o, f, p, r or w\nShows sliders if no field given", 0, 1, 0, ui_cmd_tech_look, 0 },
    { "ts", "FIELD VALUE", "Set tech slider to value\nVALUE can be +N or -N for relative adjustment", 2, 2, 0, ui_cmd_tech_slider, 0 },
    { "tsl", "FIELD", "Toggle tech slider lock", 1, 1, 0, ui_cmd_tech_slider_lock, 0 },
    { "t=", NULL, "Equalize tech sliders", 0, 0, 0, ui_cmd_tech_equals, 0 },
    { "emp", NULL, "Empire overview", 0, 0, 0, ui_cmd_empire_look, 0 },
    { "tax", "VALUE", "Set tax (tenths of percent)\nVALUE can be +N or -N for relative adjustment", 1, 1, 0, ui_cmd_empire_tax, 0 },
    { "races", NULL, "Show races", 0, 0, 0, ui_cmd_races, 0 },
    { "stats", NULL, "Show stats", 0, 0, 0, ui_cmd_empirestats, 0 },
    { "state", NULL, "Machine-readable snapshot of what you know, one record per line\n(key=value fields, spaces in names as _), ending with \"end\"", 0, 0, 0, ui_cmd_state, 0 },
    { "achievements", NULL, "Achievements unlocked so far (kept across games in 1oom_achievements.txt)", 0, 0, 0, ui_cmd_achievements, 0 },
    { "log", NULL, "Turn history: what happened recently that you know of, newest first", 0, 0, 0, ui_cmd_turnlog, 0 },
    { "battles", NULL, "Combat statistics: totals per empire and the latest battles you know of", 0, 0, 0, ui_cmd_battles, 0 },
    { "history", "[STAT]", "Show stats history (STAT 0..4 = fleet tech prod pop planets, default all as totals)", 0, 1, 0, ui_cmd_empirehistory, 0 },
    { "spy", "RACE VALUE|MODE", "Set spy spending (tenths of percent) or mode (Hide, Esp., Sabotage)\nVALUE can be +N or -N for relative adjustment", 2, 2, 0, ui_cmd_spy, 0 },
    { "sec", "VALUE", "Set security spending (tenths of percent)\nVALUE can be +N or -N for relative adjustment", 1, 1, 0, ui_cmd_empire_security, 0 },
    { "rep", NULL, "Show report", 0, 0, 0, ui_cmd_empirereport, 0 },
    { "aud", NULL, "Audience", 0, 0, 0, ui_cmd_audience, 0 },
    { "galaxy", NULL, NULL, 0, 0, 0, ui_cmd_cheat_galaxy, 0 },
    { "events", NULL, NULL, 0, 0, 0, ui_cmd_cheat_events, 0 },
    { "moola", NULL, NULL, 0, 0, 0, ui_cmd_cheat_moola, 0 },
    { NULL, NULL, NULL, 0, 0, 0, NULL, 0 }
};

static const struct input_cmd_s * const cmdsptr_turn[3] = {
    cmds_turn,
    ui_cmds_opts,
    NULL
};

/* -------------------------------------------------------------------------- */

ui_turn_action_t ui_game_turn(struct game_s *g, int *load_game_i_ptr, int pi)
{
    ui_switch_1_opts(g, pi);
    game_turn_start_messages(g, pi);
    ui_finished_print_all(g, pi);
    while (1) {
        char *input;
        char prompt[80], buf_planet_name[PLANET_NAME_LEN];
        lib_sprintf(prompt, sizeof(prompt), "%s | %i | %s > ", g->emperor_names[pi], g->year + YEAR_BASE, ui_planet_str(g, pi, g->planet_focus_i[pi], buf_planet_name, sizeof(buf_planet_name)));
        input = ui_input_line(prompt);
        if ((ui_input_tokenize(input, cmdsptr_turn) == 0) && (ui_data.input.num > 0)) {
            if (ui_data.input.tok[0].type == INPUT_TOKEN_COMMAND) {
                const struct input_cmd_s *cmd;
                int v;
                cmd = ui_data.input.tok[0].data.cmd;
                v = cmd->handle(g, pi, &ui_data.input.tok[1], ui_data.input.num - 1, cmd->var);
                if (v >= 0) {
                    if (cmd->handle == cmd_next) {
                        return UI_TURN_ACT_NEXT_TURN;
                    }
                    if (cmd->handle == ui_cmd_load) {
                        *load_game_i_ptr = v;
                        return UI_TURN_ACT_LOAD_GAME;
                    }
                    if (cmd->handle == ui_cmd_quit) {
                        return UI_TURN_ACT_QUIT_GAME;
                    }
                }
            }
        }
    }
}

void ui_game_start(struct game_s *g)
{
    BOOLVEC_CLEAR(ui_data.players_viewing, PLAYER_NUM);
    fputs("Welcome! Type ? to get the list of commands.\n", stdout);
}

void ui_game_end(struct game_s *g)
{
}
