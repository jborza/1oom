#include "config.h"

#include <stdio.h>

#include "uiempirestatus.h"
#include "comp.h"
#include "game.h"
#include "game_stat.h"
#include "game_str.h"
#include "kbd.h"
#include "lbx.h"
#include "lbxfont.h"
#include "lbxgfx.h"
#include "lbxpal.h"
#include "lib.h"
#include "types.h"
#include "uidelay.h"
#include "uidefs.h"
#include "uidraw.h"
#include "uiobj.h"

/* -------------------------------------------------------------------------- */

struct empirestatus_data_s {
    struct game_s *g;
    uint8_t *gfx;
    struct game_stats_s st;
    bool history;   /* UI-10: line graphs instead of bars */
    bool battles;   /* CBT-03: combat statistics instead of bars */
    bool log;       /* UI-06: turn log instead of bars */
    bool ach;       /* UI-11: achievements instead of bars */
    player_id_t api;
};

/* CBT-03 */
static const char *empirestatus_party_name(const struct game_s *g, int party)
{
    static const char *monsters[] = { "Crystal", "Amoeba", "Guardian" };
    if (party < PLAYER_NUM) {
        return game_str_tbl_race[g->eto[party].race];
    }
    party -= PLAYER_NUM;
    return (party < 3) ? monsters[party] : "?";
}

static void empirestatus_draw_achievements(const struct empirestatus_data_s *d)
{
    char buf[96];
    ui_draw_filled_rect(5, 24, 314, 194, 0x3a, ui_scale);
    lbxfont_select(2, 6, 0, 0);
    lbxfont_print_str_normal(12, 28, "Achievements (kept across all your games)", UI_SCREEN_W, ui_scale);
    for (int i = 0; i < GAME_ACHIEVEMENT_NUM; ++i) {
        int y = game_achievement_year(i), ty = 42 + i * 14;
        lbxfont_select(2, y ? 0xd : 6, 0, 0);
        lbxfont_print_str_normal(12, ty, game_achievement_name(i), UI_SCREEN_W, ui_scale);
        if (y) {
            lib_sprintf(buf, sizeof(buf), "%s - %i", game_achievement_desc(i), y);
        } else {
            lib_sprintf(buf, sizeof(buf), "%s", game_achievement_desc(i));
        }
        lbxfont_print_str_normal(110, ty, buf, UI_SCREEN_W, ui_scale);
    }
}

static void empirestatus_draw_log(const struct empirestatus_data_s *d)
{
    const struct game_s *g = d->g;
    const struct game_turnlog_s *tl = &(g->turnlog);
    char buf[GAME_TURNLOG_LEN + 8];
    int y = 28, shown = 0;
    ui_draw_filled_rect(5, 24, 314, 194, 0x3a, ui_scale);
    lbxfont_select(2, 6, 0, 0);
    for (int i = 0; i < tl->num; ++i) {
        int h;
        if (!(tl->e[i].mask & (1 << d->api))) {
            continue;
        }
        lib_sprintf(buf, sizeof(buf), "%i  %s", tl->e[i].year + YEAR_BASE, tl->e[i].text);
        h = lbxfont_calc_split_str_h(296, buf);
        if ((y + h) > 192) {
            break;
        }
        lbxfont_print_str_split(12, y, 296, buf, 0, UI_SCREEN_W, UI_SCREEN_H, ui_scale);
        y += h + 2;
        ++shown;
    }
    if (shown == 0) {
        lbxfont_print_str_normal(12, y, "Nothing recorded yet.", UI_SCREEN_W, ui_scale);
    }
}

