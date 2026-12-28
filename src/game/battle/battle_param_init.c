#include "m2c/m2c_prelude.h"
#include "game/proto/battle_param_init.h"
#include "game/proto/tex_db.h"
#pragma force_active off

#pragma push
#pragma cplusplus on
#include "game/str.h"
#include "game/str_class_views.h"
#include "game/widget/texdb.h"
#include "game/battle/battle_params.h"

struct Buf {
  union {
    char s[0x20];
    s32 i[8];
    f32 f[8];
  };
};

#ifdef __MWERKS__
struct S3 {
  u32 a, b;
  char *p;
};
#else
typedef StrRaw S3;
#endif

extern "C" {
#ifdef PORT_GAME_SDK
u32 strlen(const char *);
#endif
extern char lbl_802867A8[];
extern const f32 lbl_803796F0;
extern const f32 lbl_803796F4;
extern const f32 lbl_803796F8;
extern const f32 lbl_803796FC;
extern const f32 lbl_80379700;
extern const f32 lbl_80379704;
}

#ifdef __MWERKS__
static inline void clear_text(S3 *STRING) {
  STRING->a = 0;
  STRING->b = 0;
  STRING->p = 0;
  STRING->b = 0;
}
#else
static inline void clear_text(S3 *S) {
  *S = {};
}
#endif

static inline void clear_vector(f32 *VECTOR) {
  VECTOR[0] = VECTOR[1] = VECTOR[2] = lbl_803796F0;
}

static inline void set_text(S3 *STRING, const char *TEXT) {
  StrAssignChars(STRING, (sptr)TEXT, strlen(TEXT));
}

#pragma force_active on
// reads the tuning values of the battle scene, one row of the table for each member. a few that are 0 there get a default
extern "C" Cfg80376528 *BattleParamInit(Cfg80376528 *CONFIG) {
#ifdef __MWERKS__
  Buf VALUE;
#else
  CfgVal VALUE;
#endif

#ifdef __MWERKS__
  clear_text((S3 *)CONFIG->FOLDER);
#else
  clear_text(&CONFIG->FOLDER);
#endif
  clear_vector(CONFIG->INIT_POS_L);
  clear_vector(CONFIG->INIT_POS_R);
  clear_vector(&CONFIG->SKY_SCALE_X);
  clear_vector(&CONFIG->FOOT_EFFECT_SCALE_X);
#ifdef __MWERKS__
  clear_text((S3 *)CONFIG->FLASH_EFFECT);
#else
  clear_text(&CONFIG->FLASH_EFFECT);
#endif
#ifdef __MWERKS__
  clear_text((S3 *)CONFIG->FLASH_EFFECT2);
#else
  clear_text(&CONFIG->FLASH_EFFECT2);
#endif
  Str FOLDER(lbl_802867A8 + 0x8);
  TTexDb *TABLE = new TTexDb(StrConcatChars(FOLDER, lbl_802867A8 + 0x13), Str(lbl_802867A8 + 0xE));
#ifdef __MWERKS__
  set_text((S3 *)CONFIG->FOLDER, (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x1D)).s);
#else
  set_text(&CONFIG->FOLDER, port_texdb_value(TABLE, lbl_802867A8 + 0x1D).s);
#endif
#ifdef __MWERKS__
  VALUE = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x24));
#else
  VALUE = port_texdb_value(TABLE, lbl_802867A8 + 0x24);
#endif
#ifdef __MWERKS__
  CONFIG->INIT_POS_L[0] = VALUE.f[0];
#else
  CONFIG->INIT_POS_L[0] = VALUE.fs[0];
#endif
#ifdef __MWERKS__
  CONFIG->INIT_POS_L[1] = VALUE.f[1];
#else
  CONFIG->INIT_POS_L[1] = VALUE.fs[1];
#endif
#ifdef __MWERKS__
  CONFIG->INIT_POS_L[2] = VALUE.f[2];
#else
  CONFIG->INIT_POS_L[2] = VALUE.fs[2];
