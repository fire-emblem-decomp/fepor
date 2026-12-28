#ifndef GAME_SKILL_EFFECT_WORK_H
#define GAME_SKILL_EFFECT_WORK_H

#include "game/system/proc_view.h"

typedef struct SkillEffectWork {
  u8 PAD30[0x30];
  s32 SKILL;
} SkillEffectWork;

PROC_VIEW(SkillEffectProc, SkillEffectWork)
#endif