static void empirestatus_draw_battles(const struct empirestatus_data_s *d)
{
    const struct game_s *g = d->g;
    const struct game_stats_s *st = &(d->st);
    const struct game_battlelog_s *bl = &(g->battlelog);
    char buf[96];
    int y = 40, shown = 0;
    ui_draw_filled_rect(5, 24, 314, 194, 0x3a, ui_scale);
    lbxfont_select(2, 6, 0, 0);
    lbxfont_print_str_normal(14, 28, "Empire", UI_SCREEN_W, ui_scale);
    lbxfont_print_str_right(120, 28, "Battles", UI_SCREEN_W, ui_scale);
    lbxfont_print_str_right(160, 28, "Won", UI_SCREEN_W, ui_scale);
    lbxfont_print_str_right(225, 28, "Ships lost", UI_SCREEN_W, ui_scale);
    lbxfont_print_str_right(305, 28, "Ships destroyed", UI_SCREEN_W, ui_scale);
    ui_draw_line1(12, 35, 308, 35, 0, ui_scale);
    for (int i = 0; i < st->num; ++i, y += 7) {
        player_id_t pi = st->p[i];
        ui_draw_filled_rect(12, y + 1, 14, y + 3, tbl_banner_color2[g->eto[pi].banner], ui_scale);
        lbxfont_print_str_normal(18, y, game_str_tbl_race[g->eto[pi].race], UI_SCREEN_W, ui_scale);
        lbxfont_print_num_right(120, y, bl->fought[pi], UI_SCREEN_W, ui_scale);
        lbxfont_print_num_right(160, y, bl->won[pi], UI_SCREEN_W, ui_scale);
        lbxfont_print_num_right(225, y, bl->ships_lost[pi], UI_SCREEN_W, ui_scale);
        lbxfont_print_num_right(305, y, bl->ships_killed[pi], UI_SCREEN_W, ui_scale);
    }
    y += 4;
    ui_draw_line1(12, y, 308, y, 0, ui_scale);
    y += 4;
    lbxfont_print_str_normal(14, y, "Latest battles you know of (ships before -> after)", UI_SCREEN_W, ui_scale);
    y += 9;
    for (int i = 0; (i < bl->num) && (y < 186); ++i) {
        const struct game_battle_rec_s *r = &(bl->rec[i]);
        if ((r->att != d->api) && (r->def != d->api) && BOOLVEC_IS0(g->planet[r->planet].explored, d->api)) {
            continue;
        }
        lib_sprintf(buf, sizeof(buf), "%i %s: %s %i->%i vs %s %i->%i, %s won", r->year + YEAR_BASE, g->planet[r->planet].name,
                    empirestatus_party_name(g, r->att), r->att_before, r->att_after,
                    empirestatus_party_name(g, r->def), r->def_before, r->def_after, empirestatus_party_name(g, r->winner));
        lbxfont_print_str_normal(14, y, buf, UI_SCREEN_W, ui_scale);
        y += 7;
        ++shown;
    }
    if (shown == 0) {
        lbxfont_print_str_normal(14, y, "None yet.", UI_SCREEN_W, ui_scale);
    }
}

/* UI-10: value of stat s (0..5, 5 = total relative to the leader) for list entry i in history sample r */
static int empirestatus_hist_v(const struct game_s *g, const struct game_stats_s *st, int r, int s, int i)
{
    const struct game_history_s *h = &(g->hist);
    int sum[PLAYER_NUM], maxsum = 0;
    if (s < GAME_HISTORY_STATS) {
        return h->v[r][st->p[i]][s];
    }
    for (int j = 0; j < st->num; ++j) {
        sum[j] = 0;
        for (int k = 0; k < GAME_HISTORY_STATS; ++k) {
            sum[j] += h->v[r][st->p[j]][k];
        }
        SETMAX(maxsum, sum[j]);
    }
    return maxsum ? ((sum[i] * 100) / maxsum) : 0;
}

static void empirestatus_draw_history(const struct empirestatus_data_s *d, int s, int x, int y)
{
    const struct game_s *g = d->g;
    const struct game_stats_s *st = &(d->st);
    const struct game_history_s *h = &(g->hist);
    const int gx = x + 35, gw = 100, gy = y + 1, gh = 40;
    int vmax = 10;  /* each graph is scaled to its own peak, so small values stay readable */
    for (int r = 0; r < h->num; ++r) {
        for (int i = 0; i < st->num; ++i) {
            SETMAX(vmax, empirestatus_hist_v(g, st, r, s, i));
        }
    }
    ui_draw_line1(gx, gy + gh, gx + gw, gy + gh, 0, ui_scale);
    ui_draw_line1(gx, gy, gx, gy + gh, 0, ui_scale);
    for (int i = 0; i < st->num; ++i) {
        uint8_t c = tbl_banner_color2[g->eto[st->p[i]].banner];
        int px = gx, py = gy + gh - (empirestatus_hist_v(g, st, 0, s, i) * gh) / vmax;
        if (h->num == 1) {
            ui_draw_pixel(px, py, c, ui_scale);
        }
        for (int r = 1; r < h->num; ++r) {
            int nx = gx + (r * gw) / (h->num - 1);
            int ny = gy + gh - (empirestatus_hist_v(g, st, r, s, i) * gh) / vmax;
            ui_draw_line1(px, py, nx, ny, c, ui_scale);
            px = nx;
            py = ny;
        }
    }
}

static void empirestatus_data_load(struct empirestatus_data_s *d)
{
    d->gfx = lbxfile_item_get(LBXFILE_BACKGRND, 2);
}

static void empirestatus_data_free(struct empirestatus_data_s *d)
{
    lbxfile_item_release(LBXFILE_BACKGRND, d->gfx);
}