#endif
#ifdef __MWERKS__
  VALUE = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x2D));
#else
  VALUE = port_texdb_value(TABLE, lbl_802867A8 + 0x2D);
#endif
#ifdef __MWERKS__
  CONFIG->INIT_POS_R[0] = VALUE.f[0];
#else
  CONFIG->INIT_POS_R[0] = VALUE.fs[0];
#endif
#ifdef __MWERKS__
  CONFIG->INIT_POS_R[1] = VALUE.f[1];
#else
  CONFIG->INIT_POS_R[1] = VALUE.fs[1];
#endif
#ifdef __MWERKS__
  CONFIG->INIT_POS_R[2] = VALUE.f[2];
#else
  CONFIG->INIT_POS_R[2] = VALUE.fs[2];
#endif
#ifdef __MWERKS__
  VALUE = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x36));
#else
  VALUE = port_texdb_value(TABLE, lbl_802867A8 + 0x36);
#endif
#ifdef __MWERKS__
  CONFIG->SKY_SCALE_X = VALUE.f[0];
#else
  CONFIG->SKY_SCALE_X = VALUE.fs[0];
#endif
#ifdef __MWERKS__
  CONFIG->SKY_SCALE_Y = VALUE.f[1];
#else
  CONFIG->SKY_SCALE_Y = VALUE.fs[1];
#endif
#ifdef __MWERKS__
  CONFIG->SKY_SCALE_Z = VALUE.f[2];
#else
  CONFIG->SKY_SCALE_Z = VALUE.fs[2];
#endif
#ifdef __MWERKS__
  CONFIG->SKY_ANIM_SPEED = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x3F)).f[0];
#else
  CONFIG->SKY_ANIM_SPEED = port_texdb_value(TABLE, lbl_802867A8 + 0x3F).f;
#endif
#ifdef __MWERKS__
  CONFIG->WAIT_INIT = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x4A)).i[0];
#else
  CONFIG->WAIT_INIT = port_texdb_value(TABLE, lbl_802867A8 + 0x4A).i;
#endif
#ifdef __MWERKS__
  CONFIG->WAIT_EXP = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x53)).i[0];
#else
  CONFIG->WAIT_EXP = port_texdb_value(TABLE, lbl_802867A8 + 0x53).i;
#endif
#ifdef __MWERKS__
  CONFIG->WAIT_ATTACK0 = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x5B)).i[0];
#else
  CONFIG->WAIT_ATTACK0 = port_texdb_value(TABLE, lbl_802867A8 + 0x5B).i;
#endif
#ifdef __MWERKS__
  CONFIG->WAIT_ATTACK1 = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x64)).i[0];
#else
  CONFIG->WAIT_ATTACK1 = port_texdb_value(TABLE, lbl_802867A8 + 0x64).i;
#endif
#ifdef __MWERKS__
  CONFIG->WAIT_ATTACK2 = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x6D)).i[0];
#else
  CONFIG->WAIT_ATTACK2 = port_texdb_value(TABLE, lbl_802867A8 + 0x6D).i;
#endif
#ifdef __MWERKS__
  CONFIG->WAIT_CRITICAL0 = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x76)).i[0];
#else
  CONFIG->WAIT_CRITICAL0 = port_texdb_value(TABLE, lbl_802867A8 + 0x76).i;
#endif
#ifdef __MWERKS__
  CONFIG->WAIT_SKILL0 = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x80)).i[0];
#else
  CONFIG->WAIT_SKILL0 = port_texdb_value(TABLE, lbl_802867A8 + 0x80).i;
#endif
#ifdef __MWERKS__
  CONFIG->WAIT_SHOOT1 = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x8B)).i[0];
#else
  CONFIG->WAIT_SHOOT1 = port_texdb_value(TABLE, lbl_802867A8 + 0x8B).i;
#endif
#ifdef __MWERKS__
  CONFIG->WAIT_MAGIC1 = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x96)).i[0];
#else
  CONFIG->WAIT_MAGIC1 = port_texdb_value(TABLE, lbl_802867A8 + 0x96).i;
