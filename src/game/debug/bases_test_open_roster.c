#include "m2c/m2c_prelude.h"

#ifdef __MWERKS__
#define CHOOSE_UNIT_TEXT (lbl_80281474 + 0x2B)
#else
// "choose a unit"
#define CHOOSE_UNIT_TEXT "\203\206\203j\203b\203g\202\360\221I\221\360\202\265\202\304\211\272\202\263\202\242"
#endif
#include "game/game_new.h"
#include "game/proto/bm_state.h"
#include "game/proto/proc.h"
#include "game/proto/roster.h"
#include "game/proto/bases_draw.h"
#include "game/proto/bases_main.h"
#include "game/proto/outfit.h"
#include "game/map/game_state.h"
#include "game/system/database_tables.h"
#include "game/map/mind_record.h"
#include "game/unit/unit_lists.h"
#include "game/proto/menu_functions_apart.h"
#ifdef __MWERKS__
#pragma push
#pragma cplusplus on
#include "game/proto/menu_functions_apart.h"
#pragma pop
#endif
#include "game/proto/bases_functions.h"

#ifdef __MWERKS__
void *__nw__FUl(s32 arg0);
#endif

extern u8 lbl_80281474[];
PORT_C_BEGIN
extern const f32 lbl_80378D40;
extern const f32 lbl_80378D44;
extern const f32 lbl_80378D48;
PORT_C_END
#define K_90 lbl_80378D40
#define K_240 lbl_80378D44
#define K_200 lbl_80378D48

#include "game/unit/unit_record.h"
#include "game/unit/unit_ids.h"

#ifndef __MWERKS__
#pragma cplusplus on
#endif
#include "game/bases/roster_window.h"

// a test of the roster with the convoy row: all units of the army in two columns. while the VALUE of lbl_802F99A8 is 0 it
// only says to choose a unit
PORT_C_ENTRY void BasesTestOpenRoster(void *OWNER) {
#ifdef __MWERKS__
  Rec8016A580 *LIST;
  PORT_LAYOUT(SelectableUnitNativeSize, sizeof(Rec8016A580) == 0xD8)
  Unit802BB9C4 *UNIT;
#endif

  BasesPicturesLoad();
  // the caller is a bases rect process
#ifdef __MWERKS__
  BasesSetPicture((BasesRectProc *)OWNER, (char *)PORT_BPTR(void, ((const Tbl803754A4 *)BMGetChapterData(&lbl_8033A708))->BASE_PICTURE), K_90);
#else
  BasesSetPicture((BasesRectProc *)OWNER, (char *)PORT_BPTR(void, BMGetChapterData(&lbl_8033A708)->BASE_PICTURE), K_90);
#endif
  if (lbl_802F99A8.VALUE == 0) {
    PopupHelpOpen((char *)CHOOSE_UNIT_TEXT, OWNER, K_240, K_200);
    ProcGoto(PORT_CAST(Proc802B0BB8 *, OWNER), 1);
    return;
  }
#ifdef __MWERKS__
  LIST = __nw__FUl(sizeof(Rec8016A580));
  if (LIST != NULL) LIST = RosterConvoyConstruct(LIST, 0x138, 0x50, 0xD3, 0x1F4);
  ((ModelMenuNative *)LIST)->COLUMNS = 2;
  for (UNIT = lbl_802D4744[FACTION_PLAYER].first; UNIT != NULL; UNIT = UNIT->NEXT) {
    RosterAddUnit((u8 *)LIST, (u8 *)UNIT);
  }
  for (UNIT = lbl_802D4744[FACTION_ABSENT].first; UNIT != NULL; UNIT = UNIT->NEXT) {
    RosterAddUnit((u8 *)LIST, (u8 *)UNIT);
  }
  WindowAdd(OWNER, (struct V80299D84 *)LIST);
#else
  V8029BAD0 *WINDOW = new V8029BAD0(0x138, 0x50, 0xD3, 0x1F4);
  if (WINDOW != NULL) {
    WINDOW->COLUMNS = 2;
    WINDOW->append_group(FACTION_PLAYER);
    WINDOW->append_group(FACTION_ABSENT);
    WindowAdd(static_cast<BasesListProc *>(OWNER), WINDOW);
  }
#endif
}
