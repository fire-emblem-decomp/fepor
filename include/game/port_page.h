#ifndef FEPOR_PORT_PAGE_H
#define FEPOR_PORT_PAGE_H

// the port's own page, which F1 or the menu button of the controller opens from anywhere and the Controls row of PC Settings from the game's menus: the bindings,
// the texture folders and the help. it is drawn over the picture with the art and the font of the player's disc, so it works
// while a movie plays or a chapter loads. the game stands still behind it and hears none of the input

#ifdef __cplusplus
extern "C" {
#endif

typedef enum { FEPOR_PAGE_CONTROLS, FEPOR_PAGE_TEXTURES, FEPOR_PAGE_HELP, FEPOR_PAGE_COUNT } FeporPageId;

// after aurora and the controls are up
void fepor_page_init(void);
// before the disc closes
void fepor_page_shutdown(void);
// opens the page. FROM_MENU says a game menu did, so the page doesn't tell where the other settings are
void fepor_page_open(FeporPageId PAGE, int FROM_MENU);
// 1 while the game has to stand still: the page is open and has a frame to draw in
int fepor_page_holds(void);
// inside an open aurora frame with an ImGui one, once per presented frame
void fepor_page_draw(void);
// instead of fepor_page_draw in a frame that has no ImGui one
void fepor_page_skip(void);
// after a frame was presented
void fepor_page_presented(void);
// draws the centred skipping sign over the dimmed frame in the game's menu font
void fepor_page_draw_skip_sign(const char *WORD);
// draws the frame rate in the top right corner in the game's menu font. 0 when the font can't be had, then nothing is drawn
int fepor_page_draw_fps(float RATE);

// the language the game shows, 0 to 4 as fepor_option_language (port_pc_settings.cpp)
int fepor_page_language(void);

typedef struct {
  int OPEN;
  int PAGE;
  int ROW;
  // the first line of the list on screen
  int TOP;
  unsigned int OPENED;
  unsigned int DRAWS;
  // the art came from the disc and the font with it
  int ART;
  // how often and how long the game stood still, and what moved meanwhile, which has to be nothing
  unsigned int HOLDS;
  unsigned int HOLD_FRAMES;
  unsigned long long TICK_DELTA;
  unsigned long long RETRACE_DELTA;
  long long OS_US;
  long long GAME_US;
} FeporPageStats;
void fepor_page_stats(FeporPageStats *STATS);
// what the Controls page shows for each slot, as state rows
void fepor_page_rows(void (*EMIT)(const char *KEY, const char *VALUE));
// main.c adds a finished hold
void fepor_page_hold_done(const FeporPageStats *HOLD);

#ifdef __cplusplus
}
#endif

#endif