#endif
#ifdef __MWERKS__
  CONFIG->WAIT_DIE1 = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0xA1)).i[0];
#else
  CONFIG->WAIT_DIE1 = port_texdb_value(TABLE, lbl_802867A8 + 0xA1).i;
#endif
#ifdef __MWERKS__
  CONFIG->WAIT_LEVEL_UP1 = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0xAA)).i[0];
#else
  CONFIG->WAIT_LEVEL_UP1 = port_texdb_value(TABLE, lbl_802867A8 + 0xAA).i;
#endif
#ifdef __MWERKS__
  CONFIG->FADE_OUT_BOSS_TALK = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0xB4)).f[0];
#else
  CONFIG->FADE_OUT_BOSS_TALK = port_texdb_value(TABLE, lbl_802867A8 + 0xB4).f;
#endif
#ifdef __MWERKS__
  CONFIG->FADE_IN_BOSS_TALK = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0xC4)).f[0];
#else
  CONFIG->FADE_IN_BOSS_TALK = port_texdb_value(TABLE, lbl_802867A8 + 0xC4).f;
#endif
#ifdef __MWERKS__
  CONFIG->FADE_OUT_DIE_TALK = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0xD3)).f[0];
#else
  CONFIG->FADE_OUT_DIE_TALK = port_texdb_value(TABLE, lbl_802867A8 + 0xD3).f;
#endif
#ifdef __MWERKS__
  CONFIG->FADE_IN_DIE_TALK = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0xE2)).f[0];
#else
  CONFIG->FADE_IN_DIE_TALK = port_texdb_value(TABLE, lbl_802867A8 + 0xE2).f;
#endif
#ifdef __MWERKS__
  CONFIG->FADE_OUT_LEVEL_UP = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0xF0)).f[0];
#else
  CONFIG->FADE_OUT_LEVEL_UP = port_texdb_value(TABLE, lbl_802867A8 + 0xF0).f;
#endif
#ifdef __MWERKS__
  CONFIG->FADE_IN_LEVEL_UP = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0xFC)).f[0];
#else
  CONFIG->FADE_IN_LEVEL_UP = port_texdb_value(TABLE, lbl_802867A8 + 0xFC).f;
#endif
#ifdef __MWERKS__
  CONFIG->FADE_SPEED_EXP = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x107)).i[0];
#else
  CONFIG->FADE_SPEED_EXP = port_texdb_value(TABLE, lbl_802867A8 + 0x107).i;
#endif
#ifdef __MWERKS__
  CONFIG->FADE_EXP = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x112)).i[0];
#else
  CONFIG->FADE_EXP = port_texdb_value(TABLE, lbl_802867A8 + 0x112).i;
#endif
#ifdef __MWERKS__
  CONFIG->QUAKE_ATTACK = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x11A)).f[0];
#else
  CONFIG->QUAKE_ATTACK = port_texdb_value(TABLE, lbl_802867A8 + 0x11A).f;
#endif
#ifdef __MWERKS__
  CONFIG->QUAKE_CRITICAL = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x126)).f[0];
#else
  CONFIG->QUAKE_CRITICAL = port_texdb_value(TABLE, lbl_802867A8 + 0x126).f;
#endif
#ifdef __MWERKS__
  CONFIG->QUAKE_SKILL = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x130)).f[0];
#else
  CONFIG->QUAKE_SKILL = port_texdb_value(TABLE, lbl_802867A8 + 0x130).f;
#endif
#ifdef __MWERKS__
  CONFIG->QUAKE_SHOOT = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x13B)).f[0];
#else
  CONFIG->QUAKE_SHOOT = port_texdb_value(TABLE, lbl_802867A8 + 0x13B).f;
#endif
#ifdef __MWERKS__
  CONFIG->QUAKE_MAGIC = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x146)).f[0];
#else
  CONFIG->QUAKE_MAGIC = port_texdb_value(TABLE, lbl_802867A8 + 0x146).f;
