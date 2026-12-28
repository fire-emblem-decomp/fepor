#ifndef GAME_STARTUP_PROMPT_H
#define GAME_STARTUP_PROMPT_H

#ifndef __MWERKS__
#include "game/menu/menu_prompts.h"

enum { STARTUP_PROMPT_ROW_HEIGHT = 0x1C };

PORT_C_ENTRY void port_tutorial_choices_start(Proc802B0BB8 *PARENT);
#endif

#ifdef __cplusplus
#include "game/menu/menu_font_classes.h"

PORT_CPP_BEGIN
// a question that answers itself after a while. the ticks it has been there, and those it may take
class TimedStartupPrompt : public Menu8029BDD0 {
public:
#ifndef __MWERKS__
  TimedStartupPrompt(Item8028E4B4 *const *ITEMS, const char *MESSAGE, s16 W, s16 H);
#endif
  u32 ELAPSED, TIMEOUT;
  void v3(MenuProc *MENU) MENU_OVERRIDE;
  u8 v14(MenuProc *MENU) MENU_OVERRIDE;
  char *v26() MENU_OVERRIDE MENU_BODY({ return 0; });
  char *v27() MENU_OVERRIDE MENU_BODY({ return 0; });
  char *v28() MENU_OVERRIDE MENU_BODY({ return 0; });
  char *v29() MENU_OVERRIDE MENU_BODY({ return 0; });
  char *v31() MENU_OVERRIDE MENU_BODY({ return 0; });
  char *v39() MENU_OVERRIDE MENU_BODY({ return 0; });
  char *v40() MENU_OVERRIDE MENU_BODY({ return 0; });
};
PORT_CPP_END
#ifndef __MWERKS__
PORT_LAYOUT(StartupTimerFields, PORT_OFFSET(TimedStartupPrompt, ELAPSED) == 0x28 &&
  PORT_OFFSET(TimedStartupPrompt, TIMEOUT) == 0x2c)
#endif
#endif
#endif
