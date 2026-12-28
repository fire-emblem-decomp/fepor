#include "m2c/m2c_prelude.h"
#include "game/menu/unit_window_literals.h"
#include "game/menu/unit_status_literals.h"
#include "game/menu/unit_status_strings.h"
#include "game/model/node.h"
#include "game/unit/unit_animation_ids.h"
#include "game/menu/unit_status_work.h"
#include "game/proto/menu_functions.h"
#include "game/proto/arena.h"
#include "game/map/game_state.h"
#include "game/battle/battle_record.h"
#include "game/proto/unit_map_model.h"
#include "game/proto/face.h"
#include "game/proto/battle_set_up_for_status.h"
#include "game/proto/unit_stats.h"
#include "game/proto/GActor.h"
#include "game/proto/GAnim.h"
#include "game/proto/unit_status.h"
#include "game/menu/unit_status_display.h"

static inline void fill_display(UnitStatusProc *PROC) {
  Disp8008A00C *DISPLAY;
  s32 COUNT;
  Unit802BB9C4 *UNIT;
  if (PROC == NULL) return;
  DISPLAY = PROC->W.DISPLAY;
  if (DISPLAY->UNIT == NULL) return;
  DISPLAY->MODE = 0;
  DISPLAY->FRAMES_LEFT = 0;
  DISPLAY->TURN = lbl_80377738;
  // its small face, and its model with the animation of a unit that stands
  DISPLAY->FACE = PROC_VIEW_OF(FaceProc, StillFaceOpen(UnitGetSmallPortrait(DISPLAY->UNIT), 0));
  DISPLAY->MODEL = GActorCreate();
#ifdef __MWERKS__
  DISPLAY->MODEL->parent = (GNode *)&DISPLAY->UNIT->SPR;
#else
  DISPLAY->MODEL->parent = &DISPLAY->UNIT->SPR.NODE;
#endif
  DISPLAY->MODEL->flags |= NODE_DEPTH_WRITTEN | NODE_NO_CALLBACKS | NODE_WRITES_ALPHA | NODE_UNLIT;
  DISPLAY->MODEL->ANIMATION = AnimLoad(UnitGetAnimPath(DISPLAY->UNIT, UNIT_ANIM_WAIT));
#ifdef __MWERKS__
  ActorPrepare((Obj__34_8005EB40 *)DISPLAY->MODEL);
#else
  port_gnode_prepare(DISPLAY->MODEL);
#endif
  BattleSetUpForStatus(&lbl_8033AEAC, DISPLAY->UNIT, -1);
  // the states it is in, by their icons, and how many turns each still lasts
  UNIT = DISPLAY->UNIT;
  COUNT = 0;
  DISPLAY->STATE_ICONS[0] = -1;
  DISPLAY->STATE_ICONS[1] = -1;
  DISPLAY->STATE_ICONS[2] = -1;
  DISPLAY->STATE_ICONS[3] = -1;
  DISPLAY->STATE_ICONS[4] = -1;
  if (UNIT->ST.POISON) {
    COUNT = 1;
    DISPLAY->STATE_ICONS[0] = 0x1B;
    DISPLAY->STATE_TURNS[0] = UNIT->ST.POISON;
  }
  if (UNIT->ST.SLEEP) {
    DISPLAY->STATE_ICONS[COUNT] = 0x1C;
    DISPLAY->STATE_TURNS[COUNT] = UNIT->ST.SLEEP;
    COUNT++;
  }
  if (UNIT->ST.SILENCE) {
    DISPLAY->STATE_ICONS[COUNT] = 0x1D;
    DISPLAY->STATE_TURNS[COUNT] = UNIT->ST.SILENCE;
    COUNT++;
  }
  if (UNIT->ST.SHOCK) {
    DISPLAY->STATE_ICONS[COUNT] = 0x1E;
    DISPLAY->STATE_TURNS[COUNT] = UNIT->ST.SHOCK;
    COUNT++;
  }
  if (UNIT->ST.PARALYSE) {
    DISPLAY->STATE_ICONS[COUNT] = 0x1F;
    DISPLAY->STATE_TURNS[COUNT] = UNIT->ST.PARALYSE;
  }
  UnitStatusFindSkills(DISPLAY);
  DISPLAY->HEAD_ALPHA = 0xFF;
  DISPLAY->HEAD_X = lbl_8037778C;
  DISPLAY->HEAD_Y = lbl_80377774;
  DISPLAY->PAGE = lbl_8033A708.STATUS_PAGE;
  DISPLAY->PAGE_ALPHA = 0xFF;
  DISPLAY->PAGE_X = lbl_80377790;
  DISPLAY->PAGE_Y = lbl_80377780;
}

// the window about a unit opens: works out what it shows
void UnitStatusInit(ProcDisp8008A00C *arg0) {
  UnitStatusProc *PROC = (UnitStatusProc *)arg0;
  Disp8008A00C *DISPLAY = ArenaAlloc(sizeof(Disp8008A00C), lbl_802756EC + 0x50, 0);

  PROC->W.DISPLAY = DISPLAY;
  DISPLAY->UNIT = PROC->W.UNIT;
  DISPLAY->FLAGS = PROC->W.FLAGS;
  fill_display(PROC);
}