#endif
#ifdef __MWERKS__
  CONFIG->QUAKE_ARMOR_WALK = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x151)).f[0];
#else
  CONFIG->QUAKE_ARMOR_WALK = port_texdb_value(TABLE, lbl_802867A8 + 0x151).f;
#endif
#ifdef __MWERKS__
  CONFIG->QUAKE = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x15E)).f[0];
#else
  CONFIG->QUAKE = port_texdb_value(TABLE, lbl_802867A8 + 0x15E).f;
#endif
#ifdef __MWERKS__
  CONFIG->QUAKE_WEAK = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x164)).f[0];
#else
  CONFIG->QUAKE_WEAK = port_texdb_value(TABLE, lbl_802867A8 + 0x164).f;
#endif
#ifdef __MWERKS__
  CONFIG->QUAKE_HARD = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x16E)).f[0];
#else
  CONFIG->QUAKE_HARD = port_texdb_value(TABLE, lbl_802867A8 + 0x16E).f;
#endif
#ifdef __MWERKS__
  CONFIG->GAUGE_LARGE_NUMBER_SCALE = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x178)).f[0];
#else
  CONFIG->GAUGE_LARGE_NUMBER_SCALE = port_texdb_value(TABLE, lbl_802867A8 + 0x178).f;
#endif
#ifdef __MWERKS__
  CONFIG->GAUGE_LARGE_NUMBER_SPEED = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x185)).f[0];
#else
  CONFIG->GAUGE_LARGE_NUMBER_SPEED = port_texdb_value(TABLE, lbl_802867A8 + 0x185).f;
#endif
#ifdef __MWERKS__
  CONFIG->GAUGE_SMALL_NUMBER_SPEED = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x192)).f[0];
#else
  CONFIG->GAUGE_SMALL_NUMBER_SPEED = port_texdb_value(TABLE, lbl_802867A8 + 0x192).f;
#endif
#ifdef __MWERKS__
  CONFIG->GAUGE_QUAKE_POWER = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x19F)).f[0];
#else
  CONFIG->GAUGE_QUAKE_POWER = port_texdb_value(TABLE, lbl_802867A8 + 0x19F).f;
#endif
#ifdef __MWERKS__
  CONFIG->GAUGE_QUAKE_SPEED = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x1AB)).f[0];
#else
  CONFIG->GAUGE_QUAKE_SPEED = port_texdb_value(TABLE, lbl_802867A8 + 0x1AB).f;
#endif
#ifdef __MWERKS__
  CONFIG->GAUGE_QUAKE_TIME = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x1B7)).i[0];
#else
  CONFIG->GAUGE_QUAKE_TIME = port_texdb_value(TABLE, lbl_802867A8 + 0x1B7).i;
#endif
#ifdef __MWERKS__
  CONFIG->GAUGE_QUAKE_CRITICAL_POWER = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x1C3)).f[0];
#else
  CONFIG->GAUGE_QUAKE_CRITICAL_POWER = port_texdb_value(TABLE, lbl_802867A8 + 0x1C3).f;
#endif
#ifdef __MWERKS__
  CONFIG->GAUGE_QUAKE_CRITICAL_SPEED = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x1D3)).f[0];
#else
  CONFIG->GAUGE_QUAKE_CRITICAL_SPEED = port_texdb_value(TABLE, lbl_802867A8 + 0x1D3).f;
#endif
#ifdef __MWERKS__
  CONFIG->GAUGE_QUAKE_CRITICAL_TIME = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x1E3)).i[0];
#else
  CONFIG->GAUGE_QUAKE_CRITICAL_TIME = port_texdb_value(TABLE, lbl_802867A8 + 0x1E3).i;
#endif
#ifdef __MWERKS__
  CONFIG->GAUGE_FLASH_COLOR = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x1F3)).f[0];
#else
  CONFIG->GAUGE_FLASH_COLOR = port_texdb_value(TABLE, lbl_802867A8 + 0x1F3).f;
#endif
#ifdef __MWERKS__
  CONFIG->GAUGE_FLASH_SPEED = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x201)).f[0];
