#include "m2c/m2c_prelude.h"
#include "game/proto/battle_weapon_held.h"
#include "game/proto/battle_functions.h"
#include "game/proto/scene_model.h"
#include "game/proto/scene_actor_functions.h"
#include "game/battle/battle_actor_record.h"
#include "game/battle/battle_weapon_record.h"
#ifndef __MWERKS__
#ifdef FEPOR_RUNTIME
#include <stdio.h>
#include <stdlib.h>
// audio trace line for a battle name, bytes above 0x7f and backslashes as \xNN
static void battle_trace(const char *KIND, const char *NAME) {
  if (getenv("FEPOR_AUDIO_TRACE") == NULL) return;
  fprintf(stderr, "fepor: battle %s ", KIND);
  for (const unsigned char *C = (const unsigned char *)NAME; *C != 0; ++C) {
    if (*C >= 0x80 || *C == '\\') fprintf(stderr, "\\x%02x", *C);
    else fputc(*C, stderr);
  }
  fputc('\n', stderr);
}
#endif
#include "game/widget/model_widget.h"
#include "game/model/anim_file.h"
#ifdef PORT_AURORA
#include <new>
#else
inline void *operator new(PORT_SIZE_T, void *STORAGE) { return STORAGE; }
#endif
#include "game/battle/battle_effect_record.h"
#include "game/widget/layout_record.h"
#include "game/str_lifecycle.h"
#endif
#ifdef __MWERKS__
#define BATTLE_LAYOUT Mgr
#else
#define BATTLE_LAYOUT Layout800E8D50
#endif
#include "game/game_new.h"
#include "game/proto/system_functions.h"
#include "game/proto/Prim2D.h"
#include "game/proto/layer.h"
#include "game/proto/battle_effect.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/battle/battle_params.h"
#include "game/system/pad_record.h"
#include "game/save/system_record.h"
#include "game/proto/layout.h"
#include "game/proto/list_box_and_window_slots.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
PORT_ALIGNED(4, PORT_SECTION(".sdata2") const GXColor lbl_80378518__raw) = {0x20, 0x20, 0xFF, 0xFF};
#define lbl_80378518 lbl_80378518__raw
static void tu_pool_strings(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\223\372\226{\214\352";
  P[5] = "English";
  P[6] = "German";
  P[7] = "French";
  P[8] = "Spanish";
  P[9] = "Italian";
  P[10] = "Dutch";
  P[11] = "";
  P[12] = "D_";
  P[13] = "F_";
  P[14] = "S_";
  P[15] = "I_";
  P[16] = "_D";
  P[17] = "_F";
  P[18] = "_S";
  P[19] = "_I";
  P[20] = "\216\251\214R";
  P[21] = "\223G\214R";
  P[22] = "\222\206\227\247";
  P[23] = "\226\241\225\373";
  P[24] = "EID_MISS_GR";
  P[25] = "EID_MISS_FR";
  P[26] = "EID_MISS_SP";
  P[27] = "EID_MISS_IT";
  P[28] = "EID_MISS";
  P[29] = "EID_NODAMAGE_GR";
  P[30] = "EID_NODAMAGE_FR";
  P[31] = "EID_NODAMAGE_SP";
  P[32] = "EID_NODAMAGE_IT";
  P[33] = "EID_NODAMAGE";
  P[34] = "EID_CLOUDOFDUST";
  P[35] = "EID_WATERSPLASH2";
  P[36] = "EID_CLOUDOFSNOW";
  P[37] = "no";
  P[38] = "eff";
  P[39] = "EID_CLOUDOFDUST2";
  P[40] = "EID_WATERSPLASH3";
  P[41] = "EID_CLOUDOFSNOW2";
  P[42] = "EID_CLOUDOFDUST4";
  P[43] = "EID_WATERSPLASH5";
  P[44] = "EID_CLOUDOFSNOW4";
  P[45] = "EID_CLOUDOFDUST5";
  P[46] = "EID_WATERSPLASH6";
  P[47] = "EID_CLOUDOFSNOW5";
  P[48] = "l_hand";
  P[49] = "r_hand";
  P[50] = "_";
  P[51] = "\221\226\202\350";
  P[52] = "flash";
  P[53] = "amr1";
  P[54] = "amr2";
  P[55] = "gen1";
  P[56] = "gen2";
  P[57] = "geb1";
  P[58] = "EID_CLOUDOFDUST3";
  P[59] = "EID_WATERSPLASH4";
  P[60] = "EID_CLOUDOFSNOW3";
  P[61] = "kni1";
  P[62] = "kni2";
  P[63] = "misv";
  P[64] = "SFX_BTL_MOVE_HORSE1";
  P[65] = "pal1";
  P[66] = "pal2";
  P[67] = "pal3";
  P[68] = "timt";
  P[69] = "SFX_BTL_MOVE_HORSE3";
  P[70] = "beli";
  P[71] = "bet1";
  P[72] = "bet2";
  P[73] = "SFX_BTL_MOVE_BEAST1";
  P[74] = "bec1";
  P[75] = "bec2";
  P[76] = "SFX_BTL_MOVE_BEAST2";
  P[77] = "wht1";
  P[78] = "red1";
  P[79] = "red2";
  P[80] = "SFX_BTL_MOVE_DRAGON1";
  P[81] = "dren";
  P[82] = "SFX_BTL_MOVE_HUMAN1";
  P[83] = "SFX_BTL_MOVE_HUMAN2";
  P[84] = "neps";
  P[85] = "neph";
  P[86] = "mist";
  P[87] = "leto";
  P[88] = "lear";
  P[89] = "SFX_BTL_MOVE_HUMAN3";
  P[90] = "war1";
  P[91] = "brm1";
  P[92] = "bam1";
  P[93] = "helg";
  P[94] = "tig1";
  P[95] = "tig2";
  P[96] = "SFX_BTL_MOVE_HUMAN4";
  P[97] = "SFX_BTL_MOVE_SAND2";
  P[98] = "SFX_BTL_MOVE_SAND1";
  P[99] = "SFX_BTL_MOVE_WATER2";
  P[100] = "SFX_BTL_MOVE_WATER1";
  P[101] = "SFX_BTL_MOVE_SNOW2";
  P[102] = "SFX_BTL_MOVE_SNOW1";
  P[103] = "SFX_BTL_DAMAGE_SPECIAL2";
  P[104] = "SFX_BTL_DAMAGE_FINISH1";
  P[105] = "SFX_BTL_DAMAGE_SPECIAL1";
  P[106] = "SFX_BTL_DAMAGE_DOWN1";
  P[107] = "SFX_BTL_DAMAGE_UP1";
  P[108] = "SFX_BTL_DAMAGE_THRUST1";
  P[109] = "%s";
  P[110] = "TEXT";
  P[111] = "texnum";
  P[112] = "\210\332\223\256\221\254\223x";
  P[113] = "\212\324\215\207\202\242";
  P[114] = "\203W\203\203\203\223\203v\215U\214\202";
  P[115] = "\203W\203\203\203\223\203v\215U\214\202\202Q";
  P[116] = "\203W\203\203\203\223\203v\225K\216E";
  P[117] = "\203W\203\203\203\223\203v\216~\202\337";
  P[118] = "\203W\203\203\203\223\203v\211\234\213`";
  P[119] = "\224\362\215s\214n";
  P[120] = "\216~\202\337\224\362\202\321\213\216\202\350";
  P[121] = "\221\226\202\350\211\361\220\224";
  P[122] = "\203_\203\201\201[\203W\214\343\221\336";
  P[123] = "\225\342\212\324\221\254\223x";
  P[124] = "\210\332\223\256\225\342\212\324\221\254\223x";
  P[125] = "\221\322\213@\225\342\212\324\221\254\223x";
  P[126] = "\221\345\214^";
  P[127] = "\215\134\202\246";
  P[128] = "\211\361\224\360";
  P[129] = "(null)";
  P[130] = "zu/";
  P[131] = "/";
  P[132] = ".tpl";
  P[133] = "cam";
  P[134] = "root";
  P[135] = "mouth";
  P[136] = "\223\212\202\260";
  P[137] = "\225K\216E\223\212\202\260";
  P[138] = "\211\234\213`\223\212\202\260";
  P[139] = "SFX_BTL_FADE_DIE_AWAY1";
  P[140] = "\216\200\226S";
  P[141] = "\211\361\224\360_\211\361\224\360";
  P[142] = "SFX_BTL_MISS1";
  P[143] = "EID_K_SPARK_ND";
  P[144] = "SFX_BTL_NO_DAMAGE1";
  P[145] = "\203_\203\201\201[\203W";
  P[146] = "Window";
  P[147] = "Caption";
  P[148] = "\215U\214\202";
  P[149] = "\225K\216E";
  P[150] = "\211\234\213`";
  P[151] = "1";
  P[152] = "2";
  P[153] = "\215U\214\2022";
  P[154] = "\215U\214\2021";
  P[155] = "\225K\216E2";
  P[156] = "\225K\216E1";
  P[157] = "asnd";
  P[158] = "\220\240\221\253";
  P[159] = "\221\322\213@";
  P[160] = "\221\226\202\350_\215\134\202\246";
  P[161] = "ex1";
  P[162] = "ex2";
  P[163] = "EID_K_ATTACK";
  P[164] = "EID_K_SP_ATTACK";
  P[165] = "reng";
  P[166] = "Actor";
  P[167] = "default";
  P[168] = "no_";
  P[169] = "string compare: pos > len\012";
  P[170] = "basic_string::substr pos out of range\012";
  P[171] = "basic_string::assign pos out of range";
  P[172] = "basic_string::append pos out of range";
  P[173] = "string constructor: n > max_size\012";
  P[174] = "string copy constructor: pos > str len\012";
  P[175] = "basic_string::length error.  Resizing out of range\012";
  P[176] = "Memory allocation failure";
  P[177] = "basic_string::replace pos out of range\012";
  P[178] = "basic_string::length error\012";
  P[179] = "tree::insert length error\012";
}
extern void * lbl_80299680[];
static void tu_pool_lbl_8027D0F0(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\223\372\226{\214\352";
  P[5] = "English";
  P[6] = "German";
  P[7] = "French";
  P[8] = "Spanish";
  P[9] = "Italian";
  P[10] = "Dutch";
  P[11] = "";
  P[12] = "D_";
  P[13] = "F_";
  P[14] = "S_";
  P[15] = "I_";
  P[16] = "_D";
  P[17] = "_F";
  P[18] = "_S";
  P[19] = "_I";
}

#pragma push
#pragma cplusplus on
#include "game/proto/layout.h"
#ifdef __MWERKS__
template <class V3, class TARGET_T> struct FighterClass;
struct Vec;
extern "C" void BattleActorUpdate(FighterClass<Vec, Vec> *ACTOR);
#endif
#pragma pop
#ifdef __MWERKS__
Actor8011848C *BattleActorDestroy(Actor8011848C *ACTOR, s16 FLAGS);
#endif
typedef struct { f32 X, Y, Z; } Vec3;
#ifdef __MWERKS__
void BattleActorMoveTo(u8 *OBJECT, Vec3 TARGET, f32 SPEED, f32 ACCELERATION);
#else
void BattleActorMoveTo(Actor8011848C *ACTOR, const SceneVec3 *TARGET, f32 SPEED, f32 ACCELERATION);
#endif
s32 BattleWeaponGetStyle(void *WEAPON);
PORT_C_BEGIN
s32 BattleWeaponGetType(void *WEAPON);
PORT_C_END

#ifdef __MWERKS__
#define BATTLE_ACTOR_BASE(ACTOR) (&(ACTOR)->BASE)
#else
#define BATTLE_ACTOR_BASE(ACTOR) static_cast<Actor800E68A4 *>(ACTOR)
#endif

/* tu file MissEffectName */
#pragma push
#pragma force_active on
// the word "miss" over the target, in the player's language
char *MissEffectName(void) {
  switch (SYSTEM_RECORD.lang) {
  case LANGUAGE_GERMAN:
    return "EID_MISS_GR";
  case LANGUAGE_FRENCH:
    return "EID_MISS_FR";
  case LANGUAGE_SPANISH:
    return "EID_MISS_SP";
  case LANGUAGE_ITALIAN:
    return "EID_MISS_IT";
  default:
    return "EID_MISS";
  }
}
#pragma pop

/* tu file NoDamageEffectName */
#pragma push
#pragma force_active on
// the words "no damage"
char *NoDamageEffectName(void) {
  switch (SYSTEM_RECORD.lang) {
  case LANGUAGE_GERMAN:
    return "EID_NODAMAGE_GR";
  case LANGUAGE_FRENCH:
    return "EID_NODAMAGE_FR";
  case LANGUAGE_SPANISH:
    return "EID_NODAMAGE_SP";
  case LANGUAGE_ITALIAN:
    return "EID_NODAMAGE_IT";
  default:
    return "EID_NODAMAGE";
  }
}
#pragma pop

/* tu file BattleActorDraw */
#pragma push
#ifdef __MWERKS__
M2C_UNK ActorWidgetDraw(void *, s32);
void BattleBlendUpdate(void *MODEL);
#else
#include "game/battle/battle_blend_name.h"
PORT_C_BEGIN
void ActorWidgetDraw(u8 *OBJECT);
void BattleBlendUpdate(Rec801C998C *MODEL);
PORT_C_END
#endif

#pragma force_active on
// the draw slot. a blend from one motion into the next goes on a step first
void BattleActorDraw(void *OBJECT, s32 CONTEXT) {
#ifdef __MWERKS__
    if ((u32) ((Actor8011848C *)OBJECT)->BASE.NODE != 0U) {
        BattleBlendUpdate((void *)((Actor8011848C *)OBJECT)->BASE.NODE);
    }
    ActorWidgetDraw(OBJECT, CONTEXT);
#else
      static_cast<Actor8011848C *>(OBJECT)->Actor8011848C::v3(NULL);
#endif
}
#pragma pop

/* tu file BattleActorHasOwnCamera */
#pragma push
#pragma force_active on
// whether its motion has brought a camera of its own
u8 BattleActorHasOwnCamera(void *ACTOR) {
    return ((Actor8011848C *)ACTOR)->OWN_CAMERA;
}
#pragma pop

/* tu file BattleActorPlayMarks */
#pragma push
// the helpers of this function come in pairs because mwcc gives inline locals their stack slots level by level
#pragma cplusplus on

#ifdef __MWERKS__
struct Vec {
  f32 x, y, z;
  Vec() {}
  Vec(f32 a, f32 b, f32 c) { z = c; y = b; x = a; }
};
#endif
#include "game/str.h"
extern "C" {
void *StrAssignChars(void *STRING, sptr TEXT, u32 LENGTH);
s32 StrCompare(const void *sv, u32 pos, u32 n1, const char *p, u32 n2);
void *StrAssign(void *TO, void *FROM, u32 START, u32 LENGTH);
#ifdef PORT_GAME_SDK
u32 strlen(const char *);
#endif
}

#include "game/battle/effect_unit_classes.h"
#include "game/battle/battle_actor_record.h"
#ifdef __MWERKS__
typedef FighterClass<Vec> Fighter;
// the text and layout members are plain records in the shared lists
#define TEXT(STRING) (*(Str *)&(STRING))
#define LAYOUT_OF(ACTOR) ((Mgr *)(ACTOR)->FAC)
#endif
extern "C" {
#ifdef __MWERKS__
u8 ActorWidgetHasMark(Fighter *ACTOR, s32 KEY);
#endif
void LayoutShake(BATTLE_LAYOUT *LAYOUT, s32 KIND, s32 TICKS, f32 POWER);
#ifdef __MWERKS__
Vec SceneWidgetGetRotation(Fighter *ACTOR);
#else
void SceneWidgetGetRotation(Vec *OUT, u8 *P);
#endif

void BattleActorDust(void *OBJECT);
s32 ActorWidgetFindMark(void *ACTOR, s32 KEY, s32 FROM);
#ifdef __MWERKS__
void SceneWidgetMoveInTicks(Fighter *ACTOR, Vec TARGET, s32 TICKS);
char *BattleWeaponGetMotionName(void *WEAPON);
#endif
void WidgetShow(void *WIDGET);
void ActorWidgetAttach(void *ACTOR, void *HOLDER, char *JOINT);
Str StrConcatToChars(const char *LEFT, const Str &RIGHT);
Str StrConcatChars(const Str &LEFT, const char *RIGHT);
s32 ModelGetLastFrame(void *MODEL, const Str &MOTION);
#ifdef __MWERKS__
Vec ActorWidgetGetJointPlace(void *ACTOR, const char *JOINT);
#endif
#ifdef PORT_GAME_SDK
void PSVECAdd(const Vec *a, const Vec *b, Vec *ab);
void PSVECScale(const Vec *src, Vec *dst, f32 scale);
void PSVECNormalize(const Vec *src, Vec *dst);
#endif
}

static inline s32 cmp(Str *STRING, const char *WORD) { u32 L = strlen(WORD); return StrCompare(STRING, 0, STRING->a, WORD, L); }
static inline void assign(Str *TO, const Str &FROM) { StrAssign(TO, (void *)&FROM, 0, -1); }

#ifndef __MWERKS__
static void battle_popup(Actor8011848C *ACTOR, const Str &NAME, const SceneVec3 &POSITION);
#endif

#pragma opt_common_subs off
#pragma force_active on
#ifdef __MWERKS__
static inline void foot_effect(Fighter *ACTOR, Str &NAME);
// the effect under its feet that fits the ground
static inline void ground_effect(Fighter *ACTOR, const char *DUST, const char *WATER, const char *SNOW) {
  Str NAME;
  switch (ACTOR->GROUND) {
  case GROUND_DUST: StrAssignChars(&NAME, (sptr)DUST, strlen(DUST)); break;
  case GROUND_WATER: StrAssignChars(&NAME, (sptr)WATER, strlen(WATER)); break;
  case GROUND_SNOW: StrAssignChars(&NAME, (sptr)SNOW, strlen(SNOW)); break;
  default: return;
  }
  foot_effect(ACTOR, NAME);
}

static inline void foot_effect(Fighter *ACTOR, Str &NAME) {
  Vec POSITION((0.0f), (0.0f), (0.0f));
  if (cmp(&NAME, "no") != 0) {
    POSITION = ACTOR->v12(0);
    POSITION.y = (0.0f);
    Unit *EFFECT = new Unit(LAYOUT_OF(ACTOR), Str("eff"), NAME, POSITION, SceneWidgetGetRotation(ACTOR));
    EFFECT->v11(lbl_80376528->FOOT_EFFECT_SCALE_X, lbl_80376528->FOOT_EFFECT_SCALE_Y, lbl_80376528->FOOT_EFFECT_SCALE_Z);
    BattleEffectTakesMist(EFFECT);
    LAYOUT_OF(ACTOR)->v5(EFFECT);
  }
}

static inline Vec place_before_partner(Fighter *ACTOR, f32 SCALE);
// where it stands to strike: SCALE times its reach in front of its partner
static inline Vec strike_place(Fighter *ACTOR, f32 SCALE) {
  if (ACTOR->PARTNER == NULL) {
    Vec HERE;
    HERE.x = ACTOR->POSITION.x;
    HERE.y = (0.0f);
    HERE.z = ACTOR->POSITION.z;
    return HERE;
  }
  return place_before_partner(ACTOR, SCALE);
}

static inline Vec place_before_partner(Fighter *ACTOR, f32 SCALE) {
  Vec FEET = ACTOR->v12(0);
  Vec PARTNER = ACTOR->PARTNER->v12(0);
  // the model may stand beside the actor's own position
  Vec PLACE;
  PLACE.x = PARTNER.x - (FEET.x - ACTOR->POSITION.x);
  PLACE.y = (0.0f);
  PLACE.z = (0.0f);
  Vec BACK;
  BACK.x = -ACTOR->DIRECTION.x;
  BACK.y = (0.0f);
  BACK.z = (0.0f);
  PSVECScale(&BACK, &BACK, ACTOR->REACH * SCALE);
  PSVECAdd(&PLACE, &BACK, &PLACE);
  Vec RESULT;
  RESULT.x = PLACE.x;
  RESULT.y = (0.0f);
  RESULT.z = (0.0f);
  return RESULT;
}

static inline Vec place_at_back(Fighter *TARGET, s32 DISTANCE_ROW);
// a place behind TARGET. DISTANCE_ROW is the offset of the distance in the tuning values
static inline Vec place_behind(Fighter *TARGET, s32 DISTANCE_ROW) {
  return place_at_back(TARGET, DISTANCE_ROW);
}

static inline Vec place_at_back(Fighter *TARGET, s32 DISTANCE_ROW) {
  {
    f32 DISTANCE = *(f32 *)((u8 *)lbl_80376528 + DISTANCE_ROW);
    Vec FEET = TARGET->v12(0);
    Vec PARTNER = TARGET->PARTNER->v12(0);
    Vec BASE;
    BASE.x = FEET.x;
    BASE.y = (0.0f);
    BASE.z = (0.0f);
    Vec PLACE;
    Vec BACK;
    BACK.x = -TARGET->DIRECTION.x;
    BACK.y = (0.0f);
    BACK.z = (0.0f);
    PSVECNormalize(&BACK, &BACK);
    PSVECScale(&BACK, &BACK, DISTANCE);
    PSVECAdd(&BASE, &BACK, &PLACE);
    return Vec(PLACE.x, (0.0f), (0.0f));
  }
}

// puts the weapon into its hand, a bow into the left one, and takes the motions for it
static inline void take_weapon(Fighter *ACTOR) {
  if (ACTOR->WEAPON != NULL) {
    s32 TYPE = BattleWeaponGetType(ACTOR->WEAPON);
    WidgetShow(ACTOR->WEAPON);
    if (TYPE == WEAPON_TYPE_BOW) {
      ActorWidgetAttach(ACTOR->WEAPON, ACTOR, "l_hand");
    } else {
      ActorWidgetAttach(ACTOR->WEAPON, ACTOR, "r_hand");
    }
    assign(&TEXT(ACTOR->MOTION_PREFIX), StrConcatToChars(BattleWeaponGetMotionName(ACTOR->WEAPON), Str("_")));
  }
  // without a run it stays where it is
  if (ModelGetLastFrame(ACTOR->RESOURCE, StrConcatChars(TEXT(ACTOR->MOTION_PREFIX), WORD_RUN)) == 0) ACTOR->ARRIVED = 1;
}

// what the marks on this frame of the motion ask for: a shaking picture, dust, leaps, the weapon back in the hand, a
// flash
extern "C" void BattleActorPlayMarks(Fighter *ACTOR) {
  Vec PLACE((0.0f), (0.0f), (0.0f));
  Vec MUZZLE((0.0f), (0.0f), (0.0f));

  // the picture shakes for a second, or until the key that ends it
  if (ActorWidgetHasMark(ACTOR, MOTION_KEY_QUAKE)) LayoutShake(LAYOUT_OF(ACTOR), 0, 0x3C, lbl_80376528->QUAKE);
  if (ActorWidgetHasMark(ACTOR, MOTION_KEY_QUAKE_WEAK)) LayoutShake(LAYOUT_OF(ACTOR), 0, 0x3C, lbl_80376528->QUAKE_WEAK);
  if (ActorWidgetHasMark(ACTOR, MOTION_KEY_QUAKE_HARD)) LayoutShake(LAYOUT_OF(ACTOR), 0, 0x3C, lbl_80376528->QUAKE_HARD);
  if (ActorWidgetHasMark(ACTOR, MOTION_KEY_SHAKE)) LayoutShake(LAYOUT_OF(ACTOR), 0, -1, lbl_80376528->QUAKE);
  if (ActorWidgetHasMark(ACTOR, MOTION_KEY_SHAKE_WEAK)) LayoutShake(LAYOUT_OF(ACTOR), 0, -1, lbl_80376528->QUAKE_WEAK);
  if (ActorWidgetHasMark(ACTOR, MOTION_KEY_SHAKE_HARD)) LayoutShake(LAYOUT_OF(ACTOR), 0, -1, lbl_80376528->QUAKE_HARD);
  if (ActorWidgetHasMark(ACTOR, MOTION_KEY_SHAKE_END)) LayoutEndShake((Layout800E8D50 *)LAYOUT_OF(ACTOR), lbl_80376528->QUAKE);
  if (ActorWidgetHasMark(ACTOR, MOTION_KEY_DUST1)) ground_effect(ACTOR, "EID_CLOUDOFDUST", "EID_WATERSPLASH2", "EID_CLOUDOFSNOW");
  if (ActorWidgetHasMark(ACTOR, MOTION_KEY_DUST2)) ground_effect(ACTOR, "EID_CLOUDOFDUST2", "EID_WATERSPLASH3", "EID_CLOUDOFSNOW2");
  if (ActorWidgetHasMark(ACTOR, MOTION_KEY_DUST3)) BattleActorDust(ACTOR);
  if (ActorWidgetHasMark(ACTOR, MOTION_KEY_DUST4)) ground_effect(ACTOR, "EID_CLOUDOFDUST4", "EID_WATERSPLASH5", "EID_CLOUDOFSNOW4");
  if (ActorWidgetHasMark(ACTOR, MOTION_KEY_DUST5)) ground_effect(ACTOR, "EID_CLOUDOFDUST5", "EID_WATERSPLASH6", "EID_CLOUDOFSNOW5");

  // leaps to the target or over it, the way takes until the key that lands
  if (ActorWidgetHasMark(ACTOR, MOTION_KEY_LEAP) && ACTOR->DISTANCE == 1) {
    if (ACTOR->FLIES != 0) {
      PLACE = strike_place(ACTOR, (1.20000005f));
    } else {
      PLACE = strike_place(ACTOR, (1.0f));
    }
    ACTOR->RUNNING = 0;
    ACTOR->LEAPT = 1;
    SceneWidgetMoveInTicks(ACTOR, PLACE, ActorWidgetFindMark((void *)ACTOR, MOTION_KEY_LAND, ACTOR->MOTION_TICK) - ACTOR->MOTION_TICK);
    ACTOR->KEEPS_CLEAR = 0;
  }
  if (ActorWidgetHasMark(ACTOR, MOTION_KEY_LEAP_BEHIND) && ACTOR->DISTANCE == 1) {
    Fighter *PARTNER = ACTOR->PARTNER;
    if (PARTNER != NULL) PLACE = place_behind(PARTNER, PORT_OFFSET(Cfg80376528, FINISH_DISTANCE)); else PLACE = ACTOR->v12(0);
    ACTOR->RUNNING = 0;
    SceneWidgetMoveInTicks(ACTOR, PLACE, ActorWidgetFindMark((void *)ACTOR, MOTION_KEY_LAND, ACTOR->MOTION_TICK) - ACTOR->MOTION_TICK);
    BattleActorDust(ACTOR);
    ACTOR->KEEPS_CLEAR = 0;
  }
  // the beasts leap behind the target and back
  if (ActorWidgetHasMark(ACTOR, lbl_80376528->ANIMAL_JUMP_FLAG0)) {
    Fighter *PARTNER = ACTOR->PARTNER;
    if (PARTNER != NULL) PLACE = place_behind(PARTNER, PORT_OFFSET(Cfg80376528, ANIMAL_DISTANCE0)); else PLACE = ACTOR->v12(0);
    ACTOR->RUNNING = 0;
    SceneWidgetMoveInTicks(ACTOR, PLACE, ActorWidgetFindMark((void *)ACTOR, lbl_80376528->ANIMAL_LANDING_FLAG0, ACTOR->MOTION_TICK) - ACTOR->MOTION_TICK);
    BattleActorDust(ACTOR);
    ACTOR->KEEPS_CLEAR = 0;
  }
  if (ActorWidgetHasMark(ACTOR, lbl_80376528->ANIMAL_JUMP_FLAG1)) {
    PLACE = strike_place(ACTOR, (1.0f));
    ACTOR->RUNNING = 0;
    SceneWidgetMoveInTicks(ACTOR, PLACE, ActorWidgetFindMark((void *)ACTOR, lbl_80376528->ANIMAL_LANDING_FLAG1, ACTOR->MOTION_TICK) - ACTOR->MOTION_TICK);
    BattleActorDust(ACTOR);
    ACTOR->KEEPS_CLEAR = 0;
  }
  if (ActorWidgetHasMark(ACTOR, MOTION_KEY_TAKE_WEAPON)) take_weapon(ACTOR);
  if (ActorWidgetHasMark(ACTOR, MOTION_KEY_HOLD)) ACTOR->HOLDS_POSE = 1;

  // a flash at the joint of that name of the arrow or the weapon
  if (lbl_80376528->FLASH_FLAG != 0 && ActorWidgetHasMark(ACTOR, lbl_80376528->FLASH_FLAG) && ACTOR->WEAPON != NULL) {
    if (ACTOR->ARROW != NULL) {
      MUZZLE = ActorWidgetGetJointPlace(ACTOR->ARROW, "flash");
    } else {
      MUZZLE = ActorWidgetGetJointPlace(ACTOR->WEAPON, "flash");
    }
    LAYOUT_OF(ACTOR)->v5(new Unit(LAYOUT_OF(ACTOR), Str("eff"), TEXT(lbl_80376528->FLASH_EFFECT), MUZZLE, SceneWidgetGetRotation(ACTOR)));
  }
  if (lbl_80376528->FLASH_FLAG2 != 0 && ActorWidgetHasMark(ACTOR, lbl_80376528->FLASH_FLAG2) && ACTOR->WEAPON != NULL) {
    if (ACTOR->ARROW != NULL) {
      MUZZLE = ActorWidgetGetJointPlace(ACTOR->ARROW, "flash");
    } else {
      MUZZLE = ActorWidgetGetJointPlace(ACTOR->WEAPON, "flash");
    }
    LAYOUT_OF(ACTOR)->v5(new Unit(LAYOUT_OF(ACTOR), Str("eff"), TEXT(lbl_80376528->FLASH_EFFECT2), MUZZLE, SceneWidgetGetRotation(ACTOR)));
  }
}
#else
PORT_C_ENTRY void BattleActorTakeWeapon(u8 *OBJECT, void *NEW_WEAPON);

// where it stands to strike: SCALE times its reach in front of its partner
static SceneVec3 strike_place(Actor8011848C *ACTOR, f32 SCALE) {
  if (ACTOR->PARTNER == NULL) return {ACTOR->POSITION.x, 0.0f, ACTOR->POSITION.z};
  const f32 FEET_OFFSET = ACTOR->v12(0).x - ACTOR->POSITION.x;
  const f32 X = ACTOR->PARTNER->v12(0).x - FEET_OFFSET - ACTOR->DIRECTION.x * (ACTOR->REACH * SCALE);
  return {X, 0.0f, 0.0f};
}

// a place behind its partner
static SceneVec3 place_behind(Actor8011848C *ACTOR, Actor8011848C *PARTNER, f32 DISTANCE) {
  if (PARTNER == NULL) return ACTOR->v12(0);
  Vec BACK = {-PARTNER->DIRECTION.x, 0.0f, 0.0f};
  (*(void (*)(const Vec *, Vec *))&PSVECNormalize)(&BACK, &BACK);
  return {PARTNER->v12(0).x + BACK.x * DISTANCE, 0.0f, 0.0f};
}

// leaps to TARGET, the way takes until KEY, the frame it lands on
static void leap_to(Actor8011848C *ACTOR, const SceneVec3 &TARGET, s32 KEY) {
  ACTOR->RUNNING = 0;
  ACTOR->v15(&TARGET, ActorWidgetFindMark(ACTOR, KEY, ACTOR->MOTION_TICK) - ACTOR->MOTION_TICK);
  ACTOR->KEEPS_CLEAR = 0;
}

// what the marks on this frame of the motion ask for: a shaking picture, dust, leaps, the weapon back in the hand, a
// flash
extern "C" void BattleActorPlayMarks(Actor8011848C *ACTOR) {
  Layout800E8D50 *LAYOUT = static_cast<Layout800E8D50 *>(ACTOR->RES);
  const f32 RATES[] = {lbl_80376528->QUAKE, lbl_80376528->QUAKE_WEAK, lbl_80376528->QUAKE_HARD};
  // the picture shakes for a second, or until the key that ends it
  for (s32 i = 0; i < 3; ++i) {
    if (ActorWidgetHasMark(ACTOR, MOTION_KEY_QUAKE + i)) LayoutShake(LAYOUT, 0, 0x3C, RATES[i]);
  }
  for (s32 i = 0; i < 3; ++i) {
    if (ActorWidgetHasMark(ACTOR, MOTION_KEY_SHAKE + i)) LayoutShake(LAYOUT, 0, -1, RATES[i]);
  }
  if (ActorWidgetHasMark(ACTOR, MOTION_KEY_SHAKE_END)) LayoutEndShake(LAYOUT, RATES[0]);
  const s32 KEYS[] = {MOTION_KEY_DUST1, MOTION_KEY_DUST2, MOTION_KEY_DUST3, MOTION_KEY_DUST4, MOTION_KEY_DUST5};
  if (ACTOR->GROUND >= GROUND_DUST && ACTOR->GROUND <= GROUND_SNOW) {
    static const char *const NAMES[][3] = {
        {"EID_CLOUDOFDUST", "EID_WATERSPLASH2", "EID_CLOUDOFSNOW"},
        {"EID_CLOUDOFDUST2", "EID_WATERSPLASH3", "EID_CLOUDOFSNOW2"},
        {NULL, NULL, NULL},
        {"EID_CLOUDOFDUST4", "EID_WATERSPLASH5", "EID_CLOUDOFSNOW4"},
        {"EID_CLOUDOFDUST5", "EID_WATERSPLASH6", "EID_CLOUDOFSNOW5"}};
    for (u32 i = 0; i < sizeof(KEYS) / sizeof(KEYS[0]); ++i) {
      if (!ActorWidgetHasMark(ACTOR, KEYS[i])) continue;
      if (KEYS[i] == MOTION_KEY_DUST3) {
        BattleActorDust(ACTOR);
      } else {
        const char *TEXT = NAMES[i][ACTOR->GROUND - GROUND_DUST];
        const u32 LENGTH = strlen(TEXT);
        const StrRaw NAME = {LENGTH, LENGTH, const_cast<char *>(TEXT)};
        BattleActorFootEffect(ACTOR, &NAME, 1);
      }
    }
  } else if (ActorWidgetHasMark(ACTOR, MOTION_KEY_DUST3)) {
    BattleActorDust(ACTOR);
  }
  // leaps to the target or over it
  if (ActorWidgetHasMark(ACTOR, MOTION_KEY_LEAP) && ACTOR->DISTANCE == 1) {
    ACTOR->LEAPT = 1;
    leap_to(ACTOR, strike_place(ACTOR, ACTOR->FLIES != 0 ? 1.20000005f : 1.0f), MOTION_KEY_LAND);
  }
  if (ActorWidgetHasMark(ACTOR, MOTION_KEY_LEAP_BEHIND) && ACTOR->DISTANCE == 1) {
    leap_to(ACTOR, place_behind(ACTOR, ACTOR->PARTNER, lbl_80376528->FINISH_DISTANCE), MOTION_KEY_LAND);
    BattleActorDust(ACTOR);
  }
  // the beasts leap behind the target and back
  if (ActorWidgetHasMark(ACTOR, lbl_80376528->ANIMAL_JUMP_FLAG0)) {
    leap_to(ACTOR, place_behind(ACTOR, ACTOR->PARTNER, lbl_80376528->ANIMAL_DISTANCE0), lbl_80376528->ANIMAL_LANDING_FLAG0);
    BattleActorDust(ACTOR);
  }
  if (ActorWidgetHasMark(ACTOR, lbl_80376528->ANIMAL_JUMP_FLAG1)) {
    leap_to(ACTOR, strike_place(ACTOR, 1.0f), lbl_80376528->ANIMAL_LANDING_FLAG1);
    BattleActorDust(ACTOR);
  }
  if (ActorWidgetHasMark(ACTOR, MOTION_KEY_TAKE_WEAPON)) BattleActorTakeWeapon(reinterpret_cast<u8 *>(ACTOR), NULL);
  if (ActorWidgetHasMark(ACTOR, MOTION_KEY_HOLD)) ACTOR->HOLDS_POSE = 1;
  // a flash at the joint of that name of the arrow or the weapon
  if (ACTOR->WEAPON != NULL) {
    const s32 FLASH_KEYS[] = {lbl_80376528->FLASH_FLAG, lbl_80376528->FLASH_FLAG2};
    const StrRaw *NAMES[] = {&lbl_80376528->FLASH_EFFECT, &lbl_80376528->FLASH_EFFECT2};
    const Weapon8019B8E4 *SOURCE = ACTOR->ARROW != NULL ? ACTOR->ARROW : ACTOR->WEAPON;
    for (s32 i = 0; i < 2; ++i) {
      // BattleParamInit never fills the second key and its name, so the key is what the heap held and the effect has no
      // name. the original has the same bug
      if (NAMES[i]->data == NULL) continue;
      if (FLASH_KEYS[i] == 0 || !ActorWidgetHasMark(ACTOR, FLASH_KEYS[i])) continue;
      Vec FLASH = {};
      port_gnode_joint_position(SOURCE->NODE, port_gnode_find_joint(SOURCE->NODE, "flash"), &FLASH);
      if (!(FLASH.x > -1000.0f && FLASH.x < 1000.0f)) FLASH = {};
      battle_popup(ACTOR, Str(NAMES[i]->data), SceneVec3{FLASH.x, FLASH.y, FLASH.z});
    }
  }
}
#endif
#pragma pop

/* tu file BattleActorDust */
#pragma push
/* tu file BattleActorDust */
#pragma push
#pragma cplusplus on

#include "game/sstr.h"

#pragma opt_common_subs off
static inline s32 cmp__5(void *STRING, const char *WORD) { u32 L = strlen(WORD); return StrCompare(STRING, 0, *(u32 *)STRING, WORD, L); }
static inline void set_text(SStr *STRING, const char *WORD) { StrAssignChars(STRING, (sptr)WORD, strlen(WORD)); }

#ifdef __MWERKS__
static inline void foot_effect__5(Fighter *ACTOR, SStr &NAME) {
  Vec POSITION((0.0f), (0.0f), (0.0f));
  if (cmp__5(&NAME, "no") != 0) {
    POSITION = ACTOR->v12(0);
    POSITION.y = (0.0f);
    Unit *EFFECT = new Unit(LAYOUT_OF(ACTOR), Str("eff"), TEXT(NAME), POSITION, SceneWidgetGetRotation(ACTOR));
    EFFECT->v11(lbl_80376528->FOOT_EFFECT_SCALE_X, lbl_80376528->FOOT_EFFECT_SCALE_Y, lbl_80376528->FOOT_EFFECT_SCALE_Z);
    BattleEffectTakesMist(EFFECT);
    LAYOUT_OF(ACTOR)->v5(EFFECT);
  }
}

#endif
#pragma force_active on
// the cloud when it starts to run or leaps. the armoured knights and generals make none
#ifdef __MWERKS__
extern "C" void BattleActorDust(void *OBJECT) {
  Fighter *ACTOR = (Fighter *)OBJECT;
  SStr NAME;
  if (cmp__5(&ACTOR->MODEL_NAME, "amr1") == 0 || cmp__5(&ACTOR->MODEL_NAME, "amr2") == 0 ||
      cmp__5(&ACTOR->MODEL_NAME, "gen1") == 0 || cmp__5(&ACTOR->MODEL_NAME, "gen2") == 0 ||
      cmp__5(&ACTOR->MODEL_NAME, "geb1") == 0) {
    return;
  }
  switch (ACTOR->GROUND) {
  case GROUND_DUST:
    set_text(&NAME, "EID_CLOUDOFDUST3");
    break;
  case GROUND_WATER:
    set_text(&NAME, "EID_WATERSPLASH4");
    break;
  case GROUND_SNOW:
    set_text(&NAME, "EID_CLOUDOFSNOW3");
    break;
  default:
    return;
  }
  foot_effect__5(ACTOR, NAME);
}
#else
extern "C" void BattleActorDust(void *OBJECT) {
  Actor8011848C *ACTOR = static_cast<Actor8011848C *>(OBJECT);
  const char *MODELS[] = {"amr1", "amr2", "gen1", "gen2", "geb1"};
  for (const char *MODEL : MODELS) {
    if (StrCompare(&ACTOR->MODEL_NAME, 0, ACTOR->MODEL_NAME.size, MODEL, 4) == 0) return;
  }
  if (ACTOR->GROUND < GROUND_DUST || ACTOR->GROUND > GROUND_SNOW) return;

  const char *NAMES[] = {"EID_CLOUDOFDUST3", "EID_WATERSPLASH4", "EID_CLOUDOFSNOW3"};
  const char *NAME = NAMES[ACTOR->GROUND - GROUND_DUST];
  const u32 LENGTH = strlen(NAME);
  const StrRaw VIEW = {LENGTH, LENGTH, const_cast<char *>(NAME)};
  BattleActorFootEffect(ACTOR, &VIEW, 1);
}
#endif
#pragma pop
#pragma pop

/* tu file BattleActorFootEffect */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

// mwcc gives a destructor the force_active setting of the next type it meets, so one has to come before the pragma.
// without it the linker keeps the destructor of SStr, which the original does not have
struct Str;

static inline bool differs(const Str *STRING, const char *WORD) { u32 LENGTH = strlen(WORD); return StrCompare(STRING, 0, STRING->a, WORD, LENGTH) != 0; }

#pragma opt_common_subs off
#pragma force_active on
// plays the effect NAME where the actor stands, "no" is none. FOGGED is 1 for the ones under the feet, which
// lie in the fog of the stage
#ifdef __MWERKS__
extern "C" void BattleActorFootEffect(Fighter *ACTOR, const Str &NAME, u8 FOGGED) {
  Vec POSITION((0.0f), (0.0f), (0.0f));
  Unit *EFFECT;

  if (differs(&NAME, "no")) {
    POSITION = ACTOR->v12(0);
    POSITION.y = (0.0f);
    EFFECT = new Unit(LAYOUT_OF(ACTOR), Str("eff"), NAME, POSITION, SceneWidgetGetRotation(ACTOR));
    EFFECT->v11(lbl_80376528->FOOT_EFFECT_SCALE_X, lbl_80376528->FOOT_EFFECT_SCALE_Y, lbl_80376528->FOOT_EFFECT_SCALE_Z);
    if (FOGGED) BattleEffectTakesMist(EFFECT);
    LAYOUT_OF(ACTOR)->v5(EFFECT);
  }
}
#else
extern "C" void BattleActorFootEffect(Actor8011848C *ACTOR, const StrRaw *NAME, u8 FOGGED) {
  const char *TEXT = NAME->data != NULL ? NAME->data : "";
  if (StrCompare(NAME, 0, NAME->size, "no", 2) == 0) return;
#ifdef FEPOR_RUNTIME
  battle_trace("effect", TEXT);
#endif

  SceneWidget800DC430 &SCENE = *ACTOR;
  ResIface *SOURCE = SCENE.RES;
  const SceneVec3 ROOT = ACTOR->v12(0);
  const Vec POSITION = {ROOT.x, 0.0f, ROOT.z};
  const Vec ROTATION = {SCENE.ROTATION.x, SCENE.ROTATION.y, SCENE.ROTATION.z};
  EffectUnit8015295C *EFFECT = new EffectUnit8015295C(SOURCE, Str("eff"), Str(TEXT), POSITION, ROTATION);
  if (EFFECT != NULL) {
    EFFECT->v11(lbl_80376528->FOOT_EFFECT_SCALE_X, lbl_80376528->FOOT_EFFECT_SCALE_Y, lbl_80376528->FOOT_EFFECT_SCALE_Z);
    if (FOGGED) BattleEffectTakesMist(EFFECT);
    SOURCE->v5(EFFECT);
  }
}
#endif
#pragma pop

/* tu file BattleActorFootstep */
#pragma push
#pragma use_lmw_stmw on

#include "game/battle/scene_vec.h"

#ifdef __MWERKS__
s8 SFXPlayAt(const char *NAME, u8 VOLUME, f32 X, f32 Y, f32 Z);
#else
PORT_C_ENTRY s8 SFXPlayAt(const char *NAME, s32 VOLUME, f32 X, f32 Y, f32 Z);
#endif

#define IS(NAME) (cmp__5((&BASE->MODEL_NAME), NAME) == 0)
#define STEP_SOUND(NAME, LOUDNESS) SFXPlayAt(NAME, LOUDNESS, POSITION->x, POSITION->y, POSITION->z)

#pragma opt_common_subs off
#pragma force_active on
// one footstep: the sound of its kind of feet, softer on sand, water and snow where that sound comes on top
void BattleActorFootstep(u8 *OBJECT, Vec__7 *POSITION) {
  Actor8011848C *ACTOR = (Actor8011848C *)OBJECT;
  Actor800E68A4 *BASE = BATTLE_ACTOR_BASE(ACTOR);
  u8 HORSE = 0;
  u8 BEAST = 0;
  s32 VOLUME = 0x50;

  if (ACTOR->FOOTSTEPS == 0) VOLUME = 0x64;
  if (IS("kni1") || IS("kni2") || IS("misv")) {
    STEP_SOUND("SFX_BTL_MOVE_HORSE1", VOLUME);
    HORSE = 1;
  } else if (IS("pal1") || IS("pal2") || IS("pal3") || IS("timt")) {
    STEP_SOUND("SFX_BTL_MOVE_HORSE3", VOLUME);
    HORSE = 1;
  } else if (IS("beli") || IS("bet1") || IS("bet2")) {
    STEP_SOUND("SFX_BTL_MOVE_BEAST1", VOLUME);
    BEAST = 1;
  } else if (IS("bec1") || IS("bec2")) {
    STEP_SOUND("SFX_BTL_MOVE_BEAST2", VOLUME);
    BEAST = 1;
  } else if (IS("wht1") || IS("red1") || IS("red2")) {
    STEP_SOUND("SFX_BTL_MOVE_DRAGON1", VOLUME);
  } else if (IS("dren")) {
    STEP_SOUND("SFX_BTL_MOVE_HUMAN1", VOLUME);
  } else if (IS("amr1") || IS("amr2") || IS("gen1") || IS("gen2") || IS("geb1")) {
    STEP_SOUND("SFX_BTL_MOVE_HUMAN2", VOLUME);
    LayoutShake(PORT_CAST(BATTLE_LAYOUT *, BASE->FAC), 1, 0x3C, lbl_80376528->QUAKE_ARMOR_WALK);
  } else if (IS("neps") || IS("neph") || IS("mist") || IS("leto") || IS("lear") || (s32)*StrGetChar((&BASE->MODEL_NAME), 2) == 'f') {
    STEP_SOUND("SFX_BTL_MOVE_HUMAN3", VOLUME);
  } else if (IS("war1") || IS("brm1") || IS("bam1") || IS("helg") || IS("tig1") || IS("tig2")) {
    STEP_SOUND("SFX_BTL_MOVE_HUMAN4", VOLUME);
  } else {
    STEP_SOUND("SFX_BTL_MOVE_HUMAN1", VOLUME);
  }
  // hooves and paws have a sound of their own on soft ground
  switch (ACTOR->FOOTSTEPS) {
  case GROUND_DUST:
    if (HORSE || BEAST) {
      STEP_SOUND("SFX_BTL_MOVE_SAND2", 0x64);
    } else {
      STEP_SOUND("SFX_BTL_MOVE_SAND1", 0x64);
    }
    break;
  case GROUND_WATER:
    if (HORSE || BEAST) {
      STEP_SOUND("SFX_BTL_MOVE_WATER2", 0x64);
    } else {
      STEP_SOUND("SFX_BTL_MOVE_WATER1", 0x64);
    }
    break;
  case GROUND_SNOW:
    if (HORSE || BEAST) {
      STEP_SOUND("SFX_BTL_MOVE_SNOW2", 0x64);
    } else {
      STEP_SOUND("SFX_BTL_MOVE_SNOW1", 0x64);
    }
    break;
  }
}
#undef IS
#undef STEP_SOUND
#pragma pop

/* tu file BattleActorDrawDebugText */
#pragma push
PORT_C_BEGIN
#include "game/proto/str_chars.h"

PORT_C_END

#ifdef PORT_GAME_SDK
int sprintf(char *, const char *, ...);
#endif

#pragma opt_common_subs off
#pragma force_active on
// debug text: the names of its motion and of the file the motion comes from
PORT_C_ENTRY void BattleActorDrawDebugText(Actor8011848C *ACTOR, s32 X, s32 Y) {
  Actor800E68A4 *BASE = BATTLE_ACTOR_BASE(ACTOR);
  char LINE[0x80];

  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, (0.0f), (0.0f), (1.0f));
  Gfx2DStateTexture(NULL, 0x13);
  Gfx2DStateEnd();
  sprintf(LINE, "%s", StrChars(&BASE->MOTION));
  Gfx2DBeginDraw(5);
  Gfx2DSetTextPosition(X, Y);
  Gfx2DSetText(LINE);
  Gfx2DSetScale(0.666666687f);
  Gfx2DSetTopColor(0xFF, 0xFF, 0xFF, 0xFF);
  Gfx2DEndDraw();
  sprintf(LINE, "%s", (const char *)ModelGetMotionFile(BASE->RESOURCE, &BASE->MOTION));
  Gfx2DBeginDraw(5);
  Gfx2DSetTextPosition(X, Y + 0x10);
  Gfx2DSetText(LINE);
  Gfx2DSetScale(0.666666687f);
  Gfx2DSetTopColor(0xFF, 0xFF, 0xFF, 0xFF);
  Gfx2DEndDraw();
}
#pragma pop

/* tu file BattleActorReadParam */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

#include "game/widget/tex_db_name.h"

union Val {
    s32 i;
    f32 f;
    u32 w[8];
};

#include "game/widget/texdb.h"

extern "C" {
s32 TexDbNextRow(void *DB);
#ifdef __MWERKS__
Str TexDbGetName(void *DB);
#else
void TexDbGetName(void *OUT, u8 *DB);
#endif
#ifdef __MWERKS__
Name TexDbGetValue(void *DB);
#else
CfgVal TexDbGetValue(Rec800C9A50 *DB);
#endif
#ifdef __MWERKS__
Val TexDbFind(void *DB, const Str &KEY);
StrPair800D6218 *StrTreeGetEntry(void *TREE, const Str *KEY);
void *TexDbDestroy(void *DB, s16 FLAGS);
#else
Rec800C9A50 *TexDbDestroy(Rec800C9A50 *DB, s16 FLAGS);
#endif
#ifdef __MWERKS__
void *__nw__FUl(u32);
#endif

static inline void assign__9(Str *TO, const Str &FROM) {
    (*(void (*)(Str *TO, const Str &FROM, u32 START, u32 LENGTH))&StrAssign)(TO, FROM, 0, -1);
}
}

#pragma opt_common_subs off
extern "C" {
#pragma push
#pragma force_active on
// reads the settings of the model: how it moves and strikes, and the texture for each person and army. what a file
// leaves out gets a default
#ifdef __MWERKS__
void BattleActorReadParam(Actor8011848C *ACTOR, void *CONFIG) {
    TTexDb *DB;
    char *TEXTURE;
    s32 COUNT;
    s32 i;
    Str KEY;
    Str VALUE;

    DB = new TTexDb(*(const Str *)CONFIG, Str("TEXT"));
    COUNT = TexDbFind(DB, Str("texnum")).i;
    for (i = 0; i < COUNT; i++) {
        TexDbNextRow(DB);
        assign__9(&KEY, TexDbGetName(DB));
        TEXTURE = (char *)TexDbGetValue(DB).w;
        StrAssignChars(&VALUE, (sptr)TEXTURE, strlen(TEXTURE));
        assign__9(&TEXT(StrTreeGetEntry(&ACTOR->TEXTURES, &KEY)->VALUE), VALUE);
    }
    ACTOR->MOVE_SPEED = TexDbFind(DB, Str("\210\332\223\256\221\254\223x")).f;
    ACTOR->REACH = TexDbFind(DB, Str("\212\324\215\207\202\242")).f;
    ACTOR->JUMPS_ATTACK1 = TexDbFind(DB, Str("\203W\203\203\203\223\203v\215U\214\202")).i;
    ACTOR->JUMPS_ATTACK2 = TexDbFind(DB, Str("\203W\203\203\203\223\203v\215U\214\202\202Q")).i;
    ACTOR->JUMPS_CRITICAL = TexDbFind(DB, Str("\203W\203\203\203\223\203v\225K\216E")).i;
    ACTOR->JUMPS_FATAL = TexDbFind(DB, Str("\203W\203\203\203\223\203v\216~\202\337")).i;
    ACTOR->JUMPS_MASTERY = TexDbFind(DB, Str("\203W\203\203\203\223\203v\211\234\213`")).i;
    ACTOR->FLIES = TexDbFind(DB, Str("\224\362\215s\214n")).i;
    ACTOR->FLIES_OFF = TexDbFind(DB, Str("\216~\202\337\224\362\202\321\213\216\202\350")).i != 0;
    ACTOR->RUN_CYCLES = TexDbFind(DB, Str("\221\226\202\350\211\361\220\224")).i;
    ACTOR->KNOCKBACK = TexDbFind(DB, Str("\203_\203\201\201[\203W\214\343\221\336")).f;
    ACTOR->BLEND_TIME = TexDbFind(DB, Str("\225\342\212\324\221\254\223x")).i;
    ACTOR->BLEND_TIME_RUN = TexDbFind(DB, Str("\210\332\223\256\225\342\212\324\221\254\223x")).i;
    ACTOR->BLEND_TIME_STAND = TexDbFind(DB, Str("\221\322\213@\225\342\212\324\221\254\223x")).i;
    ACTOR->LARGE = TexDbFind(DB, Str("\221\345\214^")).i != 0;
    if ((0.0f) == ACTOR->MOVE_SPEED) {
        ACTOR->MOVE_SPEED = (0.600000024f);
    }
    if ((0.0f) == ACTOR->REACH) {
        ACTOR->REACH = (10.0f);
    }
    if (ACTOR->RUN_CYCLES == 0) {
        ACTOR->RUN_CYCLES = 1;
    }
    if ((0.0f) == ACTOR->KNOCKBACK) {
        ACTOR->KNOCKBACK = lbl_80376528->DAMAGE_BACK;
    }
    if (ACTOR->BLEND_TIME == 0) {
        ACTOR->BLEND_TIME = lbl_80376528->BLEND_TIME;
    }
    if (ACTOR->BLEND_TIME_RUN == 0) {
        ACTOR->BLEND_TIME_RUN = lbl_80376528->BLEND_TIME_RUN;
    }
    if (ACTOR->BLEND_TIME_STAND == 0) {
        ACTOR->BLEND_TIME_STAND = lbl_80376528->BLEND_TIME_STAND;
    }
    TexDbDestroy(DB, 1);
}
#else
PORT_C_ENTRY void BattleActorReadParam(Actor8011848C *ACTOR, const StrRaw *CONFIG) {
    TTexDb *DB = new TTexDb(Str(CONFIG->data != NULL ? CONFIG->data : ""), Str("TEXT"));
    const s32 COUNT = port_texdb_value(DB, "texnum").i;
    for (s32 i = 0; i < COUNT; ++i) {
        TexDbNextRow(DB);
        StrRaw KEY;
        TexDbGetName(&KEY, reinterpret_cast<u8 *>(DB));
        const CfgVal VALUE = TexDbGetValue(DB);
        StrRaw *ENTRY = &StrTreeGetEntry(&ACTOR->TEXTURES, &KEY)->VALUE;
        StrAssignChars(ENTRY, (sptr)VALUE.s, strlen(VALUE.s));
        port_str_destroy(&KEY, -1);
    }
    ACTOR->MOVE_SPEED = port_texdb_value(DB, "\210\332\223\256\221\254\223x").f;
    ACTOR->REACH = port_texdb_value(DB, "\212\324\215\207\202\242").f;
    ACTOR->JUMPS_ATTACK1 = port_texdb_value(DB, "\203W\203\203\203\223\203v\215U\214\202").i;
    ACTOR->JUMPS_ATTACK2 = port_texdb_value(DB, "\203W\203\203\203\223\203v\215U\214\202\202Q").i;
    ACTOR->JUMPS_CRITICAL = port_texdb_value(DB, "\203W\203\203\203\223\203v\225K\216E").i;
    ACTOR->JUMPS_FATAL = port_texdb_value(DB, "\203W\203\203\203\223\203v\216~\202\337").i;
    ACTOR->JUMPS_MASTERY = port_texdb_value(DB, "\203W\203\203\203\223\203v\211\234\213`").i;
    ACTOR->FLIES = port_texdb_value(DB, "\224\362\215s\214n").i;
    ACTOR->FLIES_OFF = port_texdb_value(DB, "\216~\202\337\224\362\202\321\213\216\202\350").i != 0;
    ACTOR->RUN_CYCLES = port_texdb_value(DB, "\221\226\202\350\211\361\220\224").i;
    ACTOR->KNOCKBACK = port_texdb_value(DB, "\203_\203\201\201[\203W\214\343\221\336").f;
    ACTOR->BLEND_TIME = port_texdb_value(DB, "\225\342\212\324\221\254\223x").i;
    ACTOR->BLEND_TIME_RUN = port_texdb_value(DB, "\210\332\223\256\225\342\212\324\221\254\223x").i;
    ACTOR->BLEND_TIME_STAND = port_texdb_value(DB, "\221\322\213@\225\342\212\324\221\254\223x").i;
    ACTOR->LARGE = port_texdb_value(DB, "\221\345\214^").i != 0;
    if ((0.0f) == ACTOR->MOVE_SPEED) {
        ACTOR->MOVE_SPEED = (0.600000024f);
    }
    if ((0.0f) == ACTOR->REACH) {
        ACTOR->REACH = (10.0f);
    }
    if (ACTOR->RUN_CYCLES == 0) {
        ACTOR->RUN_CYCLES = 1;
    }
    if ((0.0f) == ACTOR->KNOCKBACK) {
        ACTOR->KNOCKBACK = lbl_80376528->DAMAGE_BACK;
    }
    if (ACTOR->BLEND_TIME == 0) {
        ACTOR->BLEND_TIME = lbl_80376528->BLEND_TIME;
    }
    if (ACTOR->BLEND_TIME_RUN == 0) {
        ACTOR->BLEND_TIME_RUN = lbl_80376528->BLEND_TIME_RUN;
    }
    if (ACTOR->BLEND_TIME_STAND == 0) {
        ACTOR->BLEND_TIME_STAND = lbl_80376528->BLEND_TIME_STAND;
    }
    TexDbDestroy(DB, 1);
}
#endif
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file BattleActorSetHoldLoop */
#pragma push
#pragma force_active on
// while ON the motion runs in a circle between MOTION_KEY_HOLD and MOTION_KEY_HOLD_END, the pose of a caster
PORT_C_ENTRY void BattleActorSetHoldLoop(void *ACTOR, u8 ON) {
    GNode *NODE = BATTLE_ACTOR_BASE((Actor8011848C *)ACTOR)->NODE;

    if (NODE != NULL) {
        if (ON != 0) {
            NODE->flags |= 0x80;
            return;
        }
        NODE->flags &= 0xFFFFFF7F;
    }
}
#pragma pop

/* tu file BattleActorCheckReach */
#pragma push
#pragma cplusplus on

struct Vec__11 {
  f32 x, y, z;
  Vec__11() { x = y = z = (0.0f); }
  Vec__11(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
  Vec__11(const Vec__11 &v) { x = v.x; y = v.y; z = v.z; }
  Vec__11 &operator=(const Vec__11 &v) { x = v.x; y = v.y; z = v.z; return *this; }
};

#ifdef PORT_GAME_SDK
extern "C" f32 PSVECDistance(const Vec__11 *, const Vec__11 *);
#endif

#ifdef __MWERKS__
typedef FighterClass<Vec__11> Fighter__11;

static inline f32 distance_between(Fighter__11 *ACTOR, Fighter__11 *OTHER) {
  Vec__11 P;
  Vec__11 Q;
  Vec__11 FROM = (P = ACTOR->v12(0));
  Vec__11 TO = (Q = OTHER->v12(0));
  return PSVECDistance(&FROM, &TO);
}

#pragma push
#pragma force_active on
// once a blow or a dodge has moved it 8 further away than its reach, it has to run again for its next strike
extern "C" void BattleActorCheckReach(Fighter__11 *ACTOR) {
  Fighter__11 *PARTNER;
  f32 DISTANCE;

  PARTNER = ACTOR->PARTNER;
  if (PARTNER == NULL) {
    DISTANCE = (0.0f);
  } else {
    DISTANCE = distance_between(ACTOR, PARTNER);
  }
  if (DISTANCE >= (8.0f) + ACTOR->REACH) {
    ACTOR->ARRIVED = 0;
  }
}
#pragma pop
#else
// once a blow or a dodge has moved it 8 further away than its reach, it has to run again for its next strike
extern "C" void BattleActorCheckReach(Actor8011848C *ACTOR) {
  f32 DISTANCE = 0.0f;
  if (ACTOR->PARTNER != NULL) {
    const SceneVec3 SELF = ACTOR->v12(0);
    const SceneVec3 OTHER = ACTOR->PARTNER->v12(0);
#ifdef PORT_AURORA
    const Vec FIRST = {SELF.x, SELF.y, SELF.z};
    const Vec SECOND = {OTHER.x, OTHER.y, OTHER.z};
#else
    const Vec__11 FIRST(SELF.x, SELF.y, SELF.z);
    const Vec__11 SECOND(OTHER.x, OTHER.y, OTHER.z);
#endif
    DISTANCE = PSVECDistance(&FIRST, &SECOND);
  }
  if (DISTANCE >= 8.0f + ACTOR->REACH) {
    ACTOR->ARRIVED = 0;
  }
}
#endif
#pragma pop

/* tu file BattleActorHasArrived */
#pragma push
#pragma push
#pragma force_active on
// whether it stands where it can strike. a model without a run always does
PORT_C_ENTRY u8 BattleActorHasArrived(void *ACTOR) {
    return ((Actor8011848C *)ACTOR)->ARRIVED;
}
#pragma pop

// seeds the pool order, the native unit creates these before the literals of BattleActorGetCameraPoint
void tu_seed_8011384C(f32 *P) {
  P[0] = 0.8f;
  P[1] = -1.0f;
}
#pragma pop

/* tu file BattleActorIsReady */
#pragma push
#ifdef __MWERKS__
u32 StrFindChars(void *STRING, const char *NEEDLE, u32 START, u32 LENGTH);
#else
#include "game/strraw.h"
#endif
PORT_C_BEGIN
u8 ActorWidgetIsPlaying(void *ACTOR);
PORT_C_END

static inline s32 str_compare(StrRaw *STRING, const char *WORD) {
  u32 LENGTH = strlen(WORD);
  return StrCompare(STRING, 0, STRING->size, WORD, LENGTH);
}

static inline u32 str_find(StrRaw *STRING, const char *WORD) {
  return StrFindChars(STRING, WORD, 0, strlen(WORD));
}

#pragma opt_common_subs off
#pragma force_active on
// whether it is ready for what comes next: it stands on guard, or its dodge is over
PORT_C_ENTRY u8 BattleActorIsReady(u8 *OBJECT) {
#ifdef __MWERKS__
  if (str_compare(&((Actor8011848C *)OBJECT)->ACTION, WORD_GUARD) == 0 ||
      str_find(&((Actor8011848C *)OBJECT)->ACTION, WORD_GUARD) != (u32)-1 ||
      (str_find(&((Actor8011848C *)OBJECT)->ACTION, WORD_DODGE) != (u32)-1 && ActorWidgetIsPlaying(OBJECT) == 0)) {
    return 1;
  }
  return 0;
#else
  Actor8011848C *ACTOR = reinterpret_cast<Actor8011848C *>(OBJECT);
  const char *GUARD = WORD_GUARD;
  const char *DODGE = WORD_DODGE;
  return StrFindChars(&ACTOR->ACTION, GUARD, 0, strlen(GUARD)) != -1 ||
    (StrFindChars(&ACTOR->ACTION, DODGE, 0, strlen(DODGE)) != -1 && !ActorWidgetIsPlaying(ACTOR));
#endif
}
#pragma pop

/* tu file BattleActorSetColors */
#pragma push
#define STR_INIT(s) \
  (s).cap = 0; \
  (s).size = 0; \
  (s).data = 0; \
  (s).cap = 0;

#ifdef __MWERKS__
void StrAppend(StrRaw *TO, StrRaw *FROM, u32 START, u32 LENGTH);
#else
PORT_C_ENTRY StrRaw *StrAppend(StrRaw *TO, const StrRaw *FROM, u32 START, u32 LENGTH);
#endif
#ifdef __MWERKS__
void __ct__3StrFPCcRC5Alloc(StrRaw *STRING, const char *TEXT, void *ALLOCATOR);
void __dt__3StrFv(StrRaw *STRING, s16 FLAGS);
#define ACTOR_TEXT_INIT(D, S, A) __ct__3StrFPCcRC5Alloc(D, S, A)
#define ACTOR_TAIL_INIT(D, S, A) (*(void (*)(StrRaw *s, const char *t, void *al))&__ct__3StrFPCcRC5Alloc)(D, S, A)
#define ACTOR_TAIL_DESTROY(S) (*(void (*)(StrRaw *, s16))&__dt__3StrFv)(S, -1)
#define ACTOR_SLOT_INIT(D, S, A) (*(void (*)(StrRaw *s, char *str, AllocC *a))&__ct__3StrFPCcRC5Alloc)(D, S, A)
#define ACTOR_SLOT_DESTROY(S) (*(void (*)(StrRaw *, s32))&__dt__3StrFv)(S, -1)
#else
#define ACTOR_TEXT_INIT(D, S, A) __ct__3StrFPCcRC5Alloc(D, S, NULL)
#define ACTOR_TAIL_INIT(D, S, A) ACTOR_TEXT_INIT(D, S, A)
#define ACTOR_TAIL_DESTROY(S) __dt__3StrFv(S, -1)
#define ACTOR_SLOT_INIT(D, S, A) ACTOR_TEXT_INIT(D, S, A)
#define ACTOR_SLOT_DESTROY(S) __dt__3StrFv(S, -1)
#endif
PORT_C_BEGIN
void ActorWidgetSetTextures(void *ACTOR, char *PATH);
PORT_C_END

#ifdef __MWERKS__
static inline void assign__14(StrRaw *TO, void *FROM) { StrAssign(TO, FROM, 0, -1); }
#define TEXTURE_FOR(KEY) (&(*(StrPair800D6218 *(*)(void *, StrRaw *))&StrTreeGetEntry)(&((Actor8011848C *)OBJECT)->TEXTURES, KEY)->VALUE)

#pragma opt_common_subs off
#pragma push
#pragma force_active on
// gives the model its colours: the texture for this MODEL of the class, else for the PERSON, else for the army.
// "(null)" is the one named after the model
void BattleActorSetColors(u8 *OBJECT, u32 ARMY, StrRaw *PERSON, StrRaw *MODEL) {
  StrRaw PATH;
  StrRaw TEXTURE;
  StrRaw ARMY_NAME;
  StrRaw FOLDER;
  StrRaw FOLDER_SLASH;
  StrRaw FILE;
  u8 ALLOCATOR[4];

  STR_INIT(PATH)
  STR_INIT(TEXTURE)
  assign__14(&TEXTURE, TEXTURE_FOR(MODEL));
  if (cmp__5(&TEXTURE, "") == 0) {
    assign__14(&TEXTURE, TEXTURE_FOR(PERSON));
  }
  if (cmp__5(&TEXTURE, "") == 0) {
    ACTOR_TEXT_INIT(&ARMY_NAME, (*(const char *(*)[])&(*(const char *(*)[])&lbl_80299680))[ARMY & 3], ALLOCATOR);
    assign__14(&TEXTURE, TEXTURE_FOR(&ARMY_NAME));
    __dt__3StrFv(&ARMY_NAME, -1);
  }
  if (cmp__5(&TEXTURE, "(null)") == 0) {
    assign__14(&TEXTURE, &((Actor8011848C *)OBJECT)->BASE.MODEL_NAME);
  }
  (*(void (*)(StrRaw *RESULT, const char *LEFT, void *RIGHT))&StrConcatToChars)(&FOLDER, "zu/", &((Actor8011848C *)OBJECT)->BASE.MODEL_NAME);
  (*(void (*)(StrRaw *RESULT, StrRaw *LEFT, const char *RIGHT))&StrConcatChars)(&FOLDER_SLASH, &FOLDER, "/");
  assign__14(&PATH, &FOLDER_SLASH);
  __dt__3StrFv(&FOLDER_SLASH, -1);
  __dt__3StrFv(&FOLDER, -1);
  (*(void (*)(StrRaw *RESULT, StrRaw *LEFT, const char *RIGHT))&StrConcatChars)(&FILE, &TEXTURE, ".tpl");
  StrAppend(&PATH, &FILE, 0, -1);
  __dt__3StrFv(&FILE, -1);
  ActorWidgetSetTextures(OBJECT, StrChars(&PATH));
  __dt__3StrFv(&TEXTURE, -1);
  __dt__3StrFv(&PATH, -1);
}
#undef TEXTURE_FOR
#else
PORT_C_BEGIN
void *StrAppendChars(void *DEST, sptr TEXT, u32 LENGTH);
PORT_C_END

PORT_C_ENTRY void BattleActorSetColors(Actor8011848C *ACTOR, u32 ARMY, const StrRaw *PERSON, const StrRaw *MODEL) {
  StrTree800D6218 *MAP = &ACTOR->TEXTURES;
  const StrRaw *NAME = &StrTreeGetEntry(MAP, MODEL)->VALUE;
  if (NAME->size == 0) {
    NAME = &StrTreeGetEntry(MAP, PERSON)->VALUE;
  }
  if (NAME->size == 0) {
    StrRaw FALLBACK;
    port_str_init(&FALLBACK, static_cast<const char *>(lbl_80299680[ARMY & 3]));
    NAME = &StrTreeGetEntry(MAP, &FALLBACK)->VALUE;
    port_str_destroy(&FALLBACK, -1);
  }
  if (NAME->size == 6 && StrCompare(NAME, 0, 6, "(null)", 6) == 0) {
    NAME = &ACTOR->MODEL_NAME;
  }
  StrRaw PATH;
  port_str_init(&PATH, "zu/");
  StrAppend(&PATH, &ACTOR->MODEL_NAME, 0, (u32)-1);
  StrAppendChars(&PATH, (sptr)"/", 1);
  StrAppend(&PATH, NAME, 0, (u32)-1);
  StrAppendChars(&PATH, (sptr)".tpl", 4);
  ActorWidgetSetTextures(ACTOR, PATH.data);
  port_str_destroy(&PATH, -1);
}
#endif
#pragma pop
#pragma pop

/* tu file BattleActorPlayMotion */
#pragma push
#pragma use_lmw_stmw on

PORT_C_BEGIN
void StrConcat(void *RESULT, void *LEFT, void *RIGHT);
PORT_C_END
#ifdef __MWERKS__
void ActorWidgetStartMotion(void *ACTOR, f32 SPEED, void *MOTION, s32 LOOP, s32 KEEP, u8 BLEND, s32 TICKS);
void StrSubstring(StrRaw *RESULT, StrRaw *SOURCE, u32 START, u32 LENGTH);
#endif

#pragma opt_common_subs off
#pragma force_active on
// plays the motion NAME of its kind of weapon, blended in over TICKS ticks. KEEP leaves its feet where they are. when
// there is a camera animation named like the motion's file, that starts too
void BattleActorPlayMotion(u8 *OBJECT, const char *NAME, s32 TICKS, s32 LOOP, s32 KEEP) {
#ifdef __MWERKS__
  StrRaw MOTION;
  StrRaw NAME_TEXT;
  StrRaw FULL_NAME;
  StrRaw FILE_START;
  StrRaw CAMERA;
  StrRaw CAMERA_TEXT;
  StrRaw FILE;
  u8 ALLOCATOR[4];

  STR_INIT(MOTION)
  StrAssignChars(&((Actor8011848C *)OBJECT)->ACTION, (sptr)NAME, strlen(NAME));
  ACTOR_TEXT_INIT(&NAME_TEXT, NAME, ALLOCATOR);
  StrConcat(&FULL_NAME, &((Actor8011848C *)OBJECT)->MOTION_PREFIX, &NAME_TEXT);
  StrAssign(&MOTION, &FULL_NAME, 0, -1);
  __dt__3StrFv(&FULL_NAME, -1);
  __dt__3StrFv(&NAME_TEXT, -1);
  ActorWidgetStartMotion(OBJECT, (1.0f), StrChars(&MOTION), LOOP, KEEP, ((Actor8011848C *)OBJECT)->BLENDS, TICKS);
  STR_INIT(FILE)
  STR_INIT(CAMERA_TEXT)
  STR_INIT(CAMERA)
  if (((Actor8011848C *)OBJECT)->BASE.RESOURCE == NULL) {
    __dt__3StrFv(&CAMERA, -1);
    __dt__3StrFv(&CAMERA_TEXT, -1);
    __dt__3StrFv(&FILE, -1);
  } else {
    const char *FILE_NAME = (const char *)ModelGetMotionFile(((Actor8011848C *)OBJECT)->BASE.RESOURCE, &((Actor8011848C *)OBJECT)->BASE.MOTION);
    StrAssignChars(&FILE, (sptr)FILE_NAME, strlen(FILE_NAME));
    if (cmp__5(&FILE, "") == 0) {
      __dt__3StrFv(&CAMERA, -1);
      __dt__3StrFv(&CAMERA_TEXT, -1);
      __dt__3StrFv(&FILE, -1);
    } else {
      StrSubstring(&FILE_START, &FILE, 0, 0xB);
      StrAssign(&CAMERA_TEXT, &FILE_START, 0, -1);
      __dt__3StrFv(&FILE_START, -1);
      StrAssign(&CAMERA, &CAMERA_TEXT, 0, -1);
      ((Actor8011848C *)OBJECT)->OWN_CAMERA = LayoutPlayCamera(PORT_CAST(ResIface *, ((Actor8011848C *)OBJECT)->BASE.FAC), &CAMERA, ((Actor8011848C *)OBJECT)->SIDE, ((Actor8011848C *)OBJECT)->MIRROR, ((Actor8011848C *)OBJECT)->MIRROR2);
      __dt__3StrFv(&CAMERA, -1);
      __dt__3StrFv(&CAMERA_TEXT, -1);
      __dt__3StrFv(&FILE, -1);
    }
  }
  __dt__3StrFv(&MOTION, -1);
#else
  Actor8011848C *ACTOR = reinterpret_cast<Actor8011848C *>(OBJECT);
  StrAssignChars(&ACTOR->ACTION, (sptr)NAME, strlen(NAME));
  StrRaw MOTION = {};
  StrAppend(&MOTION, &ACTOR->MOTION_PREFIX, 0, (u32)-1);
  StrAppendChars(&MOTION, (sptr)NAME, strlen(NAME));
#ifdef FEPOR_RUNTIME
  battle_trace("motion", MOTION.data);
#endif
  ActorWidgetStartMotion(reinterpret_cast<Actor800E68A4 *>(ACTOR), MOTION.data, LOOP, KEEP, ACTOR->BLENDS, TICKS, 1.0f);
  port_str_destroy(&MOTION, -1);

  if (ACTOR->RESOURCE != NULL) {
    const char *FILE_NAME = (const char *)ModelGetMotionFile(ACTOR->RESOURCE, &ACTOR->MOTION);
    if (*FILE_NAME != 0) {
      StrRaw FILE;
      StrRaw CAMERA;
      port_str_init(&FILE, FILE_NAME);
      StrSubstring(&CAMERA, &FILE, 0, 0xB);
      ACTOR->OWN_CAMERA = LayoutPlayCamera(ACTOR->FAC, &CAMERA,
        ACTOR->SIDE, ACTOR->MIRROR, ACTOR->MIRROR2);
      port_str_destroy(&CAMERA, -1);
      port_str_destroy(&FILE, -1);
    }
  }
#endif
}
#pragma pop

/* tu file BattleActorPickMotion */
#pragma push
PORT_C_BEGIN
void *StrAppendChars(void *STRING, sptr TEXT, u32 LENGTH);
PORT_C_END
#ifdef __MWERKS__
void *StrCopy(void *STRING, void *SOURCE);
void *ModelGetMotion(void *MODEL, void *MOTION);
#else
#include "game/widget/model_widget.h"
#endif

static inline void assign__16(void *TO, void *FROM) { StrAssign(TO, FROM, 0, -1); }
static inline void append(void *STRING, const char *WORD) { StrAppendChars(STRING, (sptr)WORD, strlen(WORD)); }

#pragma opt_common_subs off
#pragma force_active on
// the motion for WANTED after what it did last: "wanted_last" when the model has it, else just "wanted"
void BattleActorPickMotion(StrRaw *RESULT, u8 *OBJECT, StrRaw *WANTED) {
#ifdef __MWERKS__
  StrRaw ACTION;
  StrRaw MOTION;
  s32 MISSING;

  STR_INIT(ACTION)
  assign__16(&ACTION, WANTED);
  if (cmp__5(&((Actor8011848C *)OBJECT)->LAST_ACTION, "") != 0) {
    append(&ACTION, "_");
    StrAppend(&ACTION, &((Actor8011848C *)OBJECT)->LAST_ACTION, 0, -1);
  }
  StrConcat(&MOTION, &((Actor8011848C *)OBJECT)->MOTION_PREFIX, &ACTION);
  MISSING = ModelGetMotion(((Actor8011848C *)OBJECT)->BASE.RESOURCE, &MOTION) == 0;
  __dt__3StrFv(&MOTION, -1);
  if ((u8)MISSING) {
    assign__16(&ACTION, WANTED);
    ((Actor8011848C *)OBJECT)->BLENDS = 1;
  } else {
    ((Actor8011848C *)OBJECT)->BLENDS = 1;
  }
  StrCopy(RESULT, &ACTION);
  __dt__3StrFv(&ACTION, -1);
#else
  Actor8011848C *ACTOR = reinterpret_cast<Actor8011848C *>(OBJECT);
  StrRaw ACTION = {};
  StrAppend(&ACTION, WANTED, 0, (u32)-1);
  if (ACTOR->LAST_ACTION.size != 0) {
    StrAppendChars(&ACTION, (sptr)"_", 1);
    StrAppend(&ACTION, &ACTOR->LAST_ACTION, 0, (u32)-1);
  }
  StrRaw MOTION = {};
  StrAppend(&MOTION, &ACTOR->MOTION_PREFIX, 0, (u32)-1);
  StrAppend(&MOTION, &ACTION, 0, (u32)-1);
  const bool FOUND = ModelGetMotion(ACTOR->RESOURCE, &MOTION) != NULL;
  *RESULT = {};
  StrAppend(RESULT, FOUND ? &ACTION : WANTED, 0, (u32)-1);
  ACTOR->BLENDS = 1;
  port_str_destroy(&MOTION, -1);
  port_str_destroy(&ACTION, -1);
#endif
}
#pragma pop

/* tu file BattleActorSetReach */
#pragma push
#pragma force_active on
PORT_C_ENTRY void BattleActorSetReach(void *ACTOR, f32 DISTANCE) {
    ((Actor8011848C *)ACTOR)->REACH = DISTANCE;
}
#pragma pop

/* tu file BattleActorGetReach */
#pragma push
#pragma force_active on
PORT_C_ENTRY f32 BattleActorGetReach(void *ACTOR) {
    return ((Actor8011848C *)ACTOR)->REACH;
}
#pragma pop

/* tu file BattleActorsGetDistance */
#pragma push
#pragma cplusplus on

#ifdef PORT_AURORA
struct Vec__19 : Vec {
#else
struct Vec__19 {
  f32 x, y, z;
#endif
  Vec__19() {}
  Vec__19(const Vec__19 &v) { x = v.x; y = v.y; z = v.z; }
};

#pragma force_active on
// how far apart their camera points are
#ifdef __MWERKS__
extern "C" f32 BattleActorsGetDistance(FighterClass<Vec__19> *FIRST, FighterClass<Vec__19> *SECOND) {
  Vec__19 P = FIRST->v13();
  Vec__19 Q = SECOND->v13();
  return (*(f32 (*)(const Vec__19 *, const Vec__19 *))&PSVECDistance)(&P, &Q);
}
#else
extern "C" f32 BattleActorsGetDistance(SceneWidget800DC430 *FIRST, SceneWidget800DC430 *SECOND) {
  const SceneVec3 A = FIRST->v13();
  const SceneVec3 B = SECOND->v13();
#ifdef PORT_AURORA
  const Vec P = {A.x, A.y, A.z};
  const Vec Q = {B.x, B.y, B.z};
#else
  const Vec__11 P(A.x, A.y, A.z);
  const Vec__11 Q(B.x, B.y, B.z);
#endif
  return PSVECDistance(&P, &Q);
}
#endif
#pragma pop

/* tu file BattleActorGetCameraPoint */
#pragma push
// the virtual at 0x38 takes a byte, with a word the vtable load comes after the argument moves
#pragma cplusplus on
struct Vec__20 {
  f32 x, y, z;
  Vec__20() {}
  Vec__20(f32 a, f32 b, f32 c) {
    x = a;
    y = b;
    z = c;
  }
};
#ifdef __MWERKS__
typedef FighterClass<Vec__20> Fighter__20;
extern "C" {
s32 ActorWidgetFindJoint(Fighter__20 *ACTOR, const char *JOINT);
void ActorGetJointPosition(void *NODE, s32 JOINT, Vec__20 *POSITION);
}

#endif
#pragma opt_propagation off
extern "C" {
#pragma push
#pragma force_active on
// the slot for the point a camera looks at, the joint "cam" of the model
#ifdef __MWERKS__
Vec__20 BattleActorGetCameraPoint(Fighter__20 *ACTOR) {
  s32 JOINT = ActorWidgetFindJoint(ACTOR, "cam");
  Vec__20 V;
  f32 Z, Y, X;

  if (JOINT == -1) {
    return ACTOR->v12(0);
  }
  ActorGetJointPosition(ACTOR->NODE, JOINT, &V);
  X = V.x;
  if (X > (-1000.0f) && X < (1000.0f)) {
    Y = V.y;
    Z = V.z;
  } else {
    X = Y = Z = (0.0f);
  }
  return Vec__20(X, Y, Z);
}
#else
Vec__20 BattleActorGetCameraPoint(Actor8011848C *ACTOR) {
  const SceneVec3 VALUE = ACTOR->v13();
  return Vec__20(VALUE.x, VALUE.y, VALUE.z);
}
#endif
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file BattleActorGetStandPoint */
#pragma push
#pragma cplusplus on
#pragma opt_propagation off
extern "C" {
#pragma push
#pragma force_active on
// the slot for the place it stands on, below the joint "root" of the model. FULL and fliers get the height of the joint
// too
#ifdef __MWERKS__
Vec__20 BattleActorGetStandPoint(Fighter__20 *ACTOR, u8 FULL) {
  s32 JOINT = ActorWidgetFindJoint(ACTOR, "root");
  Vec__20 V;
  f32 Z, Y, X;

  ActorGetJointPosition(ACTOR->NODE, JOINT, &V);
  X = V.x;
  if (X > (-1000.0f) && X < (1000.0f)) {
    Y = (0.0f);
    Z = V.z;
  } else {
    X = Y = Z = (0.0f);
  }
  if (ACTOR->FLIES != 0 || FULL) {
    Y = V.y;
  }
  {
    Vec__20 R(X, Y, Z);
    return R;
  }
}
#else
Vec__20 BattleActorGetStandPoint(Actor8011848C *ACTOR, u8 FULL) {
  const SceneVec3 VALUE = ACTOR->v12(FULL);
  return Vec__20(VALUE.x, VALUE.y, VALUE.z);
}
#endif
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file BattleActorCancelHurt */
#pragma push
#pragma force_active on
// takes back the effect of a blow, a skill shows its own
void BattleActorCancelHurt(void *ACTOR) {
    ((Actor8011848C *)ACTOR)->HURT_WAIT = -1;
}
#pragma pop

/* tu file BattleActorFlies */
#pragma push
#pragma force_active on
PORT_C_ENTRY u8 BattleActorFlies(void *ACTOR) {
    return ((Actor8011848C *)ACTOR)->FLIES != 0;
}
#pragma pop

/* tu file BattleActorHoldsPose */
#pragma push
#pragma force_active on
PORT_C_ENTRY u8 BattleActorHoldsPose(void *ACTOR) {
    return ((Actor8011848C *)ACTOR)->HOLDS_POSE;
}
#pragma pop

/* tu file BattleActorDrainArrives */
#pragma push
#pragma force_active on
// whether the hp a spell drains arrive at the caster now
PORT_C_ENTRY u8 BattleActorDrainArrives(ActorAttachment80110B38 *ACTOR) {
  if ((u8)BattleWeaponDrainHasEnded(ACTOR->WEAPON) != 0 && BattleWeaponGetDrainStart(ACTOR->WEAPON) != -1) {
    return 1;
  }
  return 0;
}
#pragma pop

/* tu file BattleActorMagicIsDodged */
#pragma push
#pragma force_active on
// whether the magic, the wave or the breath has come to where the target dodges it
PORT_C_ENTRY s32 BattleActorMagicIsDodged(ActorAttachment80110B38 *ACTOR) {
  return BattleWeaponMagicIsDodged(ACTOR->WEAPON);
}
#pragma pop

/* tu file BattleActorMagicHits */
#pragma push
#pragma force_active on
// the same for the hit
PORT_C_ENTRY s32 BattleActorMagicHits(ActorAttachment80110B38 *ACTOR) {
  return BattleWeaponMagicHits(ACTOR->WEAPON);
}
#pragma pop

/* tu file BattleActorBreathe */
#pragma push
/* tu file BattleActorBreathe */
#pragma push
#pragma cplusplus on

struct Vec_80114240 {
  f32 x, y, z;
  Vec_80114240() { x = y = z = (0.0f); }
};

extern "C" {
#ifdef __MWERKS__
void BattleWeaponStartMagic(void *WEAPON, Vec_80114240 *POSITION, Vec_80114240 *ROTATION, Vec_80114240 *TARGET);
#else
void BattleWeaponStartMagic(Weapon8019B8E4 *WEAPON, const Vec *POSITION, const Vec *ROTATION, Vec *TARGET);
#endif
}

#pragma force_active on
extern "C" {
// breathes at its partner, from the joint "mouth"
#ifdef __MWERKS__
void BattleActorBreathe(FighterClass<Vec_80114240> *ACTOR) {
  Vec_80114240 POSITION;
  Vec_80114240 ROTATION;
  Vec_80114240 TARGET;

  POSITION = (*(Vec_80114240 (*)(void *ACTOR, const char *JOINT))&ActorWidgetGetJointPlace)(ACTOR, "mouth");
  ROTATION = (*(Vec_80114240 (*)(void *ACTOR))&SceneWidgetGetRotation)(ACTOR);
  TARGET = ACTOR->PARTNER->v12(0);
  BattleWeaponStartMagic(ACTOR->WEAPON, &POSITION, &ROTATION, &TARGET);
  BattleWeaponAimEffect(ACTOR->WEAPON);
}
#else
void BattleActorBreathe(u8 *OBJECT) {
  Actor8011848C *ACTOR = reinterpret_cast<Actor8011848C *>(OBJECT);
  const Vec_800E56C8 JOINT = ActorWidgetGetJointPlace(ACTOR, const_cast<char *>("mouth"));
  const Vec POSITION = {JOINT.x, JOINT.y, JOINT.z};
  const Vec ROTATION = {ACTOR->ROTATION.x, ACTOR->ROTATION.y, ACTOR->ROTATION.z};
  const SceneVec3 PARTNER_POSITION = ACTOR->PARTNER->v12(0);
  Vec TARGET = {PARTNER_POSITION.x, PARTNER_POSITION.y, PARTNER_POSITION.z};
  BattleWeaponStartMagic(ACTOR->WEAPON, &POSITION, &ROTATION, &TARGET);
  BattleWeaponAimEffect(ACTOR->WEAPON);
}
#endif
#pragma force_active off
}
#pragma pop
#pragma pop

/* tu file BattleActorReleaseEffect */
#pragma push
#pragma cplusplus on

struct Vec__29 {
  f32 x, y, z;
  Vec__29() {}
  Vec__29(f32 a, f32 b, f32 c) { z = c; y = b; x = a; }
  Vec__29(const Vec__29 &o) : x(o.x), y(o.y), z(o.z) {}
};

extern "C" {
#pragma push
#pragma force_active on
// lets the magic or the wave of its weapon loose. it starts at the actor's feet when FROM_SELF or the style of the
// weapon says so, all other spells come down on the partner
#ifdef __MWERKS__
void BattleActorReleaseEffect(FighterClass<Vec__29> *ACTOR, u8 FROM_SELF) {
#else
void BattleActorReleaseEffect(Actor8011848C *ACTOR, u8 FROM_SELF) {
#endif
  Vec__29 START((0.0f), (0.0f), (0.0f));
  Vec__29 ANGLES((0.0f), (0.0f), (0.0f));
  Vec__29 GOAL((0.0f), (0.0f), (0.0f));

#ifdef __MWERKS__
  if (FROM_SELF || BattleWeaponGetStyle(ACTOR->WEAPON) == WEAPON_STYLE_THROW || BattleWeaponGetStyle(ACTOR->WEAPON) == WEAPON_STYLE_MAGIC) {
    START = ACTOR->v12(0);
    ANGLES = (*(Vec__29 (*)(void *ACTOR))&SceneWidgetGetRotation)(ACTOR);
  } else {
    START = ACTOR->PARTNER->v12(0);
    ANGLES = (*(Vec__29 (*)(void *ACTOR))&SceneWidgetGetRotation)(ACTOR->PARTNER);
  }
  GOAL = ACTOR->PARTNER->v12(0);
  START.y = (0.0f);
  BattleWeaponStartMagic(ACTOR->WEAPON, (Vec_80114240 *)&START, (Vec_80114240 *)&ANGLES, (Vec_80114240 *)&GOAL);

#else
  const SceneVec3 SELF_POS = ACTOR->v12(0);
  const SceneVec3 PARTNER_POS = ACTOR->PARTNER->v12(0);
  const s32 STYLE = BattleWeaponGetStyle(ACTOR->WEAPON);

  if (FROM_SELF || STYLE == WEAPON_STYLE_THROW || STYLE == WEAPON_STYLE_MAGIC) {
    START.x = SELF_POS.x;
    START.z = SELF_POS.z;
    (*(void (*)(Vec__29 *, u8 *))&SceneWidgetGetRotation)(&ANGLES, (u8 *)ACTOR);
  } else {
    START.x = PARTNER_POS.x;
    START.z = PARTNER_POS.z;
    (*(void (*)(Vec__29 *, u8 *))&SceneWidgetGetRotation)(&ANGLES, (u8 *)ACTOR->PARTNER);
  }
  GOAL.x = PARTNER_POS.x;
  GOAL.y = PARTNER_POS.y;
  GOAL.z = PARTNER_POS.z;
  const Vec POSITION = {START.x, START.y, START.z};
  const Vec ROTATION = {ANGLES.x, ANGLES.y, ANGLES.z};
  Vec TARGET = {GOAL.x, GOAL.y, GOAL.z};
  BattleWeaponStartMagic(ACTOR->WEAPON, &POSITION, &ROTATION, &TARGET);
#endif
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file BattleActorShoot */
#pragma push
#pragma cplusplus on
extern "C" {
typedef struct { f32 X, Y, Z; } Vec__30;
}
#ifdef __MWERKS__
extern "C" {
void BattleWeaponThrow(void *WEAPON, Vec__30 *TARGET, s32 STRIKE);
}
#endif

extern "C" {
#pragma push
#pragma force_active on
// throws its weapon at its partner, or shoots the arrow. the snipers' models (their names start with s) shoot in
// another way for a mastery, so the arrow gets the kind of the strike
#ifdef __MWERKS__
void BattleActorShoot(FighterClass<Vec__30> *ACTOR) {
  Vec__30 TARGET;
  TARGET.X = (20.0f);
  TARGET.Y = 0.0f;
  TARGET.Z = 0.0f;
  if (ACTOR->PARTNER != NULL) {
    TARGET = ACTOR->PARTNER->v12(1);
  }
  if (BattleWeaponGetType(ACTOR->WEAPON) == WEAPON_TYPE_BOW && ACTOR->ARROW != NULL) {
    if (*(char *)StrGetChar(&ACTOR->MODEL_NAME, 0) == 's') {
      BattleWeaponThrow(ACTOR->ARROW, &TARGET, ACTOR->STRIKE);
    } else {
      BattleWeaponThrow(ACTOR->ARROW, &TARGET, 0);
    }
  } else {
    BattleWeaponThrow(ACTOR->WEAPON, &TARGET, 0);
  }
}
#else
void BattleActorShoot(Actor8011848C *ACTOR) {
  SceneVec3 TARGET = ACTOR->PARTNER != NULL ? ACTOR->PARTNER->v12(1) : SceneVec3{20.0f, 0.0f, 0.0f};
  if (ACTOR->WEAPON != NULL && ACTOR->WEAPON->TYPE == WEAPON_TYPE_BOW && ACTOR->ARROW != NULL) {
    const bool SNIPER = ACTOR->MODEL_NAME.data != NULL && *ACTOR->MODEL_NAME.data == 's';
    BattleWeaponThrow(ACTOR->ARROW, &TARGET, SNIPER ? ACTOR->STRIKE : 0);
  } else if (ACTOR->WEAPON != NULL) {
    BattleWeaponThrow(ACTOR->WEAPON, &TARGET, 0);
  }
}
#endif
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file BattleActorThrow */
#pragma push
static inline void assignC(void *STRING, const char *WORD) { StrAssignChars(STRING, (sptr)WORD, strlen(WORD)); }

#pragma opt_common_subs off
#pragma force_active on
// throws its weapon, a javelin or a hand axe. STRIKE is one of the first four of BattleMotion. a model without a throw
// for a mastery uses the plain one
PORT_C_ENTRY void BattleActorThrow(u8 *OBJECT, s32 STRIKE) {
  StrRaw ACTION;
  StrRaw THROWN;
  StrRaw MOTION;
  StrRaw FULL_NAME;
  StrRaw NAME_TEXT;
  u8 ALLOCATOR[4];
  u8 FOUND;

  STR_INIT(ACTION)
  STR_INIT(THROWN)
  assignC(&((Actor8011848C *)OBJECT)->NEXT_ACTION, "");
  ((Actor8011848C *)OBJECT)->STRIKE = STRIKE;
  switch (STRIKE) {
  case MOTION_ATTACK:
    assignC(&ACTION, WORD_THROW);
    break;
  case MOTION_CRITICAL:
    assignC(&ACTION, WORD_CRITICAL WORD_THROW);
    break;
  case MOTION_FATAL_CRITICAL:
    assignC(&ACTION, WORD_CRITICAL WORD_THROW);
    break;
  case MOTION_MASTERY:
    assignC(&ACTION, WORD_MASTERY WORD_THROW);
    break;
  }
  if (cmp__5(&ACTION, WORD_MASTERY WORD_THROW) == 0) {
    ACTOR_TEXT_INIT(&NAME_TEXT, StrChars(&ACTION), ALLOCATOR);
    StrConcat(&FULL_NAME, &((Actor8011848C *)OBJECT)->MOTION_PREFIX, &NAME_TEXT);
#ifdef __MWERKS__
    FOUND = ModelGetMotion(((Actor8011848C *)OBJECT)->BASE.RESOURCE, &FULL_NAME) != 0;
#else
    FOUND = ModelGetMotion(static_cast<Widget800DE674 *>(((Actor8011848C *)OBJECT)->RESOURCE), (const StrRaw *)&FULL_NAME) != 0;
#endif
    __dt__3StrFv(&FULL_NAME, -1);
    __dt__3StrFv(&NAME_TEXT, -1);
    if (!FOUND) assignC(&ACTION, WORD_THROW);
  }
  assign__16(&THROWN, &ACTION);
  (*(void (*)(StrRaw *RESULT, void *OBJECT, StrRaw *WANTED))&BattleActorPickMotion)(&MOTION, OBJECT, &ACTION);
  assign__16(&ACTION, &MOTION);
  __dt__3StrFv(&MOTION, -1);
  assignC(&((Actor8011848C *)OBJECT)->NEXT_ACTION, WORD_GUARD);
  BattleActorPlayMotion(OBJECT, StrChars(&ACTION), ((Actor8011848C *)OBJECT)->BLEND_TIME, 0, 1);
  assign__16(&((Actor8011848C *)OBJECT)->LAST_ACTION, &THROWN);
  ((Actor8011848C *)OBJECT)->WEAPON->LANDED = 0;
  ((Actor8011848C *)OBJECT)->ARRIVED = 1;
  __dt__3StrFv(&THROWN, -1);
  __dt__3StrFv(&ACTION, -1);
}
#pragma pop

/* tu file BattleActorIsFading */
#pragma push
#pragma force_active on
// whether it is still fading
PORT_C_ENTRY u8 BattleActorIsFading(void *ACTOR) {
    return (u8)((0.0f) != BATTLE_ACTOR_BASE((Actor8011848C *)ACTOR)->FADE_STEP);
}
#pragma pop

/* tu file BattleActorFadeOut */
#pragma push
#pragma cplusplus on

struct Vec__33 {
  f32 x, y, z;
  Vec__33() {}
  Vec__33(const Vec__33 &o) : x(o.x), y(o.y), z(o.z) {}
};

extern "C" {
void ActorWidgetFade(void *ACTOR, f32 STEP);
void ActorWidgetFlash(void *ACTOR, s32 SHADE, s32 TICKS, f32 STEP);

#pragma push
#pragma force_active on
// the dead one turns white and fades away with its weapon, in 50 ticks
#ifdef __MWERKS__
void BattleActorFadeOut(FighterClass<Vec__33> *ACTOR) {
  Vec__33 POSITION = ACTOR->v12(0);
  ActorWidgetFade(ACTOR, (-0.0199999996f));
  if (ACTOR->WEAPON != NULL) {
    ActorWidgetFade(ACTOR->WEAPON, (-0.0199999996f));
  }
  ActorWidgetFlash(ACTOR, 0x80, 0x270F, (2.0f));
  if (ACTOR->WEAPON != NULL) {
    ActorWidgetFlash(ACTOR->WEAPON, 0x80, 0x270F, (2.0f));
  }
  SFXPlayAt("SFX_BTL_FADE_DIE_AWAY1", 0x64, POSITION.x, POSITION.y, POSITION.z);
}
#else
void BattleActorFadeOut(Actor8011848C *ACTOR) {
  const SceneVec3 POSITION = ACTOR->v12(0);
  ActorWidgetFade(ACTOR, -0.0199999996f);
  if (ACTOR->WEAPON != NULL) ActorWidgetFade(ACTOR->WEAPON, -0.0199999996f);
  ActorWidgetFlash(ACTOR, 0x80, 0x270F, 2.0f);
  if (ACTOR->WEAPON != NULL) ActorWidgetFlash(ACTOR->WEAPON, 0x80, 0x270F, 2.0f);
  SFXPlayAt("SFX_BTL_FADE_DIE_AWAY1", 0x64, POSITION.x, POSITION.y, POSITION.z);
}
#endif
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file BattleActorDie */
#pragma push
#pragma opt_common_subs off

#include "game/strraw.h"

static inline void str_assign(StrRaw *STRING, const char *WORD) {
  StrAssignChars(STRING, (sptr)WORD, strlen(WORD));
}

#pragma force_active on
// falls. it takes twice as long as usual to go over into this motion and nothing follows it
PORT_C_ENTRY void BattleActorDie(Actor8011848C *ACTOR) {
  ACTOR->BLENDS = 1;
  BattleActorPlayMotion((u8 *)ACTOR, WORD_DEATH, ACTOR->BLEND_TIME * 2, 0, 1);
  str_assign(&ACTOR->LAST_ACTION, "");
  str_assign(&ACTOR->NEXT_ACTION, "");
  ACTOR->ARRIVED = 1;
  ACTOR->DEAD = 1;
}
#pragma pop

/* tu file BattleActorDodge */
#pragma push
#pragma push
#pragma cplusplus on
#include "game/alloc.h"
#ifdef __MWERKS__
struct Vec__35 {
  f32 x, y, z;
  Vec__35() {}
  Vec__35(f32 A, f32 B, f32 C) { z = C; y = B; x = A; }
  void set(f32 A, f32 B, f32 C) { y = B; z = C; x = A; }
};
struct V3 : Vec__35 {
  V3(f32 A, f32 B, f32 C) { z = C; y = B; x = A; }
  V3(const V3 &SOURCE) { x = SOURCE.x; y = SOURCE.y; z = SOURCE.z; }
  ~V3() {}
  V3 &operator=(const Vec__35 &SOURCE) { x = SOURCE.x; y = SOURCE.y; z = SOURCE.z; return *this; }
};
typedef FighterClass<Vec__35> Fighter__35;

static inline s32 cmp__35(const Str &VALUE, const char *WORD) {
  u32 LENGTH = strlen(WORD);
  return StrCompare((void *)&VALUE, 0, VALUE.a, WORD, LENGTH);
}
static inline void set_text__35(Str &VALUE, const char *WORD) {
  StrAssignChars(&VALUE, (sptr)WORD, strlen(WORD));
}
static inline f32 distance(Fighter__35 *ACTOR, Fighter__35 *OTHER) {
  if (OTHER == NULL) return (0.0f);
  V3 A((0.0f), (0.0f), (0.0f));
  V3 B((0.0f), (0.0f), (0.0f));
  A = ACTOR->v12(0);
  V3 COPY_A(A);
  B = OTHER->v12(0);
  V3 COPY_B(B);
  return (*(f32 (*)(const Vec__35 *, const Vec__35 *))&PSVECDistance)(&COPY_A, &COPY_B);
}
// SCALE times its reach away from its partner
static inline void place_away(Fighter__35 *ACTOR, f32 SCALE, f32 &X, f32 &Y, f32 &Z) {
  Vec__35 PLACE;
  Vec__35 BACK;
  const Vec__35 &FEET = ACTOR->v12(0);
  f32 FEET_X = FEET.x;
  const Vec__35 &OTHER = ACTOR->PARTNER->v12(0);
  PLACE.set(OTHER.x - (FEET_X - ACTOR->POSITION.x), (0.0f), (0.0f));
  BACK.set(-ACTOR->DIRECTION.x, (0.0f), (0.0f));
  (*(void (*)(const Vec__35 *, Vec__35 *, f32))&PSVECScale)(&BACK, &BACK, ACTOR->REACH * SCALE);
  (*(void (*)(const Vec__35 *, const Vec__35 *, Vec__35 *))&PSVECAdd)(&PLACE, &BACK, &PLACE);
  Y = (0.0f);
  X = PLACE.x;
  Z = Y;
}

static inline void take_weapon__35(Fighter__35 *ACTOR) {
  if (ACTOR->WEAPON != NULL) {
    s32 TYPE = BattleWeaponGetType(ACTOR->WEAPON);
    WidgetShow(ACTOR->WEAPON);
    if (TYPE == WEAPON_TYPE_BOW) ActorWidgetAttach(ACTOR->WEAPON, ACTOR, "l_hand");
    else ActorWidgetAttach(ACTOR->WEAPON, ACTOR, "r_hand");
    (*(Str *(*)(void *, const Str &, u32, u32))&StrAssign)(&ACTOR->MOTION_PREFIX, StrConcatToChars(BattleWeaponGetMotionName(ACTOR->WEAPON), Str("_")), 0, -1);
  }
  if (ModelGetLastFrame(ACTOR->RESOURCE, StrConcatChars(TEXT(ACTOR->MOTION_PREFIX), WORD_RUN)) == 0) ACTOR->ARRIVED = 1;
}

static inline bool has_motion(Fighter__35 *ACTOR, const char *WORD) {
  return (*(void *(*)(void *, const Str &))&ModelGetMotion)(ACTOR->RESOURCE, (*(Str (*)(const Str &, const Str &))&StrConcat)(TEXT(ACTOR->MOTION_PREFIX), Str(WORD))) != NULL;
}

#pragma opt_common_subs off
#pragma opt_lifetimes off
#pragma push
#pragma force_active on
// dodges, with a step back when its partner stands close. when another blow FOLLOWS and the model has a motion for a
// second dodge, it does not go back on guard in between
extern "C" void BattleActorDodge(Fighter__35 *ACTOR, s32 FOLLOWS) {
  Str MOTION;
  const Vec__35 &POSITION = ACTOR->v12(0);
  f32 PX = POSITION.x;
  f32 PY = POSITION.y;
  f32 PZ = POSITION.z;
  set_text__35(TEXT(ACTOR->NEXT_ACTION), "");
  take_weapon__35(ACTOR);
  (*(Str *(*)(void *, const Str &, u32, u32))&StrAssign)(&MOTION, (*(Str (*)(Fighter__35 *ACTOR, const Str &WANTED))&BattleActorPickMotion)(ACTOR, Str(WORD_DODGE)), 0, -1);
  if (FOLLOWS == 0 || has_motion(ACTOR, WORD_DODGE "_" WORD_DODGE) == 0) {
    set_text__35(TEXT(ACTOR->NEXT_ACTION), WORD_GUARD);
  }
  BattleActorPlayMotion((u8 *)ACTOR, StrChars(&MOTION), ACTOR->BLEND_TIME, 0, 1);
  if (cmp__35(MOTION, WORD_DODGE "_" WORD_DODGE) == 0) set_text__35(TEXT(ACTOR->LAST_ACTION), "");
  else set_text__35(TEXT(ACTOR->LAST_ACTION), WORD_DODGE);
  V3 TARGET((0.0f), (0.0f), (0.0f));
  f32 DISTANCE = distance(ACTOR, ACTOR->PARTNER);
  f32 SCALE = lbl_80376528->AVOID_SCALE;
  if (DISTANCE < ACTOR->REACH * SCALE) {
    f32 X, Y, Z;
    if (ACTOR->PARTNER == NULL) {
      X = ACTOR->POSITION.x;
      Y = (0.0f);
      Z = ACTOR->POSITION.z;
    } else {
      place_away(ACTOR, SCALE, X, Y, Z);
    }
    TARGET.x = X;
    TARGET.y = Y;
    TARGET.z = Z;
    ACTOR->v14(TARGET, lbl_80376528->AVOID_SPEED, (0.0f));
  }
  ACTOR->NEXT_ATTACK = 0;
  SFXPlayAt("SFX_BTL_MISS1", 100, PX, PY, PZ);
  ACTOR->ARRIVED = 1;
}
#else
static inline u8 TAIL_EXISTS(Actor8011848C *ACTOR, const char *ACTION);

#pragma push
#pragma force_active on
// dodges, with a step back when its partner stands close. when another blow FOLLOWS and the model has a motion for a
// second dodge, it does not go back on guard in between
extern "C" void BattleActorDodge(Actor8011848C *ACTOR, s32 FOLLOWS) {
  const SceneVec3 POSITION = ACTOR->v12(0);
  u8 *OBJECT = reinterpret_cast<u8 *>(ACTOR);
  const char *DODGE = WORD_DODGE;
  const char *SECOND_DODGE = WORD_DODGE "_" WORD_DODGE;
  const char *GUARD = WORD_GUARD;
  StrAssignChars(&ACTOR->NEXT_ACTION, (sptr)"", 0);
  BattleActorTakeWeapon(OBJECT, NULL);

  StrRaw ACTION;
  StrRaw MOTION;
  port_str_init(&ACTION, DODGE);
  BattleActorPickMotion(&MOTION, OBJECT, &ACTION);
  if (FOLLOWS == 0 || !TAIL_EXISTS(ACTOR, SECOND_DODGE)) {
    StrAssignChars(&ACTOR->NEXT_ACTION, (sptr)GUARD, strlen(GUARD));
  }
  BattleActorPlayMotion(OBJECT, StrChars(&MOTION), ACTOR->BLEND_TIME, 0, 1);
  const char *LAST = StrCompare(&MOTION, 0, MOTION.size, SECOND_DODGE, strlen(SECOND_DODGE)) == 0 ? "" : DODGE;
  StrAssignChars(&ACTOR->LAST_ACTION, (sptr)LAST, strlen(LAST));
  port_str_destroy(&MOTION, -1);
  port_str_destroy(&ACTION, -1);

  Actor8011848C *PARTNER = ACTOR->PARTNER;
  f32 DISTANCE = 0.0f;
  if (PARTNER != NULL) {
    const SceneVec3 HERE = ACTOR->v12(0);
    const SceneVec3 THERE = PARTNER->v12(0);
#ifdef PORT_AURORA
    const Vec FROM = {HERE.x, HERE.y, HERE.z};
    const Vec TO = {THERE.x, THERE.y, THERE.z};
#else
    const Vec__11 FROM(HERE.x, HERE.y, HERE.z);
    const Vec__11 TO(THERE.x, THERE.y, THERE.z);
#endif
    DISTANCE = PSVECDistance(&FROM, &TO);
  }
  const f32 RANGE = ACTOR->REACH * lbl_80376528->AVOID_SCALE;
  if (DISTANCE < RANGE) {
    SceneVec3 TARGET = {ACTOR->POSITION.x, 0.0f, ACTOR->POSITION.z};
    if (PARTNER != NULL) {
      const f32 OFFSET = ACTOR->v12(0).x - ACTOR->POSITION.x;
      TARGET.x = PARTNER->v12(0).x - OFFSET - ACTOR->DIRECTION.x * RANGE;
      TARGET.z = 0.0f;
    }
    ACTOR->v14(&TARGET, lbl_80376528->AVOID_SPEED, 0.0f);
  }
  ACTOR->NEXT_ATTACK = 0;
  SFXPlayAt("SFX_BTL_MISS1", 100, POSITION.x, POSITION.y, POSITION.z);
  ACTOR->ARRIVED = 1;
}
#endif
#pragma pop
#pragma pop
#pragma pop

/* tu file BattleActorShowMiss */
#pragma push
#pragma cplusplus on

// see BattleActorFootEffect, for V3 here
struct Str;

static inline const char *miss_words(void) {
  switch (SYSTEM_RECORD.lang) {
  case LANGUAGE_GERMAN: return "EID_MISS_GR";
  case LANGUAGE_FRENCH: return "EID_MISS_FR";
  case LANGUAGE_SPANISH: return "EID_MISS_SP";
  case LANGUAGE_ITALIAN: return "EID_MISS_IT";
  default: return "EID_MISS";
  }
}

#pragma force_active on
// the word "miss" over its head
#ifdef __MWERKS__
extern "C" void BattleActorShowMiss(Fighter *ACTOR) {
  Vec PLACE((0.0f), (0.0f), (0.0f));
  PLACE = ACTOR->v12(0);
  PLACE.y = (6.0f) + ACTOR->POSITION.y;
  LAYOUT_OF(ACTOR)->v5(new Unit(LAYOUT_OF(ACTOR), Str("eff"), Str(miss_words()), PLACE, SceneWidgetGetRotation(ACTOR)));
}
#else
// an effect at POSITION, turned the way the actor stands
static void battle_popup(Actor8011848C *ACTOR, const Str &NAME, const SceneVec3 &POSITION) {
  ResIface *LAYOUT = ACTOR->RES;
  const Vec ROTATION = {ACTOR->ROTATION.x, ACTOR->ROTATION.y, ACTOR->ROTATION.z};
  const Vec POS = {POSITION.x, POSITION.y, POSITION.z};
  LAYOUT->v5(new EffectUnit8015295C(LAYOUT, Str("eff"), NAME, POS, ROTATION));
}

extern "C" void BattleActorShowMiss(Actor8011848C *ACTOR) {
  SceneVec3 POSITION = ACTOR->v12(0);
  POSITION.y = 6.0f + ACTOR->POSITION.y;
  battle_popup(ACTOR, Str(miss_words()), POSITION);
}
#endif
#pragma pop

/* tu file BattleActorShowNoDamage */
#pragma push
#pragma cplusplus on

static inline const char *no_damage_words(void) {
  switch (SYSTEM_RECORD.lang) {
  case LANGUAGE_GERMAN: return "EID_NODAMAGE_GR";
  case LANGUAGE_FRENCH: return "EID_NODAMAGE_FR";
  case LANGUAGE_SPANISH: return "EID_NODAMAGE_SP";
  case LANGUAGE_ITALIAN: return "EID_NODAMAGE_IT";
  default: return "EID_NODAMAGE";
  }
}

#pragma force_active on
// a blow without damage: the words over its head, a spark and a short rumble
#ifdef __MWERKS__
extern "C" void BattleActorShowNoDamage(Fighter *ACTOR) {
  Vec PLACE((0.0f), (0.0f), (0.0f));
  PLACE = ACTOR->v12(0);
  PLACE.y = (6.0f) + ACTOR->POSITION.y;
  ACTOR->NEXT_ATTACK = 0;
  LAYOUT_OF(ACTOR)->v5(new Unit(LAYOUT_OF(ACTOR), Str("eff"), Str(no_damage_words()), PLACE, SceneWidgetGetRotation(ACTOR)));
  LAYOUT_OF(ACTOR)->v5(new Unit(LAYOUT_OF(ACTOR), Str("eff"), Str("EID_K_SPARK_ND"), PLACE, SceneWidgetGetRotation(ACTOR)));
  SFXPlayAt("SFX_BTL_NO_DAMAGE1", 100, PLACE.x, PLACE.y, PLACE.z);
  PadRumble(PLAYER_PAD, 4);
  ACTOR->ARRIVED = 1;
}
#else
extern "C" void BattleActorShowNoDamage(Actor8011848C *ACTOR) {
  SceneVec3 POSITION = ACTOR->v12(0);
  POSITION.y = 6.0f + ACTOR->POSITION.y;
  ACTOR->NEXT_ATTACK = 0;
  battle_popup(ACTOR, Str(no_damage_words()), POSITION);
  battle_popup(ACTOR, Str("EID_K_SPARK_ND"), POSITION);
  SFXPlayAt("SFX_BTL_NO_DAMAGE1", 100, POSITION.x, POSITION.y, POSITION.z);
  PadRumble(PLAYER_PAD, 4);
  ACTOR->ARRIVED = 1;
}
#endif
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_80299680[4] = {(void *)"\216\251\214R", (void *)"\223G\214R", (void *)"\222\206\227\247", (void *)"\226\241\225\373"};
#pragma pop

/* tu file BattleActorDamage */
/* tu file BattleActorAttack */
#pragma push
PORT_C_BEGIN
#include "game/widget/scene_widget_slots.h"

PORT_C_ENTRY void SceneWidgetSetPosition(void *SCENE, f32 X, f32 Y, f32 Z);
PORT_C_ENTRY void SceneWidgetSetPositionVector(void *SCENE, void *POSITION);
PORT_C_ENTRY void SceneWidgetSetRotation(void *SCENE, f32 X, f32 Y, f32 Z);
PORT_C_ENTRY void SceneWidgetSetDirection(void *SCENE, f32 X, f32 Y, f32 Z);
PORT_C_ENTRY void SceneWidgetSetScale(void *SCENE, f32 X, f32 Y, f32 Z);

PORT_C_ENTRY s32 SceneWidgetIsMoving(SceneWidget800DC430 *SCENE);
s32 SceneWidgetGetMoveTicks(void *SCENE);
PORT_C_END
/* tu file BattleActorDamage */
#pragma push
#pragma force_active on
#ifdef __MWERKS__
PORT_SECTION(".data") void * lbl_80299690[21] = {(void *)0x00000000, (void *)0x00000000, (void *)&BattleActorUpdate, (void *)&ActorWidgetPlace, (void *)&ActorWidgetPlaceHeld, (void *)&BattleActorDraw, (void *)&BattleActorDestroy, (void *)&WidgetDrawIfShown, (void *)&SceneWidgetMoveOn, (void *)&SceneWidgetSetPosition, (void *)&SceneWidgetSetPositionVector, (void *)&SceneWidgetSetRotation, (void *)&SceneWidgetSetDirection, (void *)&SceneWidgetSetScale, (void *)&BattleActorGetStandPoint, (void *)&BattleActorGetCameraPoint, (void *)&BattleActorMoveTo, (void *)&SceneWidgetMoveInTicks, (void *)&SceneWidgetIsMoving, (void *)&SceneWidgetGetMoveTicks, (void *)&ActorWidgetAdvance};
#endif
#pragma pop

#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

#ifdef PORT_AURORA
struct Vec__38 : Vec {
#else
struct Vec__38 {
  f32 x, y, z;
#endif
  Vec__38() {}
  Vec__38(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
};

#ifdef __MWERKS__
extern "C" {
void *LayoutFindLayer(void *LAYOUT, const Str &NAME);
}
#else
#include "game/widget/layer_functions.h"
#endif

#pragma opt_common_subs off
#ifdef __MWERKS__
typedef FighterClass<Vec__38> Fighter__38;
typedef void (*FLASH_CALL)(void *ACTOR, s32 SHADE, f32 STEP, s32 TICKS);
#endif

static inline void assign__38(Str *STRING, const char *WORD) {
  StrAssignChars(STRING, (sptr)WORD, strlen(WORD));
}

#ifdef __MWERKS__
static inline void take_weapon__38(Fighter__38 *ACTOR) {
  s32 TYPE;

  if (ACTOR->WEAPON) {
    TYPE = BattleWeaponGetType(ACTOR->WEAPON);
    WidgetShow(ACTOR->WEAPON);
    if (TYPE == WEAPON_TYPE_BOW) {
      ActorWidgetAttach(ACTOR->WEAPON, ACTOR, "l_hand");
    } else {
      ActorWidgetAttach(ACTOR->WEAPON, ACTOR, "r_hand");
    }
    (*(Str *(*)(void *, const Str &, u32, u32))&StrAssign)(&ACTOR->MOTION_PREFIX, StrConcatToChars(BattleWeaponGetMotionName(ACTOR->WEAPON), Str("_")), 0, -1);
  }
  if (ModelGetLastFrame(ACTOR->RESOURCE, StrConcatChars(TEXT(ACTOR->MOTION_PREFIX), WORD_RUN)) == 0) {
    ACTOR->ARRIVED = 1;
  }
}

// KNOCKBACK away from where it stands
static inline Vec__38 knocked_back(Fighter__38 *ACTOR) {
  f32 DISTANCE = ACTOR->KNOCKBACK;
  Vec__38 FEET = ACTOR->v12(0);
  Vec__38 PARTNER = ACTOR->PARTNER->v12(0);
  Vec__38 FROM(FEET.x, (0.0f), (0.0f));
  Vec__38 TO;
  Vec__38 BACK(-ACTOR->DIRECTION.x, (0.0f), (0.0f));
  (*(void (*)(Vec__38 *, Vec__38 *))&PSVECNormalize)(&BACK, &BACK);
  (*(void (*)(Vec__38 *, Vec__38 *, f32))&PSVECScale)(&BACK, &BACK, DISTANCE);
  (*(void (*)(Vec__38 *, Vec__38 *, Vec__38 *))&PSVECAdd)(&FROM, &BACK, &TO);
  return Vec__38(TO.x, (0.0f), (0.0f));
}
#endif

#pragma force_active on
// takes a blow: the motion, a step back, the sound for the weapon that hit it, the effect some ticks later (none with
// NO_EFFECT, a spell has its own) and a rumble. BLOW is one of the first four of BattleMotion or MOTION_NONE. the
// harder ones shake the plates too
#ifdef __MWERKS__
extern "C" void BattleActorDamage(Fighter__38 *ACTOR, s32 BLOW, u8 NO_EFFECT, u8 KILLS) {
  Str MOTION;
  Vec__38 TARGET;
  Vec__38 POSITION = ACTOR->v12(0);

  take_weapon__38(ACTOR);
  if (!NO_EFFECT) {
    ACTOR->HURT_WAIT = lbl_80376528->DAMAGE_EFFECT_WAIT;
    ACTOR->HURT_BY = BLOW;
  }
  (*(Str *(*)(void *, const Str &, u32, u32))&StrAssign)(&MOTION, (*(Str (*)(void *ACTOR, const Str &WANTED))&BattleActorPickMotion)(ACTOR, Str(WORD_DAMAGE)), 0, -1);
  assign__38(&TEXT(ACTOR->NEXT_ACTION), WORD_GUARD);
  BattleActorPlayMotion((u8 *)ACTOR, StrChars(&MOTION), ACTOR->BLEND_TIME, 0, 1);
  assign__38(&TEXT(ACTOR->LAST_ACTION), WORD_DAMAGE);
  TARGET.x = TARGET.y = TARGET.z = (0.0f);
  {
    Vec__38 PLACE = knocked_back(ACTOR);
    TARGET.y = (0.0f);
    TARGET.x = PLACE.x;
    TARGET.z = (0.0f);
  }
  ACTOR->v14(TARGET, lbl_80376528->DAMAGE_BACK_SPEED, (0.0f));
  ACTOR->NEXT_ATTACK = 0;
  ((FLASH_CALL)ActorWidgetFlash)(ACTOR, lbl_80376528->DAMAGE_FLASH_COLOR, lbl_80376528->DAMAGE_FLASH_SPEED, lbl_80376528->DAMAGE_FLASH_TIME);
  switch (ACTOR->PARTNER->STRIKE) {
  case MOTION_MASTERY:
    SFXPlayAt("SFX_BTL_DAMAGE_SPECIAL2", 100, POSITION.x, POSITION.y, POSITION.z);
  case MOTION_FATAL_CRITICAL:
    SFXPlayAt("SFX_BTL_DAMAGE_FINISH1", 100, POSITION.x, POSITION.y, POSITION.z);
    SFXPlayAt("SFX_BTL_DAMAGE_SPECIAL1", 100, POSITION.x, POSITION.y, POSITION.z);
    break;
  case MOTION_CRITICAL:
    SFXPlayAt("SFX_BTL_DAMAGE_SPECIAL1", 100, POSITION.x, POSITION.y, POSITION.z);
  default:
    if (KILLS) {
      SFXPlayAt("SFX_BTL_DAMAGE_FINISH1", 100, POSITION.x, POSITION.y, POSITION.z);
    } else {
      // the first and the second attack motion strike from above and from below
      switch (ACTOR->PARTNER->WEAPON ? BattleWeaponGetType(ACTOR->PARTNER->WEAPON) : 0) {
      case WEAPON_TYPE_SWORD:
      case WEAPON_TYPE_AXE:
      case WEAPON_TYPE_KNIFE:
      case WEAPON_TYPE_HAND_AXE:
      case WEAPON_TYPE_CLAW:
        if (ACTOR->PARTNER->NEXT_ATTACK == 0) {
          SFXPlayAt("SFX_BTL_DAMAGE_DOWN1", 100, POSITION.x, POSITION.y, POSITION.z);
        } else {
          SFXPlayAt("SFX_BTL_DAMAGE_UP1", 100, POSITION.x, POSITION.y, POSITION.z);
        }
        break;
      case WEAPON_TYPE_LANCE:
      case WEAPON_TYPE_BOW:
      case WEAPON_TYPE_JAVELIN:
        SFXPlayAt("SFX_BTL_DAMAGE_THRUST1", 100, POSITION.x, POSITION.y, POSITION.z);
        break;
      case WEAPON_TYPE_MAGIC:
      case WEAPON_TYPE_MAGIC_SWORD:
      case WEAPON_TYPE_BREATH:
        SFXPlayAt("SFX_BTL_DAMAGE_DOWN1", 100, POSITION.x, POSITION.y, POSITION.z);
        break;
      default:
        SFXPlayAt("SFX_BTL_DAMAGE_DOWN1", 100, POSITION.x, POSITION.y, POSITION.z);
        break;
      }
    }
    break;
  }
  if (BLOW == MOTION_CRITICAL) {
    LayerShake(LayoutFindLayer(ACTOR->FAC, Str("Window")), 0x3C, (1.0f), (1.0f));
    LayerShake(LayoutFindLayer(ACTOR->FAC, Str("Caption")), 0x3C, (1.0f), (1.0f));
    PadRumble(PLAYER_PAD, 0x10);
  } else if (BLOW == MOTION_FATAL_CRITICAL) {
    LayerShake(LayoutFindLayer(ACTOR->FAC, Str("Window")), 0x3C, (2.0f), (1.0f));
    LayerShake(LayoutFindLayer(ACTOR->FAC, Str("Caption")), 0x3C, (2.0f), (1.0f));
    PadRumble(PLAYER_PAD, 0x10);
  } else if (BLOW == MOTION_MASTERY) {
    LayerShake(LayoutFindLayer(ACTOR->FAC, Str("Window")), 0x3C, (1.39999998f), (1.0f));
    LayerShake(LayoutFindLayer(ACTOR->FAC, Str("Caption")), 0x3C, (1.39999998f), (1.0f));
    PadRumble(PLAYER_PAD, 0x10);
  } else {
    PadRumble(PLAYER_PAD, 8);
  }
  ACTOR->ARRIVED = 1;
  ACTOR->AIRBORNE = 0;
}
#else
extern "C" void BattleActorDamage(Actor8011848C *ACTOR, s32 BLOW, u8 NO_EFFECT, u8 KILLS) {
  const SceneVec3 POSITION = ACTOR->v12(0);
  Actor8011848C *PARTNER = ACTOR->PARTNER;
  u8 *OBJECT = reinterpret_cast<u8 *>(ACTOR);
  BattleActorTakeWeapon(OBJECT, NULL);
  if (!NO_EFFECT) {
    ACTOR->HURT_WAIT = lbl_80376528->DAMAGE_EFFECT_WAIT;
    ACTOR->HURT_BY = BLOW;
  }

  const char *DAMAGE = WORD_DAMAGE;
  const char *GUARD = WORD_GUARD;
  StrRaw ACTION;
  StrRaw MOTION;
  port_str_init(&ACTION, DAMAGE);
  BattleActorPickMotion(&MOTION, OBJECT, &ACTION);
  StrAssignChars(&ACTOR->NEXT_ACTION, (sptr)GUARD, strlen(GUARD));
  BattleActorPlayMotion(OBJECT, MOTION.data, ACTOR->BLEND_TIME, 0, 1);
  StrAssignChars(&ACTOR->LAST_ACTION, (sptr)DAMAGE, strlen(DAMAGE));
  port_str_destroy(&MOTION, -1);
  port_str_destroy(&ACTION, -1);

  Vec DIRECTION = {-ACTOR->DIRECTION.x, 0.0f, 0.0f};
  (*(void (*)(const Vec *, Vec *))&PSVECNormalize)(&DIRECTION, &DIRECTION);
  const SceneVec3 TARGET = {ACTOR->v12(0).x + ACTOR->KNOCKBACK * DIRECTION.x, 0.0f, 0.0f};
  ACTOR->v14(&TARGET, lbl_80376528->DAMAGE_BACK_SPEED, 0.0f);
  ACTOR->NEXT_ATTACK = 0;
  ActorWidgetFlash(ACTOR, (s32)lbl_80376528->DAMAGE_FLASH_COLOR, lbl_80376528->DAMAGE_FLASH_TIME, lbl_80376528->DAMAGE_FLASH_SPEED);
  switch (PARTNER->STRIKE) {
  case MOTION_MASTERY:
    SFXPlayAt("SFX_BTL_DAMAGE_SPECIAL2", 100, POSITION.x, POSITION.y, POSITION.z);
  case MOTION_FATAL_CRITICAL:
    SFXPlayAt("SFX_BTL_DAMAGE_FINISH1", 100, POSITION.x, POSITION.y, POSITION.z);
    SFXPlayAt("SFX_BTL_DAMAGE_SPECIAL1", 100, POSITION.x, POSITION.y, POSITION.z);
    break;
  case MOTION_CRITICAL:
    SFXPlayAt("SFX_BTL_DAMAGE_SPECIAL1", 100, POSITION.x, POSITION.y, POSITION.z);
  default:
    if (KILLS) {
      SFXPlayAt("SFX_BTL_DAMAGE_FINISH1", 100, POSITION.x, POSITION.y, POSITION.z);
    } else {
      switch (PARTNER->WEAPON ? BattleWeaponGetType(PARTNER->WEAPON) : 0) {
      case WEAPON_TYPE_SWORD:
      case WEAPON_TYPE_AXE:
      case WEAPON_TYPE_KNIFE:
      case WEAPON_TYPE_HAND_AXE:
      case WEAPON_TYPE_CLAW:
        if (PARTNER->NEXT_ATTACK == 0) {
          SFXPlayAt("SFX_BTL_DAMAGE_DOWN1", 100, POSITION.x, POSITION.y, POSITION.z);
        } else {
          SFXPlayAt("SFX_BTL_DAMAGE_UP1", 100, POSITION.x, POSITION.y, POSITION.z);
        }
        break;
      case WEAPON_TYPE_LANCE:
      case WEAPON_TYPE_BOW:
      case WEAPON_TYPE_JAVELIN:
        SFXPlayAt("SFX_BTL_DAMAGE_THRUST1", 100, POSITION.x, POSITION.y, POSITION.z);
        break;
      case WEAPON_TYPE_MAGIC:
      case WEAPON_TYPE_MAGIC_SWORD:
      case WEAPON_TYPE_BREATH:
        SFXPlayAt("SFX_BTL_DAMAGE_DOWN1", 100, POSITION.x, POSITION.y, POSITION.z);
        break;
      default:
        SFXPlayAt("SFX_BTL_DAMAGE_DOWN1", 100, POSITION.x, POSITION.y, POSITION.z);
        break;
      }
    }
    break;
  }
  if (BLOW >= MOTION_CRITICAL && BLOW <= MOTION_MASTERY) {
    const f32 POWER = BLOW == MOTION_MASTERY ? 1.39999998f : (f32)BLOW;
    const char *const LABELS[] = {"Window", "Caption"};
    for (u32 i = 0; i < sizeof(LABELS) / sizeof(LABELS[0]); ++i) {
      const u32 LENGTH = strlen(LABELS[i]);
      const StrRaw VIEW = {LENGTH, LENGTH, const_cast<char *>(LABELS[i])};
      Layer800DC908 *LAYER = LayoutFindLayer(ACTOR->RES, &VIEW);
      if (LAYER != NULL) LayerShake(LAYER, 0x3C, POWER, 1.0f);
    }
    PadRumble(PLAYER_PAD, 0x10);
  } else {
    PadRumble(PLAYER_PAD, 8);
  }
  ACTOR->ARRIVED = 1;
  ACTOR->AIRBORNE = 0;
}
#endif
#pragma pop

/* tu file BattleActorAttack */
#pragma push
#pragma cplusplus on

static inline void TAIL_ASSIGN(void *TO, void *FROM) { ((void(*)(void*,void*,u32,u32))StrAssign)(TO, FROM, 0, -1); }
static inline void TAIL_ASSIGN_C(void *STRING, const char *WORD) { ((void(*)(void*,const char*,u32))StrAssignChars)(STRING, WORD, strlen(WORD)); }
static inline void TAIL_APPEND_C(void *STRING, const char *WORD) { StrAppendChars(STRING, (sptr)WORD, strlen(WORD)); }
static inline s32 TAIL_CMP(void *STRING, const char *WORD) { u32 L = strlen(WORD); return StrCompare(STRING, 0, *(u32 *)STRING, WORD, L); }
// whether the model has a motion ACTION for its kind of weapon
static inline u8 TAIL_EXISTS(Actor8011848C *ACTOR, const char *ACTION) {
  StrRaw NAME_TEXT;
  StrRaw FULL_NAME;
  u8 ALLOCATOR[4];
  u8 FOUND;
  ACTOR_TAIL_INIT(&NAME_TEXT, ACTION, ALLOCATOR);
  StrConcat(&FULL_NAME, &ACTOR->MOTION_PREFIX, &NAME_TEXT);
  FOUND = ModelGetMotion(BATTLE_ACTOR_BASE(ACTOR)->RESOURCE, &FULL_NAME) != 0;
  ACTOR_TAIL_DESTROY(&FULL_NAME);
  ACTOR_TAIL_DESTROY(&NAME_TEXT);
  return FOUND;
}

#pragma opt_common_subs off
#pragma force_active on
// strikes. STRIKE is a BattleMotion, FOLLOWS is set when the same side strikes again right after it. the motion is made
// of the name of the strike and which of the two it is, "attack1", and BattleActorPickMotion adds what it did before
extern "C" void BattleActorAttack(u8 *OBJECT, s32 STRIKE, s32 FOLLOWS) {
  Actor8011848C *ACTOR = (Actor8011848C *)OBJECT;
  StrRaw MOTION;
  StrRaw WANTED;
  StrRaw FOUND_MOTION;
  StrRaw GUARD;
  StrRaw GUARD_MOTION;
  u8 GUARD_ALLOCATOR[4];
  u8 MIRROR;

  STR_INIT(MOTION)
  STR_INIT(WANTED)
  ACTOR->KEEPS_CLEAR = 1;
  ACTOR->STRIKE = STRIKE;
  switch (STRIKE) {
  case MOTION_ATTACK:
    TAIL_ASSIGN_C(&MOTION, WORD_ATTACK);
    break;
  case MOTION_CRITICAL:
    TAIL_ASSIGN_C(&MOTION, WORD_CRITICAL);
    ACTOR->NEXT_ATTACK = 0;
    break;
  case MOTION_FATAL_CRITICAL:
    TAIL_ASSIGN_C(&MOTION, WORD_CRITICAL);
    ACTOR->NEXT_ATTACK = 1;
    break;
  case MOTION_MASTERY:
    TAIL_ASSIGN_C(&MOTION, WORD_MASTERY);
    ACTOR->NEXT_ATTACK = 0;
    if (ACTOR->FLIES != 0) ACTOR->KEEPS_CLEAR = 0;
    break;
  case MOTION_THROW:
    TAIL_ASSIGN_C(&MOTION, WORD_THROW);
    ACTOR->NEXT_ATTACK = 0;
    break;
  case MOTION_CRITICAL_THROW:
    TAIL_ASSIGN_C(&MOTION, WORD_CRITICAL WORD_THROW);
    ACTOR->NEXT_ATTACK = 0;
    break;
  case MOTION_FATAL_CRITICAL_THROW:
    TAIL_ASSIGN_C(&MOTION, WORD_CRITICAL WORD_THROW);
    ACTOR->NEXT_ATTACK = 0;
    break;
  case MOTION_MASTERY_THROW:
    TAIL_ASSIGN_C(&MOTION, WORD_MASTERY WORD_THROW);
    ACTOR->NEXT_ATTACK = 0;
    break;
  }
  if (STRIKE < MOTION_MASTERY) {
    if (ACTOR->NEXT_ATTACK == 0) {
      TAIL_APPEND_C(&MOTION, "1");
    } else {
      TAIL_APPEND_C(&MOTION, "2");
    }
  }
  // a model without this motion takes a plainer one
  if (TAIL_CMP(&MOTION, WORD_ATTACK "2") == 0 && !TAIL_EXISTS(ACTOR, StrChars(&MOTION))) TAIL_ASSIGN_C(&MOTION, WORD_ATTACK "1");
  if (TAIL_CMP(&MOTION, WORD_CRITICAL "2") == 0 && !TAIL_EXISTS(ACTOR, StrChars(&MOTION))) TAIL_ASSIGN_C(&MOTION, WORD_CRITICAL "1");
  if (TAIL_CMP(&MOTION, WORD_MASTERY) == 0 && !TAIL_EXISTS(ACTOR, StrChars(&MOTION))) TAIL_ASSIGN_C(&MOTION, WORD_ATTACK "1");
  if (TAIL_CMP(&MOTION, WORD_MASTERY WORD_THROW) == 0 && !TAIL_EXISTS(ACTOR, StrChars(&MOTION))) TAIL_ASSIGN_C(&MOTION, WORD_THROW);
  // against a large partner its cameras look from the other side
  MIRROR = ACTOR->MIRROR;
  if (ACTOR->PARTNER->LARGE != 0 && ACTOR->LARGE == 0 && ACTOR->DISTANCE == 1) {
    if (MIRROR) {
      ACTOR->MIRROR = 0;
    } else {
      ACTOR->MIRROR = 1;
    }
  }
  TAIL_ASSIGN(&WANTED, &MOTION);
  ((void(*)(StrRaw*,void*,StrRaw*))BattleActorPickMotion)(&FOUND_MOTION, OBJECT, &MOTION);
  TAIL_ASSIGN(&MOTION, &FOUND_MOTION);
  ACTOR_TAIL_DESTROY(&FOUND_MOTION);
  BattleActorPlayMotion(OBJECT, StrChars(&MOTION), ACTOR->BLEND_TIME, 0, 1);
  TAIL_ASSIGN(&ACTOR->LAST_ACTION, &WANTED);
  ACTOR->MIRROR = MIRROR;
  if (STRIKE != MOTION_ATTACK) {
    ACTOR->NEXT_ATTACK = 0;
  } else {
    ACTOR->NEXT_ATTACK++;
    if (ACTOR->NEXT_ATTACK > 1) ACTOR->NEXT_ATTACK = 0;
  }
  ACTOR->ARRIVED = 1;
  // it goes back on guard afterwards, unless the second attack motion follows this one
  if (!TAIL_EXISTS(ACTOR, WORD_ATTACK "2")) {
    FOLLOWS = 0;
    ACTOR->NEXT_ATTACK = 0;
  }
  if (FOLLOWS) {
    TAIL_ASSIGN_C(&ACTOR->NEXT_ACTION, "");
  } else {
    ACTOR_TAIL_INIT(&GUARD, WORD_GUARD, GUARD_ALLOCATOR);
    ((void(*)(StrRaw*,void*,StrRaw*))BattleActorPickMotion)(&GUARD_MOTION, OBJECT, &GUARD);
    TAIL_ASSIGN(&ACTOR->NEXT_ACTION, &GUARD_MOTION);
    ACTOR_TAIL_DESTROY(&GUARD_MOTION);
    ACTOR_TAIL_DESTROY(&GUARD);
  }
  // ashnard (asnd) only leaves like that with an axe
  if (ACTOR->FLIES_OFF && STRIKE == MOTION_FATAL_CRITICAL && TAIL_CMP(&BATTLE_ACTOR_BASE(ACTOR)->MODEL_NAME, "asnd") != 0) ACTOR->LEAVING = 1;
  if (ACTOR->FLIES_OFF && STRIKE == MOTION_FATAL_CRITICAL && TAIL_CMP(&BATTLE_ACTOR_BASE(ACTOR)->MODEL_NAME, "asnd") == 0 &&
      (ACTOR->WEAPON != NULL ? BattleWeaponGetType(ACTOR->WEAPON) : -1) == WEAPON_TYPE_AXE) {
    ACTOR->LEAVING = 1;
  }
  if (ACTOR->FLIES != 0) ACTOR->AIRBORNE = 1;
  ACTOR_TAIL_DESTROY(&WANTED);
  ACTOR_TAIL_DESTROY(&MOTION);
}
#pragma pop
#pragma pop

/* tu file BattleActorIsRecovering */
#pragma push
#pragma cplusplus on
#pragma opt_common_subs off

static inline s32 cmp__39(StrRaw *STRING, const char *WORD) { u32 LENGTH = strlen(WORD); return StrCompare(STRING, 0, STRING->size, WORD, LENGTH); }
static inline u32 find(StrRaw *STRING, const char *WORD) { u32 LENGTH = strlen(WORD); return StrFindChars(STRING, WORD, 0, LENGTH); }

#pragma force_active on
// whether it still goes back on guard after a blow it took or a dodge. its run has to wait for that
extern "C" u8 BattleActorIsRecovering(Actor8011848C *ACTOR) {
  if (cmp__39(&ACTOR->LAST_ACTION, WORD_DAMAGE) == 0 || cmp__39(&ACTOR->LAST_ACTION, WORD_DODGE) == 0) {
    if (cmp__39(&ACTOR->ACTION, WORD_GUARD) == 0 || find(&ACTOR->ACTION, WORD_GUARD) != (u32) -1) {
      return 1;
    }
    return 0;
  }
  return 0;
}
#pragma pop

/* tu file BattleActorRun */
#pragma push
#pragma cplusplus on

#ifdef PORT_AURORA
struct Pos_801109D8 : Vec {
#else
struct Pos_801109D8 {
  f32 x, y, z;
#endif
  Pos_801109D8() { z = (0.0f); y = (0.0f); x = (0.0f); }
  #ifdef PORT_AURORA
  Pos_801109D8(const Pos_801109D8 &O) : Vec(O) {}
#else
  Pos_801109D8(const Pos_801109D8 &O) : x(O.x), y(O.y), z(O.z) {}
#endif
  Pos_801109D8 &operator=(const Pos_801109D8 &O) { x = O.x; y = O.y; z = O.z; return *this; }
};
#ifdef PORT_AURORA
typedef Vec Vec__40;
#else
struct Vec__40 { f32 x, y, z; };
#endif
extern "C" {
void ActorWidgetStop(void *ACTOR);
}

static inline s32 cmp__40(void *STRING, const char *WORD) { u32 L = strlen(WORD); return StrCompare(STRING, 0, *(u32 *)STRING, WORD, L); }
#ifdef __MWERKS__
// the target of a run is a plain vector, the others come with a constructor
struct V3__40 { f32 x, y, z; };
typedef FighterClass<Pos_801109D8, const V3__40 *> Fighter__40;
static inline void assignC__40(void *STRING, const char *WORD) { u32 L = strlen(WORD); StrAssignChars(STRING, (sptr)WORD, L); }
static inline f32 distance_to(Fighter__40 &ACTOR, Fighter__40 &OTHER) {
  Pos_801109D8 A, B;
  Pos_801109D8 FROM = (A = ACTOR.v12(0));
  Pos_801109D8 TO = (B = OTHER.v12(0));
  return (*(f32 (*)(const Vec__40 *, const Vec__40 *))&PSVECDistance)((const Vec__40 *)&FROM, (const Vec__40 *)&TO);
}
static inline f32 distance__40(Fighter__40 *ACTOR, Fighter__40 *OTHER) {
  if (OTHER == NULL) return (0.0f);
  return distance_to(*ACTOR, *OTHER);
}
static inline void set_vec(Vec__40 &VECTOR, f32 X, f32 Y, f32 Z) {
  VECTOR.y = Y; VECTOR.z = Z; VECTOR.x = X;
}

static inline f32 place_before_partner_x(Fighter__40 *ACTOR, f32 SCALE) {
  f32 FEET_X = ACTOR->v12(0).x;
  f32 PARTNER_X = ACTOR->PARTNER->v12(0).x;
  Vec__40 PLACE, BACK;
  set_vec(PLACE, PARTNER_X - (FEET_X - ACTOR->POSITION.x), (0.0f), (0.0f));
  set_vec(BACK, -ACTOR->DIRECTION.x, (0.0f), (0.0f));
  (*(void (*)(const Vec__40 *, Vec__40 *, f32))&PSVECScale)(&BACK, &BACK, ACTOR->REACH * SCALE);
  (*(void (*)(const Vec__40 *, const Vec__40 *, Vec__40 *))&PSVECAdd)(&PLACE, &BACK, &PLACE);
  return PLACE.x;
}

// where it runs to and how fast
static inline void approach_coordinates(Fighter__40 *ACTOR, f32 &Y, f32 &X, f32 &Z, f32 &SPEED) {
  f32 SCALE = lbl_80376528->ATTACK_DISTANCE_SCALE;
  if (ACTOR->PARTNER == NULL) {
    X = ACTOR->POSITION.x;
    Y = (0.0f);
    Z = ACTOR->POSITION.z;
  } else {
    X = place_before_partner_x(ACTOR, SCALE);
    Y = (0.0f);
    Z = Y;
  }
  SPEED = ACTOR->MOVE_SPEED;
}

// the cast keeps the function below inline
#define START_DUST(ACTOR) (*(void (*)(void *))&BattleActorDust)(ACTOR)
// starts the run. a model with a motion from its stance into the run plays that first and MOVES only after it
static inline void start_run(Fighter__40 *ACTOR, u8 &MOVES, u8 &DONE) {
  if ((cmp__40(&ACTOR->ACTION, WORD_WAIT) == 0 || cmp__40(&ACTOR->ACTION, WORD_GUARD) == 0) && (*(void *(*)(void *, const Str &))&ModelGetMotion)(ACTOR->RESOURCE, (*(Str (*)(const Str &, const Str &))&StrConcat)(TEXT(ACTOR->MOTION_PREFIX), Str(WORD_RUN "_" WORD_GUARD))) != 0) {
    ACTOR->BLENDS = 1;
    BattleActorPlayMotion((u8 *)ACTOR, WORD_RUN "_" WORD_GUARD, ACTOR->BLEND_TIME_RUN, 0, 1);
    START_DUST(ACTOR);
  } else if (cmp__40(&ACTOR->ACTION, WORD_RUN "_" WORD_GUARD) == 0) {
    if (!ACTOR->PLAYING) {
      ACTOR->BLENDS = 1;
      BattleActorPlayMotion((u8 *)ACTOR, WORD_RUN, ACTOR->BLEND_TIME_RUN, 1, 1);
      assignC__40(&ACTOR->LAST_ACTION, WORD_RUN);
      MOVES = 1;
      DONE = 1;
    }
  } else {
    ACTOR->BLENDS = 1;
    if (ACTOR->FLIES == 0) {
      BattleActorPlayMotion((u8 *)ACTOR, WORD_RUN, ACTOR->BLEND_TIME_RUN, 0, 1);
      assignC__40(&ACTOR->LAST_ACTION, WORD_RUN);
      START_DUST(ACTOR);
      MOVES = 1;
      DONE = 0;
    } else {
      // the flight itself goes to the target
      BattleActorPlayMotion((u8 *)ACTOR, WORD_RUN, ACTOR->BLEND_TIME_RUN, 0, 1);
      assignC__40(&ACTOR->LAST_ACTION, "");
      START_DUST(ACTOR);
      MOVES = 0;
      ACTOR->AIRBORNE = 1;
      DONE = 1;
      ACTOR->ARRIVED = 1;
    }
  }
}
#undef START_DUST
static inline void move(Fighter__40 *ACTOR, V3__40 PLACE, f32 SPEED, f32 ACCELERATION) { ACTOR->v14(&PLACE, SPEED, ACCELERATION); }
#endif
// seeds the pool order, the native unit creates 5.0f before 3.0f
#pragma push
#pragma force_active off
extern "C" void tu_seed_80116604(f32 *P) { *P = 5.0f; }
#pragma pop
#pragma optimization_level 3
#pragma use_lmw_stmw on
#pragma opt_common_subs off
#pragma force_active on
// brings it to its partner before a strike, called every tick until it returns 1. STRIKE is one of the first four of
// BattleMotion. there is nothing to do when it is close enough or the motion of the strike jumps. one that was close
// before and got pushed away takes a side step, the others run
#ifdef __MWERKS__
extern "C" u8 BattleActorRun(Fighter__40 *ACTOR, s32 STRIKE) {
  V3__40 TARGET;
  TARGET.z = (0.0f);
  TARGET.y = (0.0f);
  TARGET.x = (0.0f);
  Fighter__40 *PARTNER; u8 MOVES; u8 DONE; f32 DISTANCE; f32 NEAR;
  MOVES = 0;
  DONE = 0;

  assignC__40(&ACTOR->NEXT_ACTION, "");
  PARTNER = ACTOR->PARTNER;
  if (PARTNER == NULL) return 1;
  if (ACTOR->RUNNING) return 1;
  if (ACTOR->JUMPS_ATTACK1 != 0 && STRIKE == MOTION_ATTACK && ACTOR->NEXT_ATTACK == 0) {
    ActorWidgetStop(ACTOR);
    return 1;
  }
  if (ACTOR->JUMPS_ATTACK2 != 0 && STRIKE == MOTION_ATTACK && ACTOR->NEXT_ATTACK != 0) {
    ActorWidgetStop(ACTOR);
    return 1;
  }
  if (ACTOR->JUMPS_CRITICAL != 0 && STRIKE == MOTION_CRITICAL) {
    ActorWidgetStop(ACTOR);
    return 1;
  }
  if (ACTOR->JUMPS_FATAL != 0 && STRIKE == MOTION_FATAL_CRITICAL) {
    ActorWidgetStop(ACTOR);
    return 1;
  }
  if (ACTOR->JUMPS_MASTERY != 0 && STRIKE == MOTION_MASTERY) {
    ActorWidgetStop(ACTOR);
    return 1;
  }
  DISTANCE = distance__40(ACTOR, PARTNER);
  NEAR = (3.0f);
  if (cmp__40(&ACTOR->MODEL_NAME, "misv") == 0) NEAR = (5.0f);
  if (DISTANCE <= NEAR + (ACTOR->REACH + ACTOR->STEP)) {
    ActorWidgetStop(ACTOR);
    return 1;
  }
  if (!(u8)ACTOR->v16() && DISTANCE > ACTOR->REACH + ACTOR->STEP && ACTOR->ARRIVED && !ACTOR->STAYS) {
    ACTOR->BLENDS = 1;
    BattleActorPlayMotion((u8 *)ACTOR, WORD_SIDE_STEP, ACTOR->BLEND_TIME, 0, 1);
    ACTOR->NEXT_ATTACK = 0;
    assignC__40(&ACTOR->LAST_ACTION, WORD_SIDE_STEP);
    return 1;
  }
  if (ACTOR->ARRIVED) {
    ActorWidgetStop(ACTOR);
    return 1;
  }
  start_run(ACTOR, MOVES, DONE);
  if (MOVES) {
    ACTOR->RUNNING = 1;
    f32 X;
    f32 Y;
    f32 Z;
    f32 SPEED;
    approach_coordinates(ACTOR, Y, X, Z, SPEED);
    TARGET.x = X;
    TARGET.y = Y;
    TARGET.z = Z;
    move(ACTOR, TARGET, SPEED, (0.0f));
    ACTOR->NEXT_ATTACK = 0;
    ACTOR->ARRIVED = 1;
  }
  return DONE;
}
#else
extern "C" u8 BattleActorRun(Actor8011848C *ACTOR, s32 STRIKE) {
  Actor8011848C *PARTNER = ACTOR->PARTNER;
  StrAssignChars(&ACTOR->NEXT_ACTION, (sptr)"", strlen(""));
  if (PARTNER == NULL || ACTOR->RUNNING) return 1;
  if ((STRIKE == MOTION_ATTACK && ((ACTOR->NEXT_ATTACK == 0 && ACTOR->JUMPS_ATTACK1 != 0) ||
                      (ACTOR->NEXT_ATTACK != 0 && ACTOR->JUMPS_ATTACK2 != 0))) ||
      (STRIKE == MOTION_CRITICAL && ACTOR->JUMPS_CRITICAL != 0) || (STRIKE == MOTION_FATAL_CRITICAL && ACTOR->JUMPS_FATAL != 0) ||
      (STRIKE == MOTION_MASTERY && ACTOR->JUMPS_MASTERY != 0)) {
    ACTOR->PLAYING = 0;
    return 1;
  }
  const SceneVec3 SELF = ACTOR->v12(0);
  const SceneVec3 OTHER = PARTNER->v12(0);
  const Vec FIRST = {SELF.x, SELF.y, SELF.z};
  const Vec SECOND = {OTHER.x, OTHER.y, OTHER.z};
#ifdef PORT_AURORA
  const f32 DISTANCE = PSVECDistance(&FIRST, &SECOND);
#else
  const f32 DISTANCE = (*(f32 (*)(const Vec *, const Vec *))&PSVECDistance)(&FIRST, &SECOND);
#endif
  const f32 NEAR = cmp__40(&ACTOR->MODEL_NAME, "misv") == 0 ? 5.0f : 3.0f;
  if (DISTANCE <= NEAR + (ACTOR->REACH + ACTOR->STEP)) {
    ACTOR->PLAYING = 0;
    return 1;
  }
  // a side step
  u8 *OBJECT = reinterpret_cast<u8 *>(ACTOR);
  if (!(u8)ACTOR->v16() && DISTANCE > ACTOR->REACH + ACTOR->STEP && ACTOR->ARRIVED && !ACTOR->STAYS) {
    ACTOR->BLENDS = 1;
    BattleActorPlayMotion(OBJECT, WORD_SIDE_STEP, ACTOR->BLEND_TIME, 0, 1);
    ACTOR->NEXT_ATTACK = 0;
    StrAssignChars(&ACTOR->LAST_ACTION, (sptr)WORD_SIDE_STEP, strlen(WORD_SIDE_STEP));
    return 1;
  }
  if (ACTOR->ARRIVED) {
    ACTOR->PLAYING = 0;
    return 1;
  }

  // a model with a motion from its stance into the run plays that first and moves only after it
  bool MOVES = false;
  u8 DONE = 0;
  if (cmp__40(&ACTOR->ACTION, WORD_WAIT) == 0 || cmp__40(&ACTOR->ACTION, WORD_GUARD) == 0) {
    StrRaw KEY = {};
    StrAppend(&KEY, &ACTOR->MOTION_PREFIX, 0, (u32)-1);
    StrAppendChars(&KEY, (sptr)WORD_RUN "_" WORD_GUARD, strlen(WORD_RUN "_" WORD_GUARD));
    const bool FOUND = ModelGetMotion(ACTOR->RESOURCE, &KEY) != NULL;
    port_str_destroy(&KEY, -1);
    if (FOUND) {
      ACTOR->BLENDS = 1;
      BattleActorPlayMotion(OBJECT, WORD_RUN "_" WORD_GUARD, ACTOR->BLEND_TIME_RUN, 0, 1);
      BattleActorDust(ACTOR);
      return 0;
    }
  }
  if (cmp__40(&ACTOR->ACTION, WORD_RUN "_" WORD_GUARD) == 0) {
    if (!ACTOR->PLAYING) {
      ACTOR->BLENDS = 1;
      BattleActorPlayMotion(OBJECT, WORD_RUN, ACTOR->BLEND_TIME_RUN, 1, 1);
      StrAssignChars(&ACTOR->LAST_ACTION, (sptr)WORD_RUN, strlen(WORD_RUN));
      MOVES = true;
      DONE = 1;
    }
  } else {
    ACTOR->BLENDS = 1;
    BattleActorPlayMotion(OBJECT, WORD_RUN, ACTOR->BLEND_TIME_RUN, 0, 1);
    const char *NAME = ACTOR->FLIES == 0 ? WORD_RUN : "";
    StrAssignChars(&ACTOR->LAST_ACTION, (sptr)NAME, strlen(NAME));
    BattleActorDust(ACTOR);
    if (ACTOR->FLIES == 0) {
      MOVES = true;
    } else {
      // the flight itself goes to the target
      ACTOR->AIRBORNE = 1;
      ACTOR->ARRIVED = 1;
      DONE = 1;
    }
  }
  if (MOVES) {
    ACTOR->RUNNING = 1;
    const f32 OFFSET = ACTOR->v12(0).x - ACTOR->POSITION.x;
    const f32 X = PARTNER->v12(0).x - OFFSET - ACTOR->DIRECTION.x * (ACTOR->REACH * lbl_80376528->ATTACK_DISTANCE_SCALE);
    const SceneVec3 TARGET = {X, 0.0f, 0.0f};
    ACTOR->v14(&TARGET, ACTOR->MOVE_SPEED, 0.0f);
    ACTOR->NEXT_ATTACK = 0;
    ACTOR->ARRIVED = 1;
  }
  return DONE;
}
#endif
#pragma pop

/* tu file BattleActorGuard */
#pragma push
#pragma opt_common_subs off
#pragma force_active on
// goes back on guard, unless it is already or lies dead. BLENDS is 1 to get there from the pose it has now
PORT_C_ENTRY void BattleActorGuard(u8 *OBJECT, u8 BLENDS) {
#ifdef __MWERKS__
  StrRaw MOTION;
  StrRaw GUARD;
  StrRaw FOUND_MOTION;
  u8 ALLOCATOR[4];
  u8 READY;

  STR_INIT(MOTION)
  if (cmp__5(&((Actor8011848C *)OBJECT)->ACTION, WORD_GUARD) == 0 ||
      StrFindChars(&((Actor8011848C *)OBJECT)->ACTION, WORD_GUARD, 0, strlen(WORD_GUARD)) != -1 ||
      (StrFindChars(&((Actor8011848C *)OBJECT)->ACTION, WORD_DODGE, 0, strlen(WORD_DODGE)) != -1 && !ActorWidgetIsPlaying(OBJECT))) {
    READY = 1;
  } else {
    READY = 0;
  }
  if (!READY && ((Actor8011848C *)OBJECT)->DEAD == 0) {
    ACTOR_TEXT_INIT(&GUARD, WORD_GUARD, ALLOCATOR);
    (*(void (*)(StrRaw *RESULT, void *OBJECT, StrRaw *WANTED))&BattleActorPickMotion)(&FOUND_MOTION, OBJECT, &GUARD);
    StrAssign(&MOTION, &FOUND_MOTION, 0, -1);
    __dt__3StrFv(&FOUND_MOTION, -1);
    __dt__3StrFv(&GUARD, -1);
    ((Actor8011848C *)OBJECT)->BLENDS = BLENDS;
    // the plain stance runs in a circle, a way back into it plays once and then the stance follows
    if (cmp__5(&MOTION, WORD_GUARD) == 0) {
      BattleActorPlayMotion(OBJECT, StrChars(&MOTION), ((Actor8011848C *)OBJECT)->BLEND_TIME_STAND, 1, 1);
    } else {
      BattleActorPlayMotion(OBJECT, StrChars(&MOTION), ((Actor8011848C *)OBJECT)->BLEND_TIME, 0, 1);
      StrAssignChars(&((Actor8011848C *)OBJECT)->NEXT_ACTION, (sptr)WORD_GUARD, strlen(WORD_GUARD));
    }
  }
  ((Actor8011848C *)OBJECT)->KEEPS_CLEAR = 0;
  __dt__3StrFv(&MOTION, -1);
#else
  Actor8011848C *ACTOR = reinterpret_cast<Actor8011848C *>(OBJECT);
  const char *GUARD = WORD_GUARD;
  if (!BattleActorIsReady(OBJECT) && ACTOR->DEAD == 0) {
    StrRaw NAME;
    StrRaw MOTION;
    port_str_init(&NAME, GUARD);
    BattleActorPickMotion(&MOTION, OBJECT, &NAME);
    ACTOR->BLENDS = BLENDS;
    // the plain stance runs in a circle, a way back into it plays once and then the stance follows
    if (cmp__5(&MOTION, GUARD) == 0) {
      BattleActorPlayMotion(OBJECT, MOTION.data, ACTOR->BLEND_TIME_STAND, 1, 1);
    } else {
      BattleActorPlayMotion(OBJECT, MOTION.data, ACTOR->BLEND_TIME, 0, 1);
      StrAssignChars(&ACTOR->NEXT_ACTION, (sptr)GUARD, strlen(GUARD));
    }
    port_str_destroy(&MOTION, -1);
    port_str_destroy(&NAME, -1);
  }
  ACTOR->KEEPS_CLEAR = 0;
#endif
}
#pragma pop

/* tu file BattleActorGetWeaponStyle */
#pragma push
#pragma force_active on
// WEAPON_STYLE_THROW, WEAPON_STYLE_MAGIC or 0
PORT_C_ENTRY s32 BattleActorGetWeaponStyle(void *ACTOR) {
    Weapon8019B8E4 *WEAPON = ((Actor8011848C *)ACTOR)->WEAPON;
    if (WEAPON != NULL) {
        return BattleWeaponGetStyle(WEAPON);
    }
    return 0;
}
#pragma pop

/* tu file BattleActorGetWeaponType */
#pragma push
#pragma force_active on
// the BattleWeaponType of its weapon, -1 for none
PORT_C_ENTRY s32 BattleActorGetWeaponType(void *ACTOR) {
    Weapon8019B8E4 *WEAPON = ((Actor8011848C *)ACTOR)->WEAPON;
    if (WEAPON != NULL) {
        return BattleWeaponGetType(WEAPON);
    }
    return -1;
}
#pragma pop

/* tu file BattleActorGetWeaponName */
#pragma push
#pragma cplusplus on
extern "C" {
#ifdef __MWERKS__
Str BattleWeaponGetName(void *WEAPON);
#endif

#pragma push
#pragma force_active on
// the name of its weapon
#ifdef __MWERKS__
Str BattleActorGetWeaponName(void *OBJECT) {
  s32 ALLOCATOR;

  if (((Actor8011848C *)OBJECT)->WEAPON) {
    return BattleWeaponGetName(((Actor8011848C *)OBJECT)->WEAPON);
  }
  return (*(Str (*)(const char *, void *))&__ct__3StrFPCcRC5Alloc)("", &ALLOCATOR);
}
#else
Str BattleActorGetWeaponName(void *OBJECT) {
  const ActorAttachment80110B38 *ACTOR = (const ActorAttachment80110B38 *)OBJECT;
  const char *NAME = ACTOR->WEAPON != NULL ? ACTOR->WEAPON->NAME.data : NULL;
  return Str(NAME != NULL ? NAME : "");
}
#endif
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file BattleActorGetWeapon */
#pragma push
#pragma force_active on
PORT_C_ENTRY Weapon8019B8E4 *BattleActorGetWeapon(ActorAttachment80110B38 *ACTOR) {
  return ACTOR->WEAPON;
}
#pragma pop

/* tu file BattleActorSetDistance */
#pragma push
#pragma force_active on
// how far the two are apart. from more than one tile nobody runs
PORT_C_ENTRY void BattleActorSetDistance(void *OBJECT, s32 TILES) {
    Actor8011848C *ACTOR = (Actor8011848C *)OBJECT;
    ACTOR->DISTANCE = TILES;
    if (ACTOR->DISTANCE > 1) {
        ACTOR->ARRIVED = 1;
        ACTOR->STAYS = 1;
    }
}
#pragma pop

/* tu file BattleActorSetTerrain */
#pragma push
struct Terrain80167050;

PORT_C_ENTRY void FootprintsOpen(sptr NODE);

#pragma force_active on
// takes over the ground of the stage. in water it splashes all the time, in sand and snow each step leaves a mark
PORT_C_ENTRY void BattleActorSetTerrain(void *OBJECT, const struct Terrain80167050 *TERRAIN) {
    Actor8011848C *ACTOR = (Actor8011848C *)OBJECT;
    s32 GROUND;

    if (TERRAIN != 0) {
        ACTOR->GROUND = TerrainFootEffect(TERRAIN);
        ACTOR->FOOTSTEPS = TerrainFootSound(TERRAIN);
        if (ACTOR->GROUND == GROUND_WATER) {
            SplashOpen((void *)BATTLE_ACTOR_BASE(ACTOR)->NODE);
        }
        GROUND = ACTOR->GROUND;
        if (((GROUND == GROUND_DUST) && (ACTOR->FOOTSTEPS == GROUND_DUST)) || ((GROUND == GROUND_SNOW) && (ACTOR->FOOTSTEPS == GROUND_SNOW))) {
            FootprintsOpen((sptr)BATTLE_ACTOR_BASE(ACTOR)->NODE);
        }
    }
}
#pragma pop

/* tu file BattleActorTakeArrow */
#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
// puts the arrow into its right hand. NEW_ARROW is NULL to take the last one again
void BattleActorTakeArrow(Actor8011848C *ACTOR, Weapon8019B8E4 *NEW_ARROW) {
  if (NEW_ARROW != NULL) {
    ACTOR->ARROW = NEW_ARROW;
  }
  if (ACTOR->ARROW != NULL) {
#ifdef __MWERKS__
    ((FighterClass<Vec> *)ACTOR->ARROW)->v7(0.0f, 0.0f, 0.0f);
    ((FighterClass<Vec> *)ACTOR->ARROW)->v9(0.0f, 0.0f, 0.0f);
#else
    ACTOR->ARROW->v7(0.0f, 0.0f, 0.0f);
    ACTOR->ARROW->v9(0.0f, 0.0f, 0.0f);
#endif
    WidgetShow(ACTOR->ARROW);
    ActorWidgetAttach(ACTOR->ARROW, ACTOR, "r_hand");
  }
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file BattleActorSetMotionPrefix */
#pragma push
typedef struct {
  u8 data[0x10];
} StrC__49;

#pragma force_active on
// takes the motions of another kind of weapon, PREFIX has its two letters
#ifdef __MWERKS__
void BattleActorSetMotionPrefix(u8 *OBJECT, void *PREFIX) {
  StrC__49 TEXT;

  (*(void (*)(StrC__49 *, void *, void *))&StrConcatChars)(&TEXT, PREFIX, ((u8 *)"_"));
  StrAssign(&((Actor8011848C *)OBJECT)->MOTION_PREFIX, &TEXT, 0, -1);
  (*(void (*)(StrC__49 *, s32))&__dt__3StrFv)(&TEXT, -1);
}
#else
PORT_C_ENTRY void BattleActorSetMotionPrefix(Actor8011848C *ACTOR, const StrRaw *PREFIX) {
  StrRaw TEXT = {};
  StrAppend(&TEXT, PREFIX, 0, (u32)-1);
  StrAppendChars(&TEXT, (sptr)"_", 1);
  port_str_destroy(&ACTOR->MOTION_PREFIX, -1);
  ACTOR->MOTION_PREFIX = TEXT;
}
#endif
#pragma pop

/* tu file BattleActorTakeWeapon */
#pragma push
typedef struct AllocC { u8 x; } AllocC;

#pragma force_active on
// puts NEW_WEAPON, or with NULL the one it has, into its hand and takes the motions for it. a bow goes into the left
// hand. a model without a run counts as arrived
PORT_C_ENTRY void BattleActorTakeWeapon(u8 *OBJECT, void *NEW_WEAPON) {
#ifdef __MWERKS__
  s32 NO_RUN;

  if (NEW_WEAPON != NULL) {
    ((Actor8011848C *)OBJECT)->WEAPON = NEW_WEAPON;
  }
  if (((Actor8011848C *)OBJECT)->WEAPON != NULL) {
    s32 TYPE = BattleWeaponGetType(((Actor8011848C *)OBJECT)->WEAPON);
    WidgetShow(((Actor8011848C *)OBJECT)->WEAPON);
    if (TYPE == WEAPON_TYPE_BOW) {
      ActorWidgetAttach(((Actor8011848C *)OBJECT)->WEAPON, OBJECT, "l_hand");
    } else {
      ActorWidgetAttach(((Actor8011848C *)OBJECT)->WEAPON, OBJECT, "r_hand");
    }
    {
      StrRaw UNDERSCORE;
      StrRaw PREFIX;
      AllocC ALLOCATOR;
      ACTOR_SLOT_INIT(&UNDERSCORE, "_", &ALLOCATOR);
      (*(void (*)(StrRaw *RESULT, char *LEFT, StrRaw *RIGHT))&StrConcatToChars)(&PREFIX, BattleWeaponGetMotionName(((Actor8011848C *)OBJECT)->WEAPON), &UNDERSCORE);
      StrAssign((StrRaw *)(&((Actor8011848C *)OBJECT)->MOTION_PREFIX), &PREFIX, 0, -1);
      ACTOR_SLOT_DESTROY(&PREFIX);
      ACTOR_SLOT_DESTROY(&UNDERSCORE);
    }
  }
  {
    StrRaw RUN;
    (*(void (*)(StrRaw *RESULT, StrRaw *LEFT, char *RIGHT))&StrConcatChars)(&RUN, (StrRaw *)(&((Actor8011848C *)OBJECT)->MOTION_PREFIX), WORD_RUN);
    NO_RUN = !(*(s32 (*)(void *MODEL, StrRaw *MOTION))&ModelGetLastFrame)(((Actor8011848C *)OBJECT)->BASE.RESOURCE, &RUN);
    ACTOR_SLOT_DESTROY(&RUN);
  }
  if ((u8)NO_RUN) {
    ((Actor8011848C *)OBJECT)->ARRIVED = 1;
  }
#else
  Actor8011848C *ACTOR = reinterpret_cast<Actor8011848C *>(OBJECT);
  if (NEW_WEAPON != NULL) ACTOR->WEAPON = static_cast<Weapon8019B8E4 *>(NEW_WEAPON);
  Weapon8019B8E4 *WEAPON = ACTOR->WEAPON;
  if (WEAPON != NULL) {
    const s32 TYPE = BattleWeaponGetType(WEAPON);
    WEAPON->SHOW = 1;
    if (TYPE == WEAPON_TYPE_BOW) {
      ActorWidgetAttach(WEAPON, ACTOR, "l_hand");
    } else {
      ActorWidgetAttach(WEAPON, ACTOR, "r_hand");
    }
    char *TEXT = BattleWeaponGetMotionName(WEAPON);
    const u32 LENGTH = strlen(TEXT);
    const StrRaw PREFIX = {LENGTH, LENGTH, TEXT};
    BattleActorSetMotionPrefix(ACTOR, &PREFIX);
  }
  StrRaw MOTION = {};
  StrAppend(&MOTION, &ACTOR->MOTION_PREFIX, 0, (u32)-1);
  const char *SUFFIX = WORD_RUN;
  StrAppendChars(&MOTION, (sptr)SUFFIX, strlen(SUFFIX));
  const Anim8006387C *ANIMATION = static_cast<const Anim8006387C *>(
    ModelGetMotion(ACTOR->RESOURCE, &MOTION));
  port_str_destroy(&MOTION, -1);
  if (ANIMATION == NULL || ANIMATION->LAST_FRAME == 0) ACTOR->ARRIVED = 1;
#endif
}
#pragma pop

/* tu file BattleActorSetPartner */
#pragma push
#pragma force_active on
// the partner is another actor of the layout, found by its name
PORT_C_ENTRY void BattleActorSetPartner(void *OBJECT, const char *LABEL) {
    Actor8011848C *ACTOR = (Actor8011848C *)OBJECT;
    StrRaw NAME;
    AllocC ALLOCATOR;

    ACTOR_TEXT_INIT(&NAME, LABEL, &ALLOCATOR);
    ACTOR->PARTNER = (Actor8011848C *)LayoutFindActor(BATTLE_ACTOR_BASE(ACTOR)->FAC, &NAME);
    ACTOR_TAIL_DESTROY(&NAME);
}
#pragma pop

/* tu file BattleActorPlaceNow */
#pragma push
#pragma cplusplus on

extern "C" {
void ActorUpdateMatrices(void *NODE);

#pragma push
#pragma force_active on
// brings the model to the position the actor has just been given
#ifdef __MWERKS__
void BattleActorPlaceNow(FighterClass<Vec> *ACTOR) {
#else
void BattleActorPlaceNow(Actor8011848C *ACTOR) {
#endif
  ActorUpdateMatrices(ACTOR->NODE);
  ACTOR->v1();
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file BattleActorSetStart */
#pragma push
#pragma push
#pragma cplusplus on

extern "C" {
void ActorSetFrame(GNode *NODE, f32 FRAME);
#ifdef PORT_GAME_SDK
void PSMTXRotRad(f32 (*m)[4], char axis, f32 deg);
void PSMTXMultVec(const f32 (*m)[4], const Vec__38 *src, Vec__38 *dst);
#endif
}

#ifdef __MWERKS__
typedef FighterClass<Vec__38> Fighter__53;
static inline void set_text__53(void *STRING, const char *WORD) { StrAssignChars(STRING, (sptr)WORD, strlen(WORD)); }
static inline void motion_name(Fighter__53 *ACTOR, Str *MOTION, const char *ACTION) {
  (*(Str *(*)(Str *, const Str &, u32, u32))&StrAssign)(MOTION, StrConcatChars(TEXT(ACTOR->MOTION_PREFIX), ACTION), 0, -1);
}
// puts the model into the last frame of MOTION and returns how far that has moved it from the actor's own position
static inline Vec__38 motion_travel(Fighter__53 *ACTOR, Str *MOTION, f32 &X, f32 &Y, f32 &Z) {
  Vec__38 TRAVEL; void *ANIMATION;
  X = ACTOR->POSITION.x;
  Y = ACTOR->POSITION.y;
  Z = ACTOR->POSITION.z;
  ANIMATION = ModelGetMotion(ACTOR->RESOURCE, MOTION);
  if (ANIMATION != NULL) {
    ACTOR->POSITION.x = ACTOR->POSITION.y = ACTOR->POSITION.z = (0.0f);
    ACTOR->NODE->ANIMATION = ANIMATION;
    ACTOR->NODE->CHILD = 0;
    ACTOR->v1();
    ActorSetFrame(ACTOR->NODE, (-1.0f));
    ActorUpdateMatrices(ACTOR->NODE);
    TRAVEL = ACTOR->v12(0);
  } else {
    TRAVEL = Vec__38((0.0f), (0.0f), (0.0f));
  }
  ACTOR->POSITION.x = X;
  ACTOR->POSITION.y = Y;
  ACTOR->POSITION.z = Z;
  return TRAVEL;
}

static inline f32 travel_x(Fighter__53 *ACTOR, Str *MOTION) {
  f32 X; f32 Y; f32 Z;
  return motion_travel(ACTOR, MOTION, X, Y, Z).x;
}
static inline f32 travel_x_saved(Fighter__53 *ACTOR, Str *MOTION, f32 &X, f32 &Y, f32 &Z) { return motion_travel(ACTOR, MOTION, X, Y, Z).x; }

#pragma opt_common_subs off
#pragma push
#pragma force_active on
// where it stands when the fight begins: as far away as its run motions carry it, so that it arrives in front of its
// partner. SIDE is 1 on the right and -1 on the left. a supporter stands turned around the partner by PARTNER_ANGLE.
// also measures its side step and ends in the waiting pose
extern "C" void BattleActorSetStart(Fighter__53 *ACTOR, s32 SUPPORTS, f32 SIDE) {
  f32 MATRIX[3][4];
  Str MOTION;
  Vec__38 PLACE;
  f32 Z1; f32 Y1; f32 X1;
  f32 Z2; f32 Y2; f32 X2;
  f32 Z3; f32 Y3; f32 X3;
  f32 GOAL; f32 START_TRAVEL;
  s32 TICKS;

  { Vec__38 PARTNER = ACTOR->PARTNER->v12(0); GOAL = ACTOR->REACH * SIDE + PARTNER.x; }
  if (ACTOR->FLIES == 0) {
    motion_name(ACTOR, &MOTION, WORD_RUN "_" WORD_GUARD);
    START_TRAVEL = ModelGetMotion(ACTOR->RESOURCE, &MOTION) != NULL ? travel_x(ACTOR, &MOTION) : (0.0f);
    motion_name(ACTOR, &MOTION, WORD_RUN);
    TICKS = (*(s32 (*)(void *, const Str *))&ModelGetLastFrame)(ACTOR->RESOURCE, &MOTION);
    if (TICKS != 0) {
      ACTOR->POSITION.x = SIDE * (ACTOR->MOVE_SPEED * ((f32)TICKS * (f32)ACTOR->RUN_CYCLES)) + GOAL;
      ACTOR->POSITION.x = ACTOR->POSITION.x + START_TRAVEL;
    } else {
      ACTOR->POSITION.x = (20.0f) * SIDE;
    }
  } else {
    motion_name(ACTOR, &MOTION, WORD_RUN);
    ACTOR->POSITION.x = GOAL - travel_x_saved(ACTOR, &MOTION, X1, Y1, Z1);
  }
  if ((u8)SUPPORTS) {
    PLACE = Vec__38(ACTOR->POSITION.x - ACTOR->PARTNER->POSITION.x, (0.0f), (0.0f));
    PSMTXRotRad(MATRIX, 'Y', (0.0174532924f) * (lbl_80376528->PARTNER_ANGLE * SIDE));
    PSMTXMultVec(MATRIX, &PLACE, &PLACE);
    ACTOR->POSITION.x = ACTOR->PARTNER->POSITION.x + PLACE.x;
    ACTOR->POSITION.y = ACTOR->PARTNER->POSITION.y + PLACE.y;
    ACTOR->POSITION.z = ACTOR->PARTNER->POSITION.z + PLACE.z;
    ACTOR->ROTATION.y = lbl_80376528->PARTNER_ANGLE * SIDE + ACTOR->ROTATION.y;
  }
  motion_name(ACTOR, &MOTION, WORD_SIDE_STEP);
  ACTOR->STEP = __fabs(travel_x_saved(ACTOR, &MOTION, X2, Y2, Z2));
  ACTOR->ARRIVED = 0;
  motion_name(ACTOR, &MOTION, WORD_WAIT);
  motion_travel(ACTOR, &MOTION, X3, Y3, Z3);
  set_text__53(&ACTOR->LAST_ACTION, "");
}
#else
static Anim8006387C *motion_of(Actor8011848C *ACTOR, const char *ACTION) {
  StrRaw NAME = {};
  StrAppend(&NAME, &ACTOR->MOTION_PREFIX, 0, (u32)-1);
  StrAppendChars(&NAME, (sptr)ACTION, strlen(ACTION));
  Anim8006387C *MOTION = static_cast<Anim8006387C *>(
      ModelGetMotion(ACTOR->RESOURCE, &NAME));
  port_str_destroy(&NAME, -1);
  return MOTION;
}

// puts the model into the last frame of MOTION and returns how far that has moved it from the actor's own position
static SceneVec3 motion_travel(Actor8011848C *ACTOR, Anim8006387C *MOTION) {
  if (MOTION == NULL) return {0.0f, 0.0f, 0.0f};
  const SceneVec3 PLACE = ACTOR->POSITION;
  ACTOR->POSITION = {0.0f, 0.0f, 0.0f};
  ACTOR->NODE->ANIMATION = MOTION;
  ACTOR->NODE->CHILD = NULL;
  ACTOR->v1();
  port_gnode_set_frame(ACTOR->NODE, -1.0f);
  ActorUpdateMatrices(ACTOR->NODE);
  const SceneVec3 TRAVEL = ACTOR->v12(0);
  ACTOR->POSITION = PLACE;
  return TRAVEL;
}

#pragma push
#pragma force_active on
// where it stands when the fight begins: as far away as its run motions carry it, so that it arrives in front of its
// partner. SIDE is 1 on the right and -1 on the left. a supporter stands turned around the partner by PARTNER_ANGLE.
// also measures its side step and ends in the waiting pose
extern "C" void BattleActorSetStart(Actor8011848C *ACTOR, s32 SUPPORTS, f32 SIDE) {
  Actor8011848C *PARTNER = ACTOR->PARTNER;
  const f32 GOAL = ACTOR->REACH * SIDE + PARTNER->v12(0).x;
  if (ACTOR->FLIES == 0) {
    const f32 START_TRAVEL = motion_travel(ACTOR, motion_of(ACTOR, WORD_RUN "_" WORD_GUARD)).x;
    Anim8006387C *RUN = motion_of(ACTOR, WORD_RUN);
    const s32 TICKS = RUN == NULL ? 0 : RUN->LAST_FRAME;
    ACTOR->POSITION.x = TICKS != 0
        ? SIDE * (ACTOR->MOVE_SPEED * ((f32)TICKS * (f32)ACTOR->RUN_CYCLES)) + GOAL + START_TRAVEL
        : 20.0f * SIDE;
  } else {
    ACTOR->POSITION.x = GOAL - motion_travel(ACTOR, motion_of(ACTOR, WORD_RUN)).x;
  }
  if ((u8)SUPPORTS) {
    const f32 ANGLE = lbl_80376528->PARTNER_ANGLE * SIDE;
    f32 MATRIX[3][4];
    PSMTXRotRad(MATRIX, 'Y', 0.0174532924f * ANGLE);
    Vec POINT = {ACTOR->POSITION.x - PARTNER->POSITION.x, 0.0f, 0.0f};
#ifdef PORT_AURORA
    PSMTXMultVec(MATRIX, &POINT, &POINT);
#else
    (*(void (*)(const f32 (*)[4], const Vec *, Vec *))&PSMTXMultVec)(MATRIX, &POINT, &POINT);
#endif
    ACTOR->POSITION.x = PARTNER->POSITION.x + POINT.x;
    ACTOR->POSITION.y = PARTNER->POSITION.y + POINT.y;
    ACTOR->POSITION.z = PARTNER->POSITION.z + POINT.z;
    ACTOR->ROTATION.y += ANGLE;
  }
  ACTOR->STEP = __fabs(motion_travel(ACTOR, motion_of(ACTOR, WORD_SIDE_STEP)).x);
  ACTOR->ARRIVED = 0;
  motion_travel(ACTOR, motion_of(ACTOR, WORD_WAIT));
  StrAssignChars(&ACTOR->LAST_ACTION, (sptr)"", strlen(""));
}
#endif
#pragma pop
#pragma pop
#pragma force_active off
#pragma pop

/* tu file BattleActorMoveTo */
#pragma push
#ifdef __MWERKS__
void SceneWidgetMoveTo(void *SCENE, const Vec3 *TARGET, f32 SPEED, f32 ACCELERATION);
#endif

#pragma force_active on
// the slot that moves it to TARGET. a run ends with its last cycle, not when it comes there
#ifdef __MWERKS__
void BattleActorMoveTo(u8 *OBJECT, Vec3 TARGET, f32 SPEED, f32 ACCELERATION) {
  Vec3 SNAPSHOT = TARGET;
  SceneWidgetMoveTo(OBJECT, &SNAPSHOT, SPEED, ACCELERATION);
  if (((Actor8011848C *)OBJECT)->RUNNING != 0) {
    ((Actor8011848C *)OBJECT)->BASE.SCENE.MOVE_TICKS = ((Actor8011848C *)OBJECT)->BASE.MOTION_TICKS * ((Actor8011848C *)OBJECT)->RUN_CYCLES;
  }
}
#else
void BattleActorMoveTo(Actor8011848C *ACTOR, const SceneVec3 *TARGET, f32 SPEED, f32 ACCELERATION) {
  SceneWidgetMoveTo(ACTOR, TARGET, SPEED, ACCELERATION);
  if (ACTOR->RUNNING != 0) ACTOR->MOVE_TICKS = ACTOR->MOTION_TICKS * ACTOR->RUN_CYCLES;
}
#endif
#pragma pop

/* tu file BattleActorUpdate */
#pragma push
#pragma cplusplus on
// merged into the whole unit the helper bodies pass the default inline size limit
#pragma inline_max_size(1024)

struct V3__55 : Vec {
  V3__55(f32 a, f32 b, f32 c) { z = c; y = b; x = a; }
  V3__55(const V3__55 &o) { x = o.x; y = o.y; z = o.z; }
  ~V3__55() {}
  V3__55 &operator=(const Vec &o) {
    x = o.x;
    y = o.y;
    z = o.z;
    return *this;
  }
};
#include "game/gxcolor.h"

extern "C" {
s32 ActorWidgetUpdate(void *ACTOR);
#ifdef __MWERKS__
Vec SceneWidgetUpdateDirection(Fighter *ACTOR);
#endif
void WidgetHide(void *WIDGET);
void BattleWeaponStartTrail(void *WEAPON);
void ActorWidgetEndTrail(void *ACTOR);
void *ActorWidgetStartTrail(void *ACTOR, void *FROM_JOINT, void *TO_JOINT, u8 FADES);
void TrajectSetColor(void *TRAIL, GXColor COLOR);
}
#ifdef __MWERKS__
extern "C" {
Str BattleWeaponGetDamageEffect(void *WEAPON);
}
#else
#include "game/battle/battle_weapon_record.h"
#endif
extern "C" {
#ifdef PORT_GAME_SDK
void PSVECSubtract(const Vec *, const Vec *, Vec *);
int strcmp(const char *, const char *);
#endif
}

#pragma opt_common_subs off
#ifdef __MWERKS__
static inline s32 cmp__55(const Str &STRING, const char *WORD) {
  u32 L = strlen(WORD);
  return StrCompare(&STRING, 0, STRING.a, WORD, L);
}

static inline f32 gap(Fighter *ACTOR, Fighter *OTHER) {
  if (OTHER == NULL) {
    return (0.0f);
  }
  V3__55 P1((0.0f), (0.0f), (0.0f));
  V3__55 P2((0.0f), (0.0f), (0.0f));
  P1 = ACTOR->v12(0);
  V3__55 FROM(P1);
  P2 = OTHER->v12(0);
  V3__55 TO(P2);
  return (*(f32 (*)(const Vec *, const Vec *))&PSVECDistance)(&FROM, &TO);
}

// the two never come closer than 0.8 of its reach
static inline void keep_clear(Fighter *ACTOR) {
  f32 GAP = gap(ACTOR, ACTOR->PARTNER);
  f32 MINIMUM = (0.800000012f) * ACTOR->REACH;
  if (GAP < MINIMUM) {
    f32 MISSING = MINIMUM - GAP;
    Vec PARTNER = ACTOR->PARTNER->v12(0);
    if (ACTOR->POSITION.x < PARTNER.x) {
      ACTOR->POSITION.x = ACTOR->POSITION.x - MISSING;
    } else {
      ACTOR->POSITION.x = ACTOR->POSITION.x + MISSING;
    }
  }
}

static inline void keep_within(Fighter *ACTOR, Vec &CENTER, f32 LIMIT) {
  Vec PLACE;
  PLACE.x = ACTOR->POSITION.x;
  PLACE.y = (0.0f);
  PLACE.z = ACTOR->POSITION.z;
  if ((*(f32 (*)(const Vec *, const Vec *))&PSVECDistance)(&CENTER, &PLACE) > LIMIT) {
    PSVECSubtract(&PLACE, &CENTER, &PLACE);
    PSVECNormalize(&PLACE, &PLACE);
    PSVECScale(&PLACE, &PLACE, LIMIT);
    PSVECAdd(&CENTER, &PLACE, &PLACE);
    ACTOR->POSITION.x = PLACE.x;
    ACTOR->POSITION.z = PLACE.z;
  }
}

// the stage is a circle around its middle
static inline void keep_on_stage(Fighter *ACTOR) {
  Vec CENTER((0.0f), (0.0f), (0.0f));
  f32 LIMIT = lbl_80376528->WALL_DISTANCE;
  keep_within(ACTOR, CENTER, LIMIT);
}

static inline void footstep(Fighter *ACTOR) {
  Vec PLACE((0.0f), (0.0f), (0.0f));
  if ((u8)ActorWidgetHasMark(ACTOR, MOTION_KEY_FOOTSTEP)) {
    PLACE = ACTOR->v12(0);
    BattleActorFootstep((u8 *)ACTOR, (Vec__7 *)&PLACE);
  }
}

struct WeaponSnapshot {
  void *VALUE;
  WeaponSnapshot(void *WEAPON) : VALUE(WEAPON) {}
};
#endif

#pragma force_active on
#ifdef __MWERKS__
// the update slot, one tick of a fighter: follows its motion with the next one, plays the marks on the frame, shows the
// trail of the weapon and the effect of a blow, and keeps it on the stage and away from its partner
extern "C" void BattleActorUpdate(Fighter *ACTOR) {
  Vec PLACE((0.0f), (0.0f), (0.0f));

  ActorWidgetUpdate(ACTOR);
  SceneWidgetUpdateDirection(ACTOR);
  // it has flown off
  if (!ActorWidgetIsPlaying(ACTOR) && ACTOR->LEAVING) {
    WidgetHide(ACTOR);
    if (ACTOR->WEAPON) {
      WidgetHide(ACTOR->WEAPON);
    }
    ACTOR->LEAVING = 0;
    ACTOR->v7((0.0f), (10.0f), (0.0f));
  }
  // the next motion. every other one ends in the stance
  if (!ActorWidgetIsPlaying(ACTOR) && cmp__55(TEXT(ACTOR->NEXT_ACTION), "") != 0) {
    if (cmp__55(TEXT(ACTOR->NEXT_ACTION), WORD_GUARD) == 0) {
      ACTOR->BLENDS = 1;
      BattleActorPlayMotion((u8 *)ACTOR, StrChars(&TEXT(ACTOR->NEXT_ACTION)), ACTOR->BLEND_TIME_STAND, 1, 1);
      (*(Str *(*)(void *, const Str &, u32, u32))&StrAssign)(&ACTOR->LAST_ACTION, TEXT(ACTOR->NEXT_ACTION), 0, -1);
      assign__38(&TEXT(ACTOR->NEXT_ACTION), "");
    } else {
      ACTOR->BLENDS = 1;
      BattleActorPlayMotion((u8 *)ACTOR, StrChars(&TEXT(ACTOR->NEXT_ACTION)), ACTOR->BLEND_TIME, 0, 1);
      assign__38(&TEXT(ACTOR->NEXT_ACTION), WORD_GUARD);
    }
    ACTOR->KEEPS_CLEAR = 0;
  }
  BattleActorPlayMarks(ACTOR);

  // the trail of the weapon and of an arrow, a mage has one at the hand
  if (ACTOR->WEAPON && BattleWeaponGetType(ACTOR->WEAPON) != WEAPON_TYPE_MAGIC) {
    s32 KEY;
    switch (BattleWeaponGetType(ACTOR->WEAPON)) {
    case WEAPON_TYPE_SWORD:
      KEY = MOTION_KEY_TRAIL_SWORD;
      break;
    case WEAPON_TYPE_LANCE:
    case WEAPON_TYPE_JAVELIN:
      KEY = MOTION_KEY_TRAIL_LANCE;
      break;
    case WEAPON_TYPE_AXE:
    case WEAPON_TYPE_HAND_AXE:
      KEY = MOTION_KEY_TRAIL_AXE;
      break;
    case WEAPON_TYPE_BOW:
      KEY = MOTION_KEY_TRAIL_BOW;
      break;
    default:
      KEY = MOTION_KEY_TRAIL_SWORD;
      break;
    }
    if ((u8)ActorWidgetHasMark(ACTOR, KEY)) {
      BattleWeaponStartTrail(ACTOR->WEAPON);
    }
    if ((u8)ActorWidgetHasMark(ACTOR, MOTION_KEY_TRAIL_END)) {
      ActorWidgetEndTrail(ACTOR->WEAPON);
    }
    if (ACTOR->ARROW) {
      if ((u8)ActorWidgetHasMark(ACTOR, MOTION_KEY_TRAIL_ARROW)) {
        BattleWeaponStartTrail(ACTOR->ARROW);
      }
      if ((u8)ActorWidgetHasMark(ACTOR, MOTION_KEY_TRAIL_END)) {
        ActorWidgetEndTrail(ACTOR->ARROW);
      }
    }
  } else if (ACTOR->WEAPON && BattleWeaponGetType(ACTOR->WEAPON) == WEAPON_TYPE_MAGIC) {
    if ((u8)ActorWidgetHasMark(ACTOR, MOTION_KEY_TRAIL_ARROW)) {
      void *TRAIL = ActorWidgetStartTrail(ACTOR, "ex1", "ex2", 0);
      if (TRAIL) {
        GXColor COLOR = lbl_80378518;
        TrajectSetColor(TRAIL, COLOR);
      }
    }
    if ((u8)ActorWidgetHasMark(ACTOR, MOTION_KEY_TRAIL_END)) {
      ActorWidgetEndTrail(ACTOR);
    }
  }

  // the effect of the blow it took: a plain or a strong hit, or the one of the weapon that hit it
  Str EFFECT;
  if (ACTOR->HURT_WAIT > 0) {
    ACTOR->HURT_WAIT--;
  }
  if (ACTOR->HURT_WAIT == 0) {
    if (ACTOR->HURT_BY == MOTION_NONE) {
      assign__38(&EFFECT, "EID_K_ATTACK");
    } else {
      if (ACTOR->HURT_BY != MOTION_ATTACK) {
        assign__38(&EFFECT, "EID_K_SP_ATTACK");
      } else {
        assign__38(&EFFECT, "EID_K_ATTACK");
      }
      WeaponSnapshot SNAPSHOT(ACTOR->PARTNER->WEAPON);
      if (SNAPSHOT.VALUE) {
        s32 HAS_EFFECT = cmp__55(BattleWeaponGetDamageEffect(SNAPSHOT.VALUE), "");
        if (HAS_EFFECT != 0 && (BattleWeaponGetStyle(SNAPSHOT.VALUE) == WEAPON_STYLE_THROW || ACTOR->DISTANCE == 1)) {
          (*(Str *(*)(Str *, const Str &, u32, u32))&StrAssign)(&EFFECT, BattleWeaponGetDamageEffect(SNAPSHOT.VALUE), 0, -1);
        }
      }
    }
    PLACE = ACTOR->v12(0);
    PLACE.y = (0.0f);
    LAYOUT_OF(ACTOR)->v5(new Unit(LAYOUT_OF(ACTOR), Str("eff"), EFFECT, PLACE, SceneWidgetGetRotation(ACTOR)));
    ACTOR->HURT_WAIT = -1;
  }

  // the run is over, its motion ends with this cycle
  if (ACTOR->RUNNING && !(u8)ACTOR->v16()) {
    ACTOR->LOOPS = 0;
    ACTOR->RUNNING = 0;
  }
  keep_on_stage(ACTOR);
  if (!(u8)ACTOR->v16() && ACTOR->KEEPS_CLEAR) {
    keep_clear(ACTOR);
  } else if (strcmp(StrChars(&TEXT(ACTOR->LAST_ACTION)), WORD_SIDE_STEP) == 0 || strcmp(StrChars(&TEXT(ACTOR->LAST_ACTION)), WORD_RUN) == 0) {
    keep_clear(ACTOR);
  }
  footstep(ACTOR);
  if (cmp__55(TEXT(ACTOR->MODEL_NAME), "reng") == 0) {
    ACTOR->v12(0);
  }
}
#else
#include "game/widget/scene_widget_literals.h"

void Actor8011848C::v3(void *CONTEXT) {
  if (NODE != NULL) {
    BattleBlendUpdate(NODE);
  }
  Actor800E68A4::v3(CONTEXT);
}

// one tick of a fighter: follows its motion with the next one, plays the marks on the frame, shows the trail of the
// weapon and the effect of a blow, and keeps it on the stage and away from its partner
void Actor8011848C::v0() {
  Actor800E68A4::v0();
  f32 MATRIX[3][4];
  Vec FORWARD = {0.0f, 0.0f, lbl_80378210};
  PSMTXRotRad(MATRIX, 'Y', ROTATION.y * lbl_80378214);
  (*(void (*)(const f32 (*)[4], const Vec *, Vec *))&PSMTXMultVec)(MATRIX, &FORWARD, &FORWARD);
  DIRECTION = {FORWARD.x, FORWARD.y, FORWARD.z};

  // it has flown off
  if (!PLAYING && LEAVING) {
    SHOW = 0;
    if (WEAPON != NULL) WEAPON->SHOW = 0;
    LEAVING = 0;
    v7(0.0f, 10.0f, 0.0f);
  }
  // the next motion. every other one ends in the stance
  if (!PLAYING && NEXT_ACTION.size != 0) {
    const char *GUARD = WORD_GUARD;
    BLENDS = 1;
    if (StrCompare(&NEXT_ACTION, 0, NEXT_ACTION.size, GUARD, strlen(GUARD)) == 0) {
      BattleActorPlayMotion(reinterpret_cast<u8 *>(this), NEXT_ACTION.data, BLEND_TIME_STAND, 1, 1);
      StrAssignChars(&LAST_ACTION, (sptr)NEXT_ACTION.data, NEXT_ACTION.size);
      StrAssignChars(&NEXT_ACTION, (sptr)"", 0);
    } else {
      BattleActorPlayMotion(reinterpret_cast<u8 *>(this), NEXT_ACTION.data, BLEND_TIME, 0, 1);
      StrAssignChars(&NEXT_ACTION, (sptr)GUARD, strlen(GUARD));
    }
    KEEPS_CLEAR = 0;
  }
  BattleActorPlayMarks(this);

  // the trail of the weapon and of an arrow, a mage has one at the hand
  if (WEAPON != NULL) {
    const s32 TYPE = BattleWeaponGetType(WEAPON);
    if (TYPE == WEAPON_TYPE_MAGIC) {
      if (ActorWidgetHasMark(this, MOTION_KEY_TRAIL_ARROW)) {
        void *TRAIL = ActorWidgetStartTrail(this, const_cast<char *>("ex1"), const_cast<char *>("ex2"), 0);
        if (TRAIL != NULL) TrajectSetColor(TRAIL, lbl_80378518);
      }
      if (ActorWidgetHasMark(this, MOTION_KEY_TRAIL_END)) ActorWidgetEndTrail(this);
    } else {
      s32 KEY = MOTION_KEY_TRAIL_SWORD;
      if (TYPE == WEAPON_TYPE_LANCE || TYPE == WEAPON_TYPE_JAVELIN) KEY = MOTION_KEY_TRAIL_LANCE;
      if (TYPE == WEAPON_TYPE_AXE || TYPE == WEAPON_TYPE_HAND_AXE) KEY = MOTION_KEY_TRAIL_AXE;
      if (TYPE == WEAPON_TYPE_BOW) KEY = MOTION_KEY_TRAIL_BOW;
      if (ActorWidgetHasMark(this, KEY)) BattleWeaponStartTrail(WEAPON);
      if (ActorWidgetHasMark(this, MOTION_KEY_TRAIL_END)) ActorWidgetEndTrail(WEAPON);
      if (ARROW != NULL) {
        if (ActorWidgetHasMark(this, MOTION_KEY_TRAIL_ARROW)) BattleWeaponStartTrail(ARROW);
        if (ActorWidgetHasMark(this, MOTION_KEY_TRAIL_END)) ActorWidgetEndTrail(ARROW);
      }
    }
  }

  // the effect of the blow it took: a plain or a strong hit, or the one of the weapon that hit it
  if (HURT_WAIT > 0) --HURT_WAIT;
  if (HURT_WAIT == 0) {
    const char *PLAIN = HURT_BY != MOTION_ATTACK && HURT_BY != MOTION_NONE ? "EID_K_SP_ATTACK" : "EID_K_ATTACK";
    Str EFFECT(PLAIN);
    if (HURT_BY != MOTION_NONE && PARTNER->WEAPON != NULL) {
      StrRaw OWN;
      BattleWeaponGetDamageEffect(&OWN, PARTNER->WEAPON);
      if (OWN.size != 0 && (BattleWeaponGetStyle(PARTNER->WEAPON) == WEAPON_STYLE_THROW || DISTANCE == 1)) {
        StrAssignChars(&EFFECT, (sptr)OWN.data, OWN.size);
      }
      port_str_destroy(&OWN, -1);
    }
    SceneVec3 LOCATION = v12(0);
    LOCATION.y = 0.0f;
    battle_popup(this, EFFECT, LOCATION);
    HURT_WAIT = -1;
  }

  // the run is over, its motion ends with this cycle
  const bool MOVING = (u8)v16() != 0;
  if (RUNNING && !MOVING) {
    LOOPS = 0;
    RUNNING = 0;
  }
  // the stage is a circle around its middle
  Vec FLAT = {POSITION.x, 0.0f, POSITION.z};
  const Vec CENTER = {0.0f, 0.0f, 0.0f};
  const f32 LIMIT = lbl_80376528->WALL_DISTANCE;
  const f32 DISTANCE = (*(f32 (*)(const Vec *, const Vec *))&PSVECDistance)(&CENTER, &FLAT);
  if (DISTANCE > LIMIT) {
    const f32 SCALE = LIMIT / DISTANCE;
    POSITION.x *= SCALE;
    POSITION.z *= SCALE;
  }
  // the two never come closer than 0.8 of its reach
  const char *LAST_NAME = LAST_ACTION.data != NULL ? LAST_ACTION.data : "";
  if ((!MOVING && KEEPS_CLEAR) || strcmp(LAST_NAME, WORD_SIDE_STEP) == 0 || strcmp(LAST_NAME, WORD_RUN) == 0) {
    const SceneVec3 HERE = v12(0);
    const SceneVec3 THERE = PARTNER->v12(0);
    const Vec FIRST = {HERE.x, HERE.y, HERE.z};
    const Vec SECOND = {THERE.x, THERE.y, THERE.z};
    const f32 GAP = (*(f32 (*)(const Vec *, const Vec *))&PSVECDistance)(&FIRST, &SECOND);
    const f32 MINIMUM = 0.800000012f * REACH;
    if (GAP < MINIMUM) POSITION.x += POSITION.x < THERE.x ? GAP - MINIMUM : MINIMUM - GAP;
  }
  if (ActorWidgetHasMark(this, MOTION_KEY_FOOTSTEP)) {
    const SceneVec3 LOCATION = v12(0);
    Vec__7 POSITION_COPY = {LOCATION.x, LOCATION.y, LOCATION.z};
    BattleActorFootstep(reinterpret_cast<u8 *>(this), &POSITION_COPY);
  }
  if (StrCompare(&MODEL_NAME, 0, MODEL_NAME.size, "reng", 4) == 0) v12(0);
}
#endif
#pragma pop

/* tu file BattleActorDestroy */
#pragma push
#ifdef __MWERKS__
void StrTreeDeleteNodes(StrTree800D6218 *TREE, RbNode *NODE);
#endif
PORT_C_BEGIN
u8 *ActorWidgetDestroy(u8 *ACTOR, s32 FLAGS);
PORT_C_END
#ifdef __MWERKS__
void __dl__FPv(Actor8011848C *ACTOR);

static inline void clear_tree(StrTree800D6218 *TREE) {
  if (TREE != NULL) {
    if (TREE->HEAD.l != NULL) {
      StrTreeDeleteNodes(TREE, TREE->HEAD.l);
    }
  }
}

#pragma push
#pragma force_active on
Actor8011848C *BattleActorDestroy(Actor8011848C *ACTOR, s16 FLAGS) {
  if (ACTOR != NULL) {
    ACTOR->BASE.SCENE.WIDGET.VT = (*(u8 (*)[])&lbl_80299690);
    if (&ACTOR->TEXTURES != NULL) {
      clear_tree(&ACTOR->TEXTURES);
    }
    (*(void (*)(void *, s32))&__dt__3StrFv)(&ACTOR->ACTION, -1);
    (*(void (*)(void *, s32))&__dt__3StrFv)(&ACTOR->NEXT_ACTION, -1);
    (*(void (*)(void *, s32))&__dt__3StrFv)(&ACTOR->LAST_ACTION, -1);
    (*(void (*)(void *, s32))&__dt__3StrFv)(&ACTOR->MOTION_PREFIX, -1);
    ActorWidgetDestroy((u8 *)ACTOR, 0);
    if (FLAGS > 0) {
      __dl__FPv(ACTOR);
    }
  }
  return ACTOR;
}
#else
Actor8011848C::~Actor8011848C() {
  port_str_tree_destroy(&TEXTURES);
  port_str_destroy(&ACTION, -1);
  port_str_destroy(&NEXT_ACTION, -1);
  port_str_destroy(&LAST_ACTION, -1);
  port_str_destroy(&MOTION_PREFIX, -1);
}

PORT_C_ENTRY Actor8011848C *BattleActorDestroy(Actor8011848C *ACTOR, s16 FLAGS) {
  if (FLAGS > 0) {
    delete ACTOR;
  } else if (ACTOR != NULL) {
    ACTOR->~Actor8011848C();
  }
  return ACTOR;
}
#endif
#pragma pop
#pragma pop

/* tu file BattleActorConstruct */
#pragma push
#pragma use_lmw_stmw on

#ifdef __MWERKS__
void ActorWidgetCreateNamed(void *ACTOR, sptr LAYOUT, StrRaw *KIND, sptr LABEL, sptr MODEL, StrRaw *LAYER);
void StrTreeInit(void *TREE, void *COMPARE, void *ALLOCATOR);

#endif

#define STR_INIT(S) \
  (S).size = 0; \
  (S).cap = 0; \
  (S).data = NULL; \
  (S).cap = 0;

#pragma opt_common_subs off
#pragma force_active on
// a fighter without a weapon yet, its motions are the ones for the bare hand ("no_")
#ifdef __MWERKS__
void *BattleActorConstruct(u8 *OBJECT, void *LAYOUT, void *LABEL, void *MODEL, s32 SIDE_INDEX, s32 FACES_LEFT) {
  StrRaw KIND;
  StrRaw LAYER;
  u8 ALLOCATOR1[4];
  u8 ALLOCATOR2[4];
  u8 ALLOCATOR3[4];
  u8 ALLOCATOR4[4];

  ACTOR_TEXT_INIT(&KIND, "Actor", ALLOCATOR1);
  ACTOR_TEXT_INIT(&LAYER, "default", ALLOCATOR2);
  ActorWidgetCreateNamed(OBJECT, (sptr)LAYOUT, &KIND, (sptr)LABEL, (sptr)MODEL, &LAYER);
  __dt__3StrFv(&LAYER, -1);
  __dt__3StrFv(&KIND, -1);
  ((Actor8011848C *)OBJECT)->BASE.SCENE.WIDGET.VT = (*(u8 (*)[])&lbl_80299690);
  STR_INIT(((Actor8011848C *)OBJECT)->MOTION_PREFIX)
  STR_INIT(((Actor8011848C *)OBJECT)->LAST_ACTION)
  STR_INIT(((Actor8011848C *)OBJECT)->NEXT_ACTION)
  STR_INIT(((Actor8011848C *)OBJECT)->ACTION)
  StrTreeInit(&((Actor8011848C *)OBJECT)->TEXTURES, ALLOCATOR4, ALLOCATOR3);
  ((Actor8011848C *)OBJECT)->PARTNER = 0;
  ((Actor8011848C *)OBJECT)->WEAPON = 0;
  ((Actor8011848C *)OBJECT)->ARROW = 0;
  ((Actor8011848C *)OBJECT)->MOVE_SPEED = (0.400000006f);
  ((Actor8011848C *)OBJECT)->REACH = (10.0f);
  ((Actor8011848C *)OBJECT)->JUMPS_ATTACK1 = 0;
  ((Actor8011848C *)OBJECT)->JUMPS_ATTACK2 = 0;
  ((Actor8011848C *)OBJECT)->JUMPS_CRITICAL = 0;
  ((Actor8011848C *)OBJECT)->JUMPS_FATAL = 0;
  ((Actor8011848C *)OBJECT)->JUMPS_MASTERY = 0;
  ((Actor8011848C *)OBJECT)->NEXT_ATTACK = 0;
  ((Actor8011848C *)OBJECT)->HURT_WAIT = -1;
  ((Actor8011848C *)OBJECT)->HURT_BY = 0;
  ((Actor8011848C *)OBJECT)->BLENDS = 0;
  ((Actor8011848C *)OBJECT)->LEAPT = 0;
  ((Actor8011848C *)OBJECT)->RUNNING = 0;
  ((Actor8011848C *)OBJECT)->RUN_CYCLES = 1;
  ((Actor8011848C *)OBJECT)->FLIES = 0;
  ((Actor8011848C *)OBJECT)->AIRBORNE = 0;
  ((Actor8011848C *)OBJECT)->FLIES_OFF = 0;
  ((Actor8011848C *)OBJECT)->MIRROR = FACES_LEFT;
  ((Actor8011848C *)OBJECT)->MIRROR2 = FACES_LEFT;
  ((Actor8011848C *)OBJECT)->ARRIVED = 0;
  ((Actor8011848C *)OBJECT)->STAYS = 0;
  ((Actor8011848C *)OBJECT)->DEAD = 0;
  ((Actor8011848C *)OBJECT)->OWN_CAMERA = 0;
  ((Actor8011848C *)OBJECT)->KEEPS_CLEAR = 0;
  ((Actor8011848C *)OBJECT)->SIDE = SIDE_INDEX;
  ((Actor8011848C *)OBJECT)->STEP = (6.0f);
  ((Actor8011848C *)OBJECT)->HOLDS_POSE = 0;
  ((Actor8011848C *)OBJECT)->LEAVING = 0;
  ((Actor8011848C *)OBJECT)->LARGE = 0;
  ((Actor8011848C *)OBJECT)->DISTANCE = 1;
  StrAssignChars(&((Actor8011848C *)OBJECT)->MOTION_PREFIX, (sptr)"no_", strlen("no_"));
  StrAssignChars(&((Actor8011848C *)OBJECT)->LAST_ACTION, (sptr)"", strlen(""));
  StrAssignChars(&((Actor8011848C *)OBJECT)->NEXT_ACTION, (sptr)"", strlen(""));
  ((Actor8011848C *)OBJECT)->F1D4[3] = 1;
  ((Actor8011848C *)OBJECT)->F1D4[2] = 1;
  ((Actor8011848C *)OBJECT)->F1D4[1] = 1;
  ((Actor8011848C *)OBJECT)->F1D4[0] = 1;
  return OBJECT;
}
#else
static StrRaw actor_name_view(const char *TEXT, u32 LENGTH) {
  const StrRaw VIEW = {LENGTH, LENGTH, const_cast<char *>(TEXT)};
  return VIEW;
}

Actor8011848C::Actor8011848C(ResIface *SOURCE, const StrRaw &LABEL, const StrRaw &MODEL, s32 SIDE_INDEX, s32 FACES_LEFT)
  : ActorAttachment80110B38(SOURCE, actor_name_view("Actor", 5), LABEL, MODEL, actor_name_view("default", 7)),
    ARROW(NULL), MOVE_SPEED(0.4f), REACH(10.0f),
    JUMPS_ATTACK1(0), JUMPS_ATTACK2(0), JUMPS_CRITICAL(0), JUMPS_FATAL(0), JUMPS_MASTERY(0), NEXT_ATTACK(0), STRIKE(0), HURT_BY(0), HURT_WAIT(-1),
    KNOCKBACK(0.0f), MOTION_PREFIX(), LAST_ACTION(), NEXT_ACTION(), ACTION(), BLENDS(0), BLEND_TIME(0), BLEND_TIME_RUN(0), BLEND_TIME_STAND(0),
    LEAPT(0), RUNNING(0), RUN_CYCLES(1), FLIES(0),
    AIRBORNE(0), FLIES_OFF(0), MIRROR(FACES_LEFT), MIRROR2(FACES_LEFT), ARRIVED(0), STAYS(0), DEAD(0), OWN_CAMERA(0), KEEPS_CLEAR(0),
    SIDE(SIDE_INDEX), STEP(6.0f), HOLDS_POSE(0), LEAVING(0), LARGE(0), DISTANCE(1), TEXTURES(), GROUND(0), FOOTSTEPS(0) {
  StrTreeInit(&TEXTURES);
#ifdef FEPOR_RUNTIME
  battle_trace("actor", MODEL.data != NULL ? MODEL.data : "");
#endif
  port_str_init(&MOTION_PREFIX, "no_");
  port_str_init(&LAST_ACTION, "");
  port_str_init(&NEXT_ACTION, "");
  for (s32 i = 0; i < 4; i++) F1D4[i] = 1;
}

PORT_C_ENTRY Actor8011848C *BattleActorConstruct(Actor8011848C *ACTOR, ResIface *SOURCE, const StrRaw *LABEL,
    const StrRaw *MODEL, s32 SIDE_INDEX, s32 FACES_LEFT) {
  return ::new (ACTOR) Actor8011848C(SOURCE, *LABEL, *MODEL, SIDE_INDEX, FACES_LEFT);
}

#endif
#pragma pop

#ifndef __MWERKS__
SceneVec3 Actor8011848C::v12(u8 FULL) {
  Vec ROOT = {POSITION.x, POSITION.y, POSITION.z};
  port_gnode_joint_position(NODE, port_gnode_find_joint(NODE, "root"), &ROOT);
  const bool IN_RANGE = ROOT.x > -1000.0f && ROOT.x < 1000.0f;
  const SceneVec3 RESULT = {IN_RANGE ? ROOT.x : 0.0f, FULL || FLIES ? ROOT.y : 0.0f, IN_RANGE ? ROOT.z : 0.0f};
  return RESULT;
}

SceneVec3 Actor8011848C::v13() {
  Vec CAMERA;
  if (!port_gnode_joint_position(NODE, port_gnode_find_joint(NODE, "cam"), &CAMERA)) {
    return v12(0);
  }
  if (!(CAMERA.x > -1000.0f && CAMERA.x < 1000.0f)) return SceneVec3();
  const SceneVec3 RESULT = {CAMERA.x, CAMERA.y, CAMERA.z};
  return RESULT;
}

void Actor8011848C::v14(const SceneVec3 *TARGET, f32 SPEED, f32 ACCELERATION) {
  BattleActorMoveTo(this, TARGET, SPEED, ACCELERATION);
}
#endif
