// a record whose byte at 0x18 is a skill id (address-based name), passed to the skill helpers
// UnitTstSkill and SkillSetAdd together with a unit's skill list. which record type it really is
// (the AI action argument in AiUseSkill, the pending skill of the object in BaseSkillListAnimMakeRoom) is not known
#ifndef GAME_SKILL_REF_H
#define GAME_SKILL_REF_H
typedef struct SkillRef {
  u8 pad[0x18];
  u8 id;
} SkillRef;
#endif