#else
  CONFIG->GAUGE_FLASH_SPEED = port_texdb_value(TABLE, lbl_802867A8 + 0x201).f;
#endif
#ifdef __MWERKS__
  CONFIG->GAUGE_FLASH_COUNT = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x20F)).i[0];
#else
  CONFIG->GAUGE_FLASH_COUNT = port_texdb_value(TABLE, lbl_802867A8 + 0x20F).i;
#endif
#ifdef __MWERKS__
  CONFIG->GAUGE_FLICKER_POWER = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x21D)).f[0];
#else
  CONFIG->GAUGE_FLICKER_POWER = port_texdb_value(TABLE, lbl_802867A8 + 0x21D).f;
#endif
#ifdef __MWERKS__
  CONFIG->WALL_DISTANCE = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x22B)).f[0];
#else
  CONFIG->WALL_DISTANCE = port_texdb_value(TABLE, lbl_802867A8 + 0x22B).f;
#endif
#ifdef __MWERKS__
  CONFIG->ATTACK_DISTANCE_SCALE = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x234)).f[0];
#else
  CONFIG->ATTACK_DISTANCE_SCALE = port_texdb_value(TABLE, lbl_802867A8 + 0x234).f;
#endif
#ifdef __MWERKS__
  CONFIG->AVOID_SCALE = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x244)).f[0];
#else
  CONFIG->AVOID_SCALE = port_texdb_value(TABLE, lbl_802867A8 + 0x244).f;
#endif
#ifdef __MWERKS__
  CONFIG->AVOID_SPEED = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x24F)).f[0];
#else
  CONFIG->AVOID_SPEED = port_texdb_value(TABLE, lbl_802867A8 + 0x24F).f;
#endif
#ifdef __MWERKS__
  CONFIG->DAMAGE_EFFECT_WAIT = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x25A)).i[0];
#else
  CONFIG->DAMAGE_EFFECT_WAIT = port_texdb_value(TABLE, lbl_802867A8 + 0x25A).i;
#endif
#ifdef __MWERKS__
  CONFIG->DAMAGE_BACK = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x268)).f[0];
#else
  CONFIG->DAMAGE_BACK = port_texdb_value(TABLE, lbl_802867A8 + 0x268).f;
#endif
#ifdef __MWERKS__
  CONFIG->DAMAGE_BACK_SPEED = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x273)).f[0];
#else
  CONFIG->DAMAGE_BACK_SPEED = port_texdb_value(TABLE, lbl_802867A8 + 0x273).f;
#endif
#ifdef __MWERKS__
  CONFIG->DAMAGE_FLASH_COLOR = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x281)).f[0];
#else
  CONFIG->DAMAGE_FLASH_COLOR = port_texdb_value(TABLE, lbl_802867A8 + 0x281).f;
#endif
#ifdef __MWERKS__
  CONFIG->DAMAGE_FLASH_SPEED = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x290)).f[0];
#else
  CONFIG->DAMAGE_FLASH_SPEED = port_texdb_value(TABLE, lbl_802867A8 + 0x290).f;
#endif
#ifdef __MWERKS__
  CONFIG->DAMAGE_FLASH_TIME = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x29F)).i[0];
#else
  CONFIG->DAMAGE_FLASH_TIME = port_texdb_value(TABLE, lbl_802867A8 + 0x29F).i;
#endif
#ifdef __MWERKS__
  CONFIG->FINISH_DISTANCE = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x2AF)).f[0];
#else
  CONFIG->FINISH_DISTANCE = port_texdb_value(TABLE, lbl_802867A8 + 0x2AF).f;
#endif
#ifdef __MWERKS__
  VALUE = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x2BA));
#else
  VALUE = port_texdb_value(TABLE, lbl_802867A8 + 0x2BA);
#endif
#ifdef __MWERKS__
  CONFIG->FOOT_EFFECT_SCALE_X = VALUE.f[0];
#else
  CONFIG->FOOT_EFFECT_SCALE_X = VALUE.fs[0];
