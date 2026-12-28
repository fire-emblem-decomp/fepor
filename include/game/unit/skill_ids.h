// the skill ids: the row of each skill in SkillData and its bit in a unit or class skill set (UnitTstSkill tests one,
// SkillSetAdd sets one, UnitClrSkill clears one). the names are the ones the game data gives the rows, a comment is the
// name the english game shows or what the skill marks
#ifndef GAME_SKILL_IDS_H
#define GAME_SKILL_IDS_H

typedef enum SkillId {
  SID_HERO = 0x00,
  SID_FEMALE = 0x01,
  SID_HIGHER = 0x02, // a promoted class
  SID_TWICE = 0x03, // moves again after acting
  SID_FLY = 0x04,
  SID_VILLAGEDESTROY = 0x05,
  SID_BOSS = 0x06,
  SID_FINAL = 0x07,
  SID_ANIMALIZE = 0x08, // a laguz
  SID_LYCANTHROPE = 0x09, // a laguz in beast form
  SID_FIXEDBEAST = 0x0A, // always in beast form
  SID_ELITE = 0x0B, // paragon
  SID_TURNREGENE = 0x0C, // renewal
  SID_BARGAIN = 0x0D,
  SID_SWIFT = 0x0E, // celerity
  SID_WLUPTOS = 0x0F,
  SID_BLAVE = 0x10, // resolve
  SID_IMPREGNABLE = 0x11,
  SID_TEMPER = 0x12, // tempest
  SID_CALM = 0x13, // serenity
  SID_FLYTHRU = 0x14,
  SID_WALKTHRU = 0x15,
  SID_RESCUEP = 0x16, // savior
  SID_HANDI = 0x17, // discipline
  SID_CHANT = 0x18, // canto
  SID_CHANTHP = 0x19,
  SID_CHANTSTR = 0x1A,
  SID_CHANTMPOW = 0x1B,
  SID_CHANTTECH = 0x1C,
  SID_CHANTQUICK = 0x1D,
  SID_CHANTLUCK = 0x1E,
  SID_CHANTDEF = 0x1F,
  SID_CHANTMDEF = 0x20,
  SID_EQUIPFANG = 0x21,
  SID_EQUIPKNIFE = 0x22, // knife
  SID_EQUIPLIGHT = 0x23, // lumina
  SID_EQSW = 0x24,
  SID_EQLA = 0x25,
  SID_EQAX = 0x26,
  SID_EQBW = 0x27,
  SID_EQRD = 0x28,
  SID_AMBUSH = 0x29, // vantage
  SID_GRASP = 0x2A, // nihil
  SID_ANGER = 0x2B, // wrath
  SID_DEFENCE = 0x2C, // guard
  SID_WINGSHIELD = 0x2D, // cancel
  SID_PRAY = 0x2E, // miracle
  SID_SUNTRICK = 0x2F, // sol
  SID_MOONTRICK = 0x30, // luna
  SID_STARTRICK = 0x31, // astra
  SID_CONTINUATION = 0x32, // adept
  SID_ASSASSINATE = 0x33, // lethality
  SID_WEAPONDESTROY = 0x34, // corrosion
  SID_SNIPE = 0x35, // deadeye
  SID_CHAOS = 0x36,
  SID_COUNTER = 0x37,
  SID_RUMBLE = 0x38, // colossus
  SID_IMPACT = 0x39, // stun
  SID_CHARISMA = 0x3A, // charm
  SID_HORROR = 0x3B, // daunt
  SID_STEAL = 0x3C,
  SID_PROVOKE = 0x3D,
  SID_SHADE = 0x3E,
  SID_GAMBLE = 0x3F,
  SID_ABSMOVE = 0x40,
  SID_FAIRNESS = 0x41, // parity
  SID_CONFRONT = 0x42,
  SID_FLUTTER = 0x43, // vortex
  SID_TACKLE = 0x44, // shove
  SID_TACKLE2 = 0x45, // smite
  SID_SNARL = 0x46, // roar
  SID_EVILEYE = 0x47,
  SID_REINFORCEMENTS = 0x48, // reinforce
  SID_EARTHBLESSING = 0x49, // boon
  SID_SKYBLESSING = 0x4A, // blessing
  SID_FRAC90 = 0x4B, // blossom
  SID_SUNMOON = 0x4C, // aether
  SID_EVENTCC = 0x4D, // promotes only in a story event
  SID_SUMMONED = 0x4E,
  SID_SHOOT = 0x4F,
  SID_KEY50 = 0x50, // 50 keys
  SID_TELEGNOSIS = 0x51, // insight
  SID_BIGEAR = 0x52, // vigilance
  SID_GODDESSBLESS = 0x53, // mantle
  SID_TRI_A = 0x54,
  SID_TRI_B = 0x55,
  SID_EQ_A = 0x56,
  SID_EQ_B = 0x57,
  SID_EQ_C = 0x58,
  SID_TEMP_ON_DIE = 0x59, // only pretends to die
  SID_BRIGHTNESS = 0x5A, // flare
  SID_KEY0 = 0x5B,
  SID_IMMORTAL = 0x5C,
  SID_EQ_D = 0x5D,
  SID_EQREV_A = 0x5E,
  SID_WEAK_A = 0x5F,
  SID_AHIMSA = 0x60,
  SID_CRITRISE = 0x61,
  SKILL_COUNT
} SkillId;

#endif
