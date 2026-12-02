#ifndef INC_1OOM_UIDESIGNPAGE_H
#define INC_1OOM_UIDESIGNPAGE_H

/* SHP-03: screens built for 6 designs show them in pages of 6 (TAB switches) */

#include "game.h"
#include "lbxfont.h"
#include "uidefs.h"

#define UI_DESIGN_PAGE_LEN NUM_SHIPDESIGNS_VANILLA

/* first design index of the current page; resets to page 0 when there is no second page */
static inline int ui_design_page_first(const struct game_s *g, player_id_t api)
{
    if (g->eto[api].shipdesigns_num <= UI_DESIGN_PAGE_LEN) {
        ui_data.design_page = 0;
    }
    return ui_data.design_page * UI_DESIGN_PAGE_LEN;
}

/* one past the last design index of the current page */
static inline int ui_design_page_end(const struct game_s *g, player_id_t api)
{
    int n = ui_design_page_first(g, api) + UI_DESIGN_PAGE_LEN;
    return (n < g->eto[api].shipdesigns_num) ? n : g->eto[api].shipdesigns_num;
}

static inline bool ui_design_page_have_more(const struct game_s *g, player_id_t api)
{
    return g->eto[api].shipdesigns_num > UI_DESIGN_PAGE_LEN;
}

static inline void ui_design_page_toggle(const struct game_s *g, player_id_t api)
{
    ui_data.design_page = ui_design_page_have_more(g, api) ? (ui_data.design_page ^ 1) : 0;
}

/* small "TAB 7-10" / "TAB 1-6" hint, right-aligned at x, y */
static inline void ui_design_page_hint(const struct game_s *g, player_id_t api, int x, int y)
{
    if (ui_design_page_have_more(g, api)) {
        lbxfont_select(2, 0xa, 0, 0);
        lbxfont_print_str_right(x, y, ui_data.design_page ? "TAB 1-6" : "TAB 7-10", UI_SCREEN_W, ui_scale);
    }
}

/* the same paging for lists of the ship kinds present somewhere (num entries) */
static inline int ui_design_list_first(int num)
{
    if (num <= UI_DESIGN_PAGE_LEN) {
        ui_data.design_page = 0;
    }
    return ui_data.design_page * UI_DESIGN_PAGE_LEN;
}

static inline int ui_design_list_rows(int num)
{
    int n = num - ui_design_list_first(num);
    return (n < UI_DESIGN_PAGE_LEN) ? n : UI_DESIGN_PAGE_LEN;
}

static inline void ui_design_list_hint(int num, int x, int y)
{
    if (num > UI_DESIGN_PAGE_LEN) {
        lbxfont_select(2, 0xa, 0, 0);
        lbxfont_print_str_right(x, y, ui_data.design_page ? "TAB 1-6" : "TAB 7-10", UI_SCREEN_W, ui_scale);
    }
}

#endif
