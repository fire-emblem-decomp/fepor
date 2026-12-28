#ifndef GAME_PORT_PC_SETTINGS_H
#define GAME_PORT_PC_SETTINGS_H

#include "m2c/m2c_prelude.h"
#include "game/screen/config_work.h"

// the PC Settings page in the game's own menus. it is a process with the Options screen's work record and STATE 1, so
// config_screen.c draws its frame, list, cursor and prompts, and these hooks give it the rows. the Options list gets one more
// row that opens it. every macro is the original expression unless FEPOR_RUNTIME is defined

#ifdef FEPOR_RUNTIME
PORT_C_BEGIN
// 1 when the menus show PC Settings. test runs (FEPOR_WINDOW=background) hide it, so routes that count rows play the
// original menus. FEPOR_PC_SETTINGS=1 or 0 forces either
int fepor_pc_entries(void);
// the Options list: its row count, its entries made from the 22 of ORIGINAL, and the original row a list row stands for. the
// last row is the hidden one of the original, so PC Settings sits inside the list
int fepor_pc_config_rows(void);
ConfigEntry *fepor_pc_config_entries(const ConfigModeProc *PROC, ConfigEntry *ORIGINAL);
int fepor_pc_config_row(const ConfigModeProc *PROC, int ROW);
// 1 when the cursor is on the PC Settings row, which takes the input. A opens the page
int fepor_pc_config_input(ConfigModeProc *PROC, u32 PRESS);
// draws a row of the page or the PC Settings row, 0 for a row the original code draws
int fepor_pc_draw_row(ConfigModeProc *PROC, int ROW, f32 X, f32 Y);
// the pictures the title plaque comes from, and the page's title on it, nothing for the Options screen
ResFixHdr *fepor_pc_plaque(const ConfigModeProc *PROC);
void fepor_pc_draw_title(const ConfigModeProc *PROC);

typedef struct {
  // the cursor, the first visible row, and the furthest pixel a row or a help line reached since the page opened
  int ROW;
  int TOP;
  int ROW_RIGHT;
  int HELP_RIGHT;
  int ENABLED;
  const char *NAME;
  const char *OPENER;
} FeporPcStats;
// 0 while the page is closed
int fepor_pc_stats(FeporPcStats *STATS);

// config_screen.c
void ConfigShow(ConfigModeProc *arg0);
void ConfigHide(ConfigModeProc *arg0);
void ConfigDrawRow(ConfigModeProc *o, u32 idx, f32 x, f32 y);
void ConfigDraw(ConfigModeProc *w);
PORT_C_END

#define PORT_CONFIG_ROWS fepor_pc_config_rows()
#define PORT_CONFIG_ENTRIES(P) fepor_pc_config_entries(P, ConfigRows)
#define PORT_CONFIG_ROW(P, I) fepor_pc_config_row(P, I)
#define PORT_CONFIG_INPUT(P, PRESS) if (fepor_pc_config_input(P, PRESS)) return;
#define PORT_CONFIG_DRAW_ROW(P, I, X, Y) if (fepor_pc_draw_row(P, I, X, Y)) return;
#define PORT_CONFIG_PLAQUE(P) fepor_pc_plaque(P)
#define PORT_CONFIG_DRAW_TITLE(P) fepor_pc_draw_title(P);
#else
#define PORT_CONFIG_ROWS 0x16
#define PORT_CONFIG_ENTRIES(P) ConfigRows
#define PORT_CONFIG_ROW(P, I) (I)
#define PORT_CONFIG_INPUT(P, PRESS)
#define PORT_CONFIG_DRAW_ROW(P, I, X, Y)
#define PORT_CONFIG_PLAQUE(P) (P)->W.TEXTURES
#define PORT_CONFIG_DRAW_TITLE(P)
#endif

#endif
