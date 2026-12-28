#include "m2c/m2c_prelude.h"
#include "game/menu/unit_window_draw.h"
#include "game/menu/unit_status_strings.h"
#include "game/menu/unit_status_work.h"
#include "game/proto/text_functions.h"
#include "game/proto/menu_functions.h"

#ifdef PORT_GAME_SDK
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
#endif

// draws the unit window: the part above, the open page, and which buttons do what
void UnitStatusDraw(ProcData *PROC) {
  Disp8008A00C *WINDOW;
  char HINTS[0x80];

  if (PROC != NULL) {
    WINDOW = ((UnitStatusProc *)PROC)->W.DISPLAY;
    UnitStatusDrawHead(WINDOW);
    UnitStatusDrawPage(WINDOW);
    Gfx2DStateBegin();
    Gfx2DStateAlpha(0xFF);
    Gfx2DStateTransform(K_0, K_0, K_160, K_1);
    Gfx2DStateEnd();
    strcpy(HINTS, XINFO_STR_ICON_036);
    strcat(HINTS, MessageGet(XINFO_STR_MD_PAGE));
    strcat(HINTS, XINFO_STR_ICON_02A);
    strcat(HINTS, MessageGet(XINFO_STR_MD_HLP));
    strcat(HINTS, XINFO_STR_ICON_028);
    strcat(HINTS, MessageGet(XINFO_STR_MD_RTN));
    strcat(HINTS, XINFO_STR_ICON_035);
    strcat(HINTS, MessageGet(XINFO_STR_MD_NXTCHA));
    if (WINDOW->UNIT->LINK != NULL) {
      strcat(HINTS, XINFO_STR_ICON_027);
      strcat(HINTS, MessageGet(XINFO_STR_MD_LNKCHA));
    }
    draw_hint_line(HINTS, 0);
    Gfx2DStateBegin();
    Gfx2DStateAlpha(0xFF);
    Gfx2DStateEnd();
  }
}
