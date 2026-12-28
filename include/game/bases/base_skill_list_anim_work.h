#ifndef GAME_BASE_SKILL_LIST_ANIM_WORK_H
#define GAME_BASE_SKILL_LIST_ANIM_WORK_H

#include "game/system/proc_view.h"

#include "game/unit/unit_record.h"

// the part of a row of SkillData (Tbl80375488) that the lists of skills need
typedef struct SkillAnimEntry {
  u8 PAD0[0x18];
  // a SkillId
  u8 ID;
  // 0 for a skill no list shows
  u8 ICON;
  // the capacity it takes
  u8 COST;
} SkillAnimEntry;

// what the window of the skills (V8029F56C) has above it: the panel of the unit or only its name
enum SkillsHeader {
  SKILLS_HEADER_NONE,
  SKILLS_HEADER_PANEL,
  SKILLS_HEADER_NAME
};

// how its list moves: the skills behind CHANGED go down by a row, or CHANGED fades
enum SkillsMotion {
  SKILLS_REST,
  SKILLS_MOVE,
  SKILLS_FADE
};

#ifdef __MWERKS__
#pragma push
#pragma cplusplus on
#endif
struct V8029F56C;
typedef struct V8029F56C SkillAnimControl;
#ifdef __MWERKS__
#pragma pop
#endif

typedef struct UnitSkillAnimWork {
  SkillAnimControl *CONTROL;
  s32 TIMER;
  SkillAnimEntry *SKILL;
} UnitSkillAnimWork;

PROC_VIEW(UnitSkillAnimProc, UnitSkillAnimWork)
PORT_LAYOUT(UnitSkillAnimWorkLayout,
  PORT_OFFSET(UnitSkillAnimProc, W.CONTROL) == 0x30 &&
  PORT_OFFSET(UnitSkillAnimProc, W.TIMER) == 0x34 &&
  PORT_OFFSET(UnitSkillAnimProc, W.SKILL) == 0x38)

#endif