#endif
#ifdef __MWERKS__
  CONFIG->FOOT_EFFECT_SCALE_Y = VALUE.f[1];
#else
  CONFIG->FOOT_EFFECT_SCALE_Y = VALUE.fs[1];
#endif
#ifdef __MWERKS__
  CONFIG->FOOT_EFFECT_SCALE_Z = VALUE.f[2];
#else
  CONFIG->FOOT_EFFECT_SCALE_Z = VALUE.fs[2];
#endif
#ifdef __MWERKS__
  CONFIG->KNIFE_SPEED = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x2C7)).f[0];
#else
  CONFIG->KNIFE_SPEED = port_texdb_value(TABLE, lbl_802867A8 + 0x2C7).f;
#endif
#ifdef __MWERKS__
  CONFIG->SPEAR_ANGLE = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x2D2)).f[0];
#else
  CONFIG->SPEAR_ANGLE = port_texdb_value(TABLE, lbl_802867A8 + 0x2D2).f;
#endif
#ifdef __MWERKS__
  CONFIG->SPEAR_ANGLE_SPEED = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x2DD)).f[0];
#else
  CONFIG->SPEAR_ANGLE_SPEED = port_texdb_value(TABLE, lbl_802867A8 + 0x2DD).f;
#endif
#ifdef __MWERKS__
  CONFIG->SPEAR_FALL_SPEED = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x2E9)).f[0];
#else
  CONFIG->SPEAR_FALL_SPEED = port_texdb_value(TABLE, lbl_802867A8 + 0x2E9).f;
#endif
#ifdef __MWERKS__
  CONFIG->SPEAR_SPEED = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x2F6)).f[0];
#else
  CONFIG->SPEAR_SPEED = port_texdb_value(TABLE, lbl_802867A8 + 0x2F6).f;
#endif
#ifdef __MWERKS__
  CONFIG->SPEAR_FALL_ACCELERATION = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x301)).f[0];
#else
  CONFIG->SPEAR_FALL_ACCELERATION = port_texdb_value(TABLE, lbl_802867A8 + 0x301).f;
#endif
#ifdef __MWERKS__
  CONFIG->AXE_SPEED = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x30E)).f[0];
#else
  CONFIG->AXE_SPEED = port_texdb_value(TABLE, lbl_802867A8 + 0x30E).f;
#endif
#ifdef __MWERKS__
  CONFIG->AXE_ACCELERATION = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x317)).f[0];
#else
  CONFIG->AXE_ACCELERATION = port_texdb_value(TABLE, lbl_802867A8 + 0x317).f;
#endif
#ifdef __MWERKS__
  CONFIG->AXE_ROTATION_SPEED = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x321)).f[0];
#else
  CONFIG->AXE_ROTATION_SPEED = port_texdb_value(TABLE, lbl_802867A8 + 0x321).f;
#endif
#ifdef __MWERKS__
  CONFIG->AXE_HAND_DISTANCE = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x32D)).f[0];
#else
  CONFIG->AXE_HAND_DISTANCE = port_texdb_value(TABLE, lbl_802867A8 + 0x32D).f;
#endif
#ifdef __MWERKS__
  CONFIG->AXE_WAVE = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x339)).f[0];
#else
  CONFIG->AXE_WAVE = port_texdb_value(TABLE, lbl_802867A8 + 0x339).f;
#endif
#ifdef __MWERKS__
  CONFIG->AXE_WAVE_SPEED = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x341)).f[0];
#else
  CONFIG->AXE_WAVE_SPEED = port_texdb_value(TABLE, lbl_802867A8 + 0x341).f;
#endif
#ifdef __MWERKS__
  CONFIG->ARROW_SPEED = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x34C)).f[0];
#else
  CONFIG->ARROW_SPEED = port_texdb_value(TABLE, lbl_802867A8 + 0x34C).f;
#endif
#ifdef __MWERKS__
  CONFIG->SHOOT_DAMAGE_DISTANCE = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x357)).f[0];