static void empirestatus_draw_cb(void *vptr)
{
    struct empirestatus_data_s *d = vptr;
    const struct game_s *g = d->g;
    const struct game_stats_s *st = &(d->st);

    ui_draw_color_buf(0x3a);
    lbxgfx_draw_frame(0, 0, d->gfx, UI_SCREEN_W, ui_scale);

    lbxfont_select_set_12_4(4, 0xf, 0, 0);
    lbxfont_print_str_center(160, 9, game_str_ra_stats, UI_SCREEN_W, ui_scale);
    lbxfont_select_set_12_4(5, 5, 0, 0);
    lbxfont_print_str_normal(15, 11, game_str_year, UI_SCREEN_W, ui_scale);
    lbxfont_print_num_normal(42, 11, g->year + YEAR_BASE, UI_SCREEN_W, ui_scale);
    if (d->ach) {
        lbxfont_print_str_right(305, 11, "(A) Bars", UI_SCREEN_W, ui_scale);
        empirestatus_draw_achievements(d);
        return;
    }
    if (d->log) {
        lbxfont_print_str_right(305, 11, "(L) Bars", UI_SCREEN_W, ui_scale);
        empirestatus_draw_log(d);
        return;
    }
    if (d->battles) {
        lbxfont_print_str_right(305, 11, "(B) Bars", UI_SCREEN_W, ui_scale);
        empirestatus_draw_battles(d);
        return;
    }
    if (d->history && (g->hist.num > 0)) {
        char buf[32];
        lib_sprintf(buf, sizeof(buf), "%i-%i  (H) Bars", g->hist.year0 + YEAR_BASE, g->hist.year0 + (g->hist.num - 1) * g->hist.step + YEAR_BASE);
        lbxfont_print_str_right(305, 11, buf, UI_SCREEN_W, ui_scale);
    } else {
        lbxfont_print_str_right(305, 11, d->history ? "No history yet  (H) Bars" : "(H)(B)(L)(A)", UI_SCREEN_W, ui_scale);
    }

    lbxfont_select(2, 6, 0, 0);
    for (int s = 0; s < 6; ++s) {
        if (d->history && (g->hist.num > 0)) {
            empirestatus_draw_history(d, s, (s / 3) * 156 + 11, (s % 3) * 57 + 38);
        }
        for (int i = 0; i < st->num; ++i) {
            player_id_t pi;
            const empiretechorbit_t *e;
            int x, y;
            uint8_t v;
            x = (s / 3) * 156 + 11;
            y = (s % 3) * 57 + i * 7 + 38;
            pi = st->p[i];
            e = (&g->eto[pi]);
            lbxfont_print_str_normal(x, y, game_str_tbl_race[e->race], UI_SCREEN_W, ui_scale);
            if (d->history) {
                ui_draw_filled_rect(x + 31, y + 1, x + 33, y + 3, tbl_banner_color2[e->banner], ui_scale);
                continue;
            }
            v = st->v[s][i];
            if (v) {
                ui_draw_filled_rect(x + 35, y + 1, x + 34 + v, y + 2, tbl_banner_color2[e->banner], ui_scale);
                if (v > 1) {
                    ui_draw_line1(x + 35, y + 3, x + 33 + v, y + 3, 0, ui_scale);
                }
            }
        }
    }
}

/* -------------------------------------------------------------------------- */

void ui_empirestatus(struct game_s *g, player_id_t api)
{
    struct empirestatus_data_s d;
    bool flag_done = false;
    int16_t oi_hist_prev = UIOBJI_INVALID, oi_btl_prev = UIOBJI_INVALID, oi_log_prev = UIOBJI_INVALID, oi_ach_prev = UIOBJI_INVALID;

    empirestatus_data_load(&d);
    d.g = g;
    d.history = false;
    d.battles = false;
    d.log = false;
    d.ach = false;
    d.api = api;

    game_stats_all(g, api, &(d.st));

    uiobj_table_clear();
    uiobj_set_help_id(15);
    uiobj_set_callback_and_delay(empirestatus_draw_cb, &d, 1);

    while (!flag_done) {
        int16_t oi, oi_hist = UIOBJI_INVALID;
        oi = uiobj_handle_input_cond();
        ui_delay_prepare();
        if ((oi != UIOBJI_NONE) && (oi == oi_hist_prev)) {
            d.history = !d.history;
            d.battles = false;
            d.log = false;
            d.ach = false;
        } else if ((oi != UIOBJI_NONE) && (oi == oi_btl_prev)) {
            d.battles = !d.battles;
            d.history = false;
            d.log = false;
            d.ach = false;
        } else if ((oi != UIOBJI_NONE) && (oi == oi_log_prev)) {
            d.log = !d.log;
            d.history = false;
            d.battles = false;
            d.ach = false;
        } else if ((oi != UIOBJI_NONE) && (oi == oi_ach_prev)) {
            d.ach = !d.ach;
            d.history = false;
            d.battles = false;
            d.log = false;
        } else if (oi != UIOBJI_NONE) {
            flag_done = true;
        }
        if (!flag_done) {
            empirestatus_draw_cb(&d);
            uiobj_table_clear();
            oi_hist = uiobj_add_mousearea(220, 8, 310, 18, MOO_KEY_h);   /* before the catch-all area */
            uiobj_add_mousearea_all(MOO_KEY_SPACE);
            oi_hist_prev = oi_hist;
            oi_btl_prev = uiobj_add_inputkey(MOO_KEY_b);
            oi_log_prev = uiobj_add_inputkey(MOO_KEY_l);
            oi_ach_prev = uiobj_add_inputkey(MOO_KEY_a);
            ui_draw_finish();
            ui_delay_ticks_or_click(1);
        }
    }

    uiobj_unset_callback();
    uiobj_set_help_id(-1);
    empirestatus_data_free(&d);
}
