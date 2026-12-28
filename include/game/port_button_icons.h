#ifndef FEPOR_PORT_BUTTON_ICONS_H
#define FEPOR_PORT_BUTTON_ICONS_H

// ui.button_icons. the game's texts and screens show the buttons of the pad or keyboard in the player's hands in place of the
// GameCube's. the icon follows the binding: it is the button that does the action now. every macro is the original code under
// mwcc, and with the GameCube set nothing here draws. the code is in port/src/host/port_button_icons.cpp

#ifndef __MWERKS__
#ifdef __cplusplus
extern "C" {
#endif
// after fepor_controls_init: the layer that sees which device was used last
void fepor_icons_init(void);
// the window thread, once per tick
void fepor_icons_tick(void);
#ifdef __cplusplus
}
#endif
#endif

#ifdef FEPOR_RUNTIME
#include "m2c/m2c_prelude.h"
#include "game/map/ctrl_info_work.h"
#include "game/tex_obj.h"

PORT_C_BEGIN
// a cell of window/icon.tpl (the number of a #P code) in a text
typedef struct {
  // our own picture, SPAN game pixels wide and 24 high, of which the cell shows 24 from U on
  TexObj *TEXTURE;
  f32 U;
  f32 SPAN;
  // without a picture: the cell of the game's sheet that stands for the bound button (an adapter's own buttons can be rebound
  // too), its width in cells, and which half of a wide code this is, of WIDE cells
  s32 CELL;
  s32 CELLS;
  s32 HALF;
  s32 WIDE;
} FeporIconCell;
// 0 when the cell is drawn as it is
int fepor_icon_cell(int CODE, FeporIconCell *OUT);

// the button picture in the corner of the map (CtrlInfoDraw), laid out as the pad. 0 when the original draws it
int fepor_icon_corner(SidebarProc *OBJECT, int STYLE);
// one button of the original picture (0 to 5: A B X Y Z Start), drawn as a key, or as the button an adapter has the action on. 0 when
// the original draws it
int fepor_icon_corner_button(SidebarProc *OBJECT, int BUTTON, f32 X, f32 Y, f32 Z);

// "Press START" on the title (TitleDraw). TEXTURE is the picture with the words. 0 when the original draws it
int fepor_icon_title(TexObj *TEXTURE, u16 WIDTH, u16 HEIGHT, u8 LIGHT);

// the two sticks, the C stick, A and B in the picture of the screen setting (ScreenAdjustDraw)
void fepor_icon_screen_setting(void);

// the word START in a dialogue: how many characters of TEXT the Start icon stands for, 0 for none
int fepor_icon_start_word(const char *TEXT);
PORT_C_END

#define PORT_CORNER_LAYOUT(OBJECT, STYLE) if (fepor_icon_corner(OBJECT, STYLE)) {} else
#define PORT_CORNER_BUTTON(OBJECT, BUTTON, X, Y, Z) if (!fepor_icon_corner_button(OBJECT, BUTTON, X, Y, Z))
#define PORT_TITLE_BUTTON(TEXTURE, WIDTH, HEIGHT, LIGHT) if (fepor_icon_title(TEXTURE, WIDTH, HEIGHT, LIGHT)) return;
#define PORT_SCREEN_SETTING_BUTTONS() fepor_icon_screen_setting();
// a dialogue reads the word START as the code of the Start icon: the markup test, its length, the next character and the step
// over the word once the code is out
static inline char fepor_icon_talk_next(char **TEXT, int AT, int WORD) {
  if (!WORD) return *(*TEXT)++;
  if (AT == 4) *TEXT += WORD;
  return "#P032"[AT];
}
#define PORT_TALK_START(TEXT) const int START_WORD = fepor_icon_start_word(TEXT);
#define PORT_TALK_MARKUP(TEXT) (*(TEXT) == '#' || START_WORD)
#define PORT_TALK_LENGTH(TEXT) (START_WORD ? 5 : TextCodeLength(TEXT))
#define PORT_TALK_CHAR(TEXT, I) (START_WORD ? "#P032"[I] : *(TEXT))
#define PORT_TALK_NEXT(TEXT, I) fepor_icon_talk_next(TEXT, I, START_WORD)
#else
#define PORT_CORNER_LAYOUT(OBJECT, STYLE)
#define PORT_CORNER_BUTTON(OBJECT, BUTTON, X, Y, Z)
#define PORT_TITLE_BUTTON(TEXTURE, WIDTH, HEIGHT, LIGHT)
#define PORT_SCREEN_SETTING_BUTTONS()
#define PORT_TALK_START(TEXT)
#define PORT_TALK_MARKUP(TEXT) (*(TEXT) == '#')
#define PORT_TALK_LENGTH(TEXT) TextCodeLength(TEXT)
#define PORT_TALK_CHAR(TEXT, I) (*(TEXT))
#define PORT_TALK_NEXT(TEXT, I) (*(*(TEXT))++)
#endif

#endif