#else
  CONFIG->SHOOT_DAMAGE_DISTANCE = port_texdb_value(TABLE, lbl_802867A8 + 0x357).f;
#endif
#ifdef __MWERKS__
  CONFIG->NAME_MOVE_COUNT = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x367)).i[0];
#else
  CONFIG->NAME_MOVE_COUNT = port_texdb_value(TABLE, lbl_802867A8 + 0x367).i;
#endif
#ifdef __MWERKS__
  CONFIG->NAME_MOVE_SPEED = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x373)).f[0];
#else
  CONFIG->NAME_MOVE_SPEED = port_texdb_value(TABLE, lbl_802867A8 + 0x373).f;
#endif
#ifdef __MWERKS__
  CONFIG->NAME_MOVE_BRAKE = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x37F)).f[0];
#else
  CONFIG->NAME_MOVE_BRAKE = port_texdb_value(TABLE, lbl_802867A8 + 0x37F).f;
#endif
#ifdef __MWERKS__
  CONFIG->NAME_FADE = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x38B)).f[0];
#else
  CONFIG->NAME_FADE = port_texdb_value(TABLE, lbl_802867A8 + 0x38B).f;
#endif
#ifdef __MWERKS__
  CONFIG->EDIT_CAMERA_XY = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x394)).f[0];
#else
  CONFIG->EDIT_CAMERA_XY = port_texdb_value(TABLE, lbl_802867A8 + 0x394).f;
#endif
  if (lbl_803796F0 == CONFIG->EDIT_CAMERA_XY) CONFIG->EDIT_CAMERA_XY = lbl_803796F4;
#ifdef __MWERKS__
  CONFIG->EDIT_CAMERA_ROTATION = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x39E)).f[0];
#else
  CONFIG->EDIT_CAMERA_ROTATION = port_texdb_value(TABLE, lbl_802867A8 + 0x39E).f;
#endif
  if (lbl_803796F0 == CONFIG->EDIT_CAMERA_ROTATION) CONFIG->EDIT_CAMERA_ROTATION = lbl_803796F8;
#ifdef __MWERKS__
  CONFIG->PARTNER_ANGLE = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x3A9)).f[0];
#else
  CONFIG->PARTNER_ANGLE = port_texdb_value(TABLE, lbl_802867A8 + 0x3A9).f;
#endif
#ifdef __MWERKS__
  CONFIG->WAIT_CLASS_CHANGE0 = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x3B6)).i[0];
#else
  CONFIG->WAIT_CLASS_CHANGE0 = port_texdb_value(TABLE, lbl_802867A8 + 0x3B6).i;
#endif
#ifdef __MWERKS__
  CONFIG->ANIMAL_JUMP_FLAG0 = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x3C4)).i[0];
#else
  CONFIG->ANIMAL_JUMP_FLAG0 = port_texdb_value(TABLE, lbl_802867A8 + 0x3C4).i;
#endif
#ifdef __MWERKS__
  CONFIG->ANIMAL_LANDING_FLAG0 = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x3D4)).i[0];
#else
  CONFIG->ANIMAL_LANDING_FLAG0 = port_texdb_value(TABLE, lbl_802867A8 + 0x3D4).i;
#endif
#ifdef __MWERKS__
  CONFIG->ANIMAL_JUMP_FLAG1 = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x3E7)).i[0];
#else
  CONFIG->ANIMAL_JUMP_FLAG1 = port_texdb_value(TABLE, lbl_802867A8 + 0x3E7).i;
#endif
#ifdef __MWERKS__
  CONFIG->ANIMAL_LANDING_FLAG1 = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x3F7)).i[0];
#else
  CONFIG->ANIMAL_LANDING_FLAG1 = port_texdb_value(TABLE, lbl_802867A8 + 0x3F7).i;
#endif
#ifdef __MWERKS__
  CONFIG->ANIMAL_DISTANCE0 = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x40A)).f[0];
#else
  CONFIG->ANIMAL_DISTANCE0 = port_texdb_value(TABLE, lbl_802867A8 + 0x40A).f;
