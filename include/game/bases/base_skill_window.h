// the skill list menu window that BaseSkillListGetHelpPlace and BaseSkillListClampCursor read (address-based name). the class is V8029F56C
#ifndef GAME_BASE_SKILL_WINDOW_H
#define GAME_BASE_SKILL_WINDOW_H
#include "game/unit/unit_record.h"
#include "game/bases/base_skill_list_anim_work.h"

typedef struct V8029F56C Menu8017D610;

#ifndef __MWERKS__
PORT_C_BEGIN
void BaseSkillListClampCursor(Menu8017D610 *MENU);
PORT_C_END
#endif
#endif

#if defined(__cplusplus) && !defined(GAME_BASE_SKILL_WINDOW_H_CPP)
#define GAME_BASE_SKILL_WINDOW_H_CPP
#include "game/menu/ui_constructors.h"
#include "game/pos_10.h"
extern "C" {
SkillAnimEntry *BaseSkillListSelectedSkill(V8029F56C *MENU);
}
PORT_MW_C Pos__10 BaseSkillListGetHelpPlace(const V8029F56C *MENU);
#endif