#endif
#ifdef __MWERKS__
  CONFIG->BLEND_TIME = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x416)).i[0];
#else
  CONFIG->BLEND_TIME = port_texdb_value(TABLE, lbl_802867A8 + 0x416).i;
#endif
#ifdef __MWERKS__
  CONFIG->BLEND_TIME_STAND = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x420)).i[0];
#else
  CONFIG->BLEND_TIME_STAND = port_texdb_value(TABLE, lbl_802867A8 + 0x420).i;
#endif
#ifdef __MWERKS__
  CONFIG->BLEND_TIME_RUN = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x42F)).i[0];
#else
  CONFIG->BLEND_TIME_RUN = port_texdb_value(TABLE, lbl_802867A8 + 0x42F).i;
#endif
#ifdef __MWERKS__
  CONFIG->MAGIC_FADE = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x43C)).i[0];
#else
  CONFIG->MAGIC_FADE = port_texdb_value(TABLE, lbl_802867A8 + 0x43C).i;
#endif
#ifdef __MWERKS__
  CONFIG->MAGIC_FADE_TIME = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x446)).i[0];
#else
  CONFIG->MAGIC_FADE_TIME = port_texdb_value(TABLE, lbl_802867A8 + 0x446).i;
#endif
#ifdef __MWERKS__
  CONFIG->FLASH_FLAG = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x454)).i[0];
#else
  CONFIG->FLASH_FLAG = port_texdb_value(TABLE, lbl_802867A8 + 0x454).i;
#endif
#ifdef __MWERKS__
  set_text((S3 *)CONFIG->FLASH_EFFECT, (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x45E)).s);
#else
  set_text(&CONFIG->FLASH_EFFECT, port_texdb_value(TABLE, lbl_802867A8 + 0x45E).s);
#endif
#ifdef __MWERKS__
  CONFIG->SKILL_EFFECT_TIME = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x46A)).i[0];
#else
  CONFIG->SKILL_EFFECT_TIME = port_texdb_value(TABLE, lbl_802867A8 + 0x46A).i;
#endif
#ifdef __MWERKS__
  CONFIG->DEATH_EFFECT_TIME = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x477)).i[0];
#else
  CONFIG->DEATH_EFFECT_TIME = port_texdb_value(TABLE, lbl_802867A8 + 0x477).i;
#endif
#ifdef __MWERKS__
  CONFIG->SIDE_CAMERA_LENGTH = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x484)).f[0];
#else
  CONFIG->SIDE_CAMERA_LENGTH = port_texdb_value(TABLE, lbl_802867A8 + 0x484).f;
#endif
  if (lbl_803796F0 == CONFIG->SIDE_CAMERA_LENGTH) CONFIG->SIDE_CAMERA_LENGTH = lbl_803796FC;
#ifdef __MWERKS__
  CONFIG->SIDE_CAMERA_MIN = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x48F)).f[0];
#else
  CONFIG->SIDE_CAMERA_MIN = port_texdb_value(TABLE, lbl_802867A8 + 0x48F).f;
#endif
  if (lbl_803796F0 == CONFIG->SIDE_CAMERA_MIN) CONFIG->SIDE_CAMERA_MIN = lbl_80379700;
#ifdef __MWERKS__
  CONFIG->SIDE_CAMERA_MAX = (*(Buf (*)(TTexDb *, const Str &))&TexDbFind)(TABLE, Str(lbl_802867A8 + 0x49A)).f[0];
#else
  CONFIG->SIDE_CAMERA_MAX = port_texdb_value(TABLE, lbl_802867A8 + 0x49A).f;
#endif
  if (lbl_803796F0 == CONFIG->SIDE_CAMERA_MAX) CONFIG->SIDE_CAMERA_MAX = lbl_80379704;

#ifdef __MWERKS__
  (*(void * (*)(void *, s16))&TexDbDestroy)(TABLE, 1);
#else
  TexDbDestroy(TABLE, 1);
#endif
  return CONFIG;
}
#pragma pop
