#include "m2c/m2c_prelude.h"
#include "game/widget/list_box_vtbl.h"
#include "game/debug/battle_preview_open.h"
#include "game/proto/scene_actor_functions.h"
#include "game/system/proc_record.h"
#include "game/proto/menu_and_prompt_slots.h"
#ifndef __MWERKS__
#include "game/battle/battle_weapon_record.h"
#include "game/battle/battle_actor_record.h"
#include "game/widget/model_widget.h"
#include "game/widget/layout_record.h"
#include "game/widget/camera_widget.h"
#include "game/battle/battle_terrain_record.h"
#include "game/proto/battle_terrain.h"
#endif
#include "game/game_new.h"
#include "game/system/cache_flags.h"
#include "game/model/motion_keys.h"
#include "game/widget/list_box_record.h"
#include "game/widget/drop_box_record.h"
#include "game/proto/debug_functions.h"
#include "game/proto/map_functions.h"
#include "game/proto/map_functions_apart.h"
#include "game/proto/widget_functions.h"
#include "game/proto/proc.h"
#include "game/proto/file_cache.h"
#include "game/proto/GCamera.h"
#include "game/proto/item_draw.h"
#include "game/proto/battle_preview.h"
#include "game/proto/layout.h"
#include "game/proto/battle_param_init.h"
#include "game/proto/drop_box.h"
#include "game/gfx/light_fog.h"
#include "game/battle/battle_params.h"
#include "game/debug/class_window.h"
#include "game/debug/anime_window.h"
#include "game/debug/battle_window.h"
#include "game/debug/anime_control_window.h"
#include "game/debug/tag_window.h"
#include "game/debug/weapon_window.h"
#include "game/debug/texture_window.h"
#include "game/debug/scenery_window.h"
#include "game/debug/effect_window.h"
#include "game/system/pad_record.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
// the strings before those of this file, in the original's order. the function itself is stripped
static void tu_pool_lbl_8027A458(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "Terminate";
  P[5] = "Skip";
  P[6] = "Opened";
  P[7] = "Mine";
  P[8] = "Fragile";
  P[9] = "Unused";
  P[10] = "Torch";
  P[11] = "Shooter";
  P[12] = "Unused2";
  P[13] = "Pit";
  P[14] = "Rock";
  P[15] = "Tmp";
  P[16] = "DoorOpened";
  P[17] = "RoofOpened";
  P[18] = "TBoxOpened";
  P[19] = "VillageVisited";
  P[20] = "VillageDestroyed";
  P[21] = "FalledPit";
  P[22] = "FalledRock";
  P[23] = "Animated";
  P[24] = "Hide";
  P[25] = "E_BattlePreview";
  P[26] = "_b.tpl";
  P[27] = ".tpl";
  P[28] = "arrow";
  P[29] = "Desktop";
  P[30] = "desktop";
  P[31] = "cam0";
  P[32] = "camChara0";
  P[33] = "TEXT";
  P[34] = "class";
  P[35] = "EffectList";
  P[36] = "TerrainList";
  P[37] = "SkyList";
  P[38] = "\202\310\202\265";
  P[39] = "";
  P[40] = "zdbx/";
  P[41] = "_tag.dbx";
  P[42] = "w";
  P[43] = "\012";
  P[44] = "{\012";
  P[45] = "\011class\011MotionTag\015\012";
  P[46] = "\011name\011%s\015\012";
  P[47] = "\011motion\011%s\015\012";
  P[48] = "\011frame\011%d\015\012";
  P[49] = "}\015\012";
  P[50] = "\134\015\012";
  P[51] = "test";
  P[52] = "amr1";
  P[53] = "zu/";
  P[54] = "/";
  P[55] = "Actor";
  P[56] = "sky0";
  P[57] = "Model";
  P[58] = "sky";
  P[59] = "zbg/";
  P[60] = "anime";
  P[61] = "default";
  P[62] = "BattleTerrain";
  P[63] = "bg";
  P[64] = "Weapon";
  P[65] = "weapon0";
  P[66] = "no";
  P[67] = "xwp/";
  P[68] = ".dbx";
  P[69] = "chara0";
  P[70] = "_prm.dbx";
  P[71] = "_";
  P[72] = ".cmp";
  P[73] = ".pak";
  P[74] = "ztool/";
  P[75] = "system.dbx";
  P[76] = "preview.dbx";
  P[77] = "lensflare.dbx";
  P[78] = "classList.dbx";
  P[79] = "weaponList.dbx";
  P[80] = "bgList.dbx";
  P[81] = "effectList.dbx";
  P[82] = "BattlePreview\012";
  P[83] = "string compare: pos > len\012";
  P[84] = "basic_string::assign pos out of range";
  P[85] = "basic_string::append pos out of range";
  P[86] = "string constructor: n > max_size\012";
  P[87] = "vector::insert length error\012";
  P[88] = "Memory allocation failure";
  P[89] = "basic_string::length error.  Resizing out of range\012";
  P[90] = "basic_string::replace pos out of range\012";
  P[91] = "basic_string::length error\012";
}

#pragma cplusplus on
#include "game/proto/actor_widget.h"
#include "game/proto/list_box.h"
#include "game/proto/tool_win_create.h"
#include "game/debug/battle_preview_pointer.h"
#include "game/debug/battle_preview_script.h"
#include "game/mtx.h"
#include "game/debug/battle_preview_record.h"
#include "game/battle/battle_actor_record.h"
#include "game/battle/battle_weapon_record.h"
#include "game/widget/texdb_class_views.h"
#include "game/battle/ui_ifaces.h"
#include "game/vec3.h"
#ifndef __MWERKS__
#include "game/debug/preview_controls.h"
#include "game/battle/battle_effect_record.h"
#include "game/str_lifecycle.h"
#include "game/proto/debug_functions.h"
#include "game/proto/debug_functions_apart.h"
#include "game/proto/widget_functions.h"
#include "game/proto/scene_model.h"
#include "game/proto/battle_win.h"
#include "game/proto/anime_control.h"
#include "game/proto/tag_win.h"
#ifdef PORT_AURORA
#include <new>
#else
inline void *operator new(PORT_SIZE_T, void *STORAGE) { return STORAGE; }
#endif
#endif

// the battle preview (E_BattlePreview), a tool of the developers behind label 4 of the game controller's script. what it shows, a
// model with an animation, a weapon, a terrain and an effect, comes from lists in "zdbx/". its windows are in the files before this one

#ifdef __MWERKS__
typedef UiCam PreviewCamera;
typedef UiCam PreviewActor;
#else
typedef Widget800E9CB0 PreviewCamera;
#endif

// a vector that starts at 0, as the constructor of an effect takes two
struct Vec3Zero {
  f32 x, y, z;
  Vec3Zero() { x = y = z = 0.0f; }
};

PORT_MW_C void BattleActorPlayMotion(u8 *ACTOR, const char *NAME, s32 TICKS, s32 LOOP, s32 KEEP);
extern "C" {
#ifdef PORT_GAME_SDK
u32 strlen(const char *TEXT);
char *strncpy(char *TO, const char *FROM, u32 LENGTH);
void PSMTXRotRad(Mtx MATRIX, char AXIS, f32 ANGLE);
void PSMTXMultVec(const Mtx MATRIX, const Vec *FROM, Vec *TO);
#endif
s32 LayoutSelectCamera(void *LAYOUT, void *NAME);
PreviewCamera *LayoutFindCamera(void *LAYOUT, Str *NAME);
f32 SceneCameraGetDistance(PreviewCamera *CAMERA);
void SceneCameraSetDistance(PreviewCamera *CAMERA, f32 DISTANCE);
char *BattleWeaponGetMotionName(const Weapon8019B8E4 *WEAPON);
void BattleActorTakeWeapon(Actor8011848C *ACTOR, Weapon8019B8E4 *WEAPON);
s32 BattleActorGetWeaponStyle(void *ACTOR);
s32 BattleActorGetWeaponType(void *ACTOR);
void BattleActorShoot(void *ACTOR);
void BattleArchiveRelease(void **ARCHIVE);
void BattleQueueScreenPasses(void);
void BattleSubClose(void);
void BattleSubOpen(void);
void BattleEntry(Proc802B0BB8 *PARENT);
void ClassChangeEntry(Proc802B0BB8 *PARENT);
void StrVectorInsert(VecStr800CA9F0 *VECTOR, StrRaw *POSITION, u32 COUNT, StrRaw *VALUE);
void *PreviewLoadMotions(BattlePreview *PREVIEW, Str *MODEL, Weapon8019B8E4 *WEAPON);
#ifdef __MWERKS__
void *__nw__FUl(u32 SIZE);
Str StrCopy(const Str &TEXT);
Str StrConcat(const Str &FIRST, const Str &SECOND);
Str StrConcatChars(const Str &TEXT, const char *MORE);
Str StrConcatToChars(const char *FIRST, const Str &SECOND);
void *StrAssignChars(void *TEXT, sptr FROM, u32 LENGTH);
void *StrAppendChars(void *TEXT, sptr MORE, u32 LENGTH);
StrRaw *StrAppend(StrRaw *TEXT, const StrRaw *MORE, u32 START, u32 LENGTH);
StrBytes *StrAssign(StrBytes *TEXT, const StrBytes *FROM, u32 START, u32 LENGTH);
s32 StrCompare(const void *TEXT, u32 START, u32 LENGTH, const char *WITH, u32 WITH_LENGTH);
void WordVectorInsert(void *VECTOR, u32 *POSITION, u32 COUNT, const u32 *VALUE);
void BattleArchiveLoad(s32 *ARCHIVE);
Vec SceneWidgetGetPosition(PreviewCamera *CAMERA);
Vec SceneWidgetGetDirection(PreviewCamera *CAMERA);
Vec SceneWidgetGetRotation(PreviewCamera *CAMERA);
Layout800E8D50 *LayoutConstruct(void *LAYOUT, s32 CONTEXT, const Str &FILE);
void LayoutAddFile(void *LAYOUT, const Str &FILE);
void *ModelCreate(void *MODEL, Layout800E8D50 *LAYOUT, const Str &NAME, Str *FILE);
void ModelAddMotion(void *MODEL, const Str &NAME, Str *FOLDER);
void *TerrainNew(void *TERRAIN, Layout800E8D50 *LAYOUT, const Str &NAME, const Str &FOLDER);
void *__ct__4UnitFP3MgrRC3StrRC3Str3Vec3Vecl(void *EFFECT, Layout800E8D50 *LAYOUT, const Str &NAME, const Str &FILE,
  Vec3Zero PLACE, Vec3Zero TURN, s32 SIDE);
Actor8011848C *ActorWidgetCreateNamed(void *ACTOR, Layout800E8D50 *LAYOUT, const Str &CLASS, const Str &NAME, const Str &MODEL, const Str &LAYER);
void ActorWidgetStartMotion(void *ACTOR, const char *NAME, u8 LOOP, u8 KEEP, u8 BLEND, s32 TICKS, f32 SPEED);
s32 ActorWidgetSetTag(Actor8011848C *ACTOR, const StrRaw *NAME, const StrRaw *MOTION, s32 FRAME);
s32 ActorWidgetHasMark(void *ACTOR, s32 MARK);
Actor8011848C *BattleActorConstruct(void *ACTOR, Layout800E8D50 *LAYOUT, const Str &NAME, const Str &MODEL, s32 SIDE, s32 FACES_LEFT);
void BattleActorReadParam(Actor8011848C *ACTOR, const Str &PATH);
void BattleActorSetColors(Actor8011848C *ACTOR, u32 ARMY, const Str &PERSON, const Str &MODEL);
void BattleActorSetMotionPrefix(Actor8011848C *ACTOR, const Str &PREFIX);
// the windows
void ToolWinUpdate(void *WINDOW);
void ToolWinBlur(void *WINDOW);
void ToolWinFocus(void *WINDOW);
void ClassWinAdd(G80375B40 *SCREEN, const StrBytes *NAME);
void WeaponWinAddName(G80375C70 *SCREEN, const StrBytes *NAME);
void EffectWinAdd(G80375E50 *SCREEN, const StrBytes *NAME);
s32 ListBoxGetNames(s32 LIST);
void AnimeControlUpdate(G80375B70 *WINDOW, s32 ARG1);
void *PreviewWinCreate(void *WINDOW, Layout800E8D50 *LAYOUT, s32 X, s32 Y);
void *ClassWinCreate(void *WINDOW, Layout800E8D50 *LAYOUT, s32 X, s32 Y);
void *AnimeWinCreate(void *WINDOW, Layout800E8D50 *LAYOUT, s32 X, s32 Y);
void *AnimeControlCreate(void *WINDOW, Layout800E8D50 *LAYOUT, s32 X, s32 Y);
void *TagWinInit(void *WINDOW, Layout800E8D50 *LAYOUT, s32 X, s32 Y);
void *BattleWinCreate(void *WINDOW, Layout800E8D50 *LAYOUT, s32 X, s32 Y);
void *WeaponWinCreate(void *WINDOW, Layout800E8D50 *LAYOUT, s32 X, s32 Y);
void *TextureWinCreate(void *WINDOW, Layout800E8D50 *LAYOUT, s32 X, s32 Y);
void *SceneryWinCreate(void *WINDOW, Layout800E8D50 *LAYOUT, s32 X, s32 Y);
void *EffectWinCreate(void *WINDOW, Layout800E8D50 *LAYOUT, s32 X, s32 Y);
#else
void port_class_change_resource(void **ARCHIVE);
void BattleActorSetMotionPrefix(Actor8011848C *ACTOR, const StrRaw *PREFIX);
void *ClassWinCreate(G80375B40 *WINDOW, Layout800E8D50 *LAYOUT, s32 X, s32 Y);
#endif

extern MenuObj800D7E98 *PREVIEW_WIN;
// a fight comes next, and it repeats
extern u8 PREVIEW_FIGHT_ASKED;
extern u8 PREVIEW_FIGHT_REPEATS;
// a class change comes next
extern u8 PREVIEW_CLASS_CHANGE_ASKED;
// the terrain and the background of the preview are there
extern u8 PREVIEW_HAS_TERRAIN;
}

inline Name::Name(const char *TEXT) {
  strncpy((char *)w, TEXT, 0x20);
}

static inline const StrBytes *bytes_of(const Str &TEXT) {
  return (const StrBytes *)&TEXT;
}

// 0 when they are the same
static inline s32 compare(const Str &TEXT, const char *WITH) {
  u32 LENGTH = strlen(WITH);
  return StrCompare(&TEXT, 0, TEXT.a, WITH, LENGTH);
}

static inline const StrRaw *raw_of(const Str &TEXT) {
  return (const StrRaw *)&TEXT;
}

#ifdef __MWERKS__
static inline void zero_text(Str *TEXT) {
  TEXT->a = 0;
  TEXT->b = 0;
  TEXT->p = 0;
  TEXT->b = 0;
}
#endif

static inline void set_text(Str *TEXT, const char *FROM) {
  StrAssignChars(TEXT, (sptr)FROM, strlen(FROM));
}

static inline void set_text(Str *TEXT, const Str &FROM) {
  StrAssign((StrBytes *)TEXT, bytes_of(FROM), 0, -1);
}

static inline void set_text(Str *TEXT, const StrRaw &FROM) {
  StrAssign((StrBytes *)TEXT, (const StrBytes *)&FROM, 0, -1);
}

static inline void add_text(Str *TEXT, const char *MORE) {
  StrAppendChars(TEXT, (sptr)MORE, strlen(MORE));
}

static inline void add_text(Str *TEXT, const Str *MORE) {
  StrAppend((StrRaw *)TEXT, (const StrRaw *)MORE, 0, -1);
}

// the names in a list, as DropBoxSetNames copies them into a box
#ifdef __MWERKS__
static inline StrVec *names_of(ListBox800DDC34 *LIST) { return (StrVec *)ListBoxGetNames((sptr)LIST); }
static inline StrVec *names_of(Widget8011DB70 *LIST) { return (StrVec *)DropBoxGetNames((sptr)LIST); }
#else
static inline const VecStr800CA9F0 *names_of(ListBox800DDC34 *LIST) { return &LIST->NAMES; }
static inline const VecStr800CA9F0 *names_of(Widget8011DB70 *LIST) { return &LIST->NAMES; }
#endif

static inline void add_file(PreviewNames *FILES, const Str &FILE) {
  StrVectorInsert((VecStr800CA9F0 *)FILES, FILES->DATA + FILES->SIZE, 1, (StrRaw *)&FILE);
}

#ifndef __MWERKS__
PORT_CPP_BEGIN
// the functions below with the string class, as mwcc declares them above
inline Str StrCopy(const Str &TEXT) { return Str(TEXT); }

inline Str ActorWidgetGetModelName(void *ACTOR) {
  StrRaw NAME;
  ActorWidgetGetModelName(&NAME, static_cast<u8 *>(ACTOR));
  return port_str_adopt(NAME);
}

inline void LayoutAddFile(Layout800E8D50 *LAYOUT, const Str &FILE) { LayoutAddFile(LAYOUT, raw_of(FILE)); }

inline void LayoutSetMotionPrefix(Layout800E8D50 *LAYOUT, const Str *NAME) { LayoutSetMotionPrefix(LAYOUT, raw_of(*NAME)); }

inline void BattleActorSetMotionPrefix(Actor8011848C *ACTOR, const Str &PREFIX) { BattleActorSetMotionPrefix(ACTOR, raw_of(PREFIX)); }

inline Actor8011848C *BattleActorConstruct(void *ACTOR, Layout800E8D50 *LAYOUT, const Str &NAME, const Str &MODEL, s32 SIDE, s32 FACES_LEFT) {
  return BattleActorConstruct(static_cast<Actor8011848C *>(ACTOR), LAYOUT, raw_of(NAME), raw_of(MODEL), SIDE, FACES_LEFT);
}

inline void BattleActorReadParam(Actor8011848C *ACTOR, const Str &PATH) { BattleActorReadParam(ACTOR, raw_of(PATH)); }

inline void BattleActorSetColors(Actor8011848C *ACTOR, u32 ARMY, const Str &PERSON, const Str &MODEL) {
  BattleActorSetColors(ACTOR, ARMY, raw_of(PERSON), raw_of(MODEL));
}
PORT_CPP_END
#endif

#ifdef __MWERKS__
#define TURN_ACTOR(ACTOR, X, Y, Z) ((PreviewActor *)(ACTOR))->setRot(X, Y, Z)
#else
#define TURN_ACTOR(ACTOR, X, Y, Z) (ACTOR)->v9(X, Y, Z)
#endif

// a new object, CREATE is the call of its constructor for P. NULL without memory
#define NEW_OBJECT(P, SIZE, CREATE) ((P = __nw__FUl(SIZE)) ? (P = CREATE) : P, P)

#pragma use_lmw_stmw on
// the original does not put its small functions into the ones that call them
#pragma auto_inline off

// the pad moves the camera: x and y choose it, the stick walks, l and r go up and down (b makes that faster), the cross moves it to
// and from what it looks at, and the c stick turns it
extern "C" void PreviewMoveCamera(BattlePreview *PREVIEW) {
  f32 Z;
  u32 HELD = PLAYER_PAD->held;
  u32 PRESSED = HELD & (PLAYER_PAD->prev ^ HELD);
  f32 AHEAD_Z;
  f32 Y;
  PreviewCamera *CAMERA;
  f32 X;
  f32 TURN_Z;
  f32 TURN_Y;
  f32 TURN_X;
  f32 SPEED = 1.0f;
  f32 AHEAD_X;
  Vec SIDE;
  Mtx QUARTER;
  f32 SIDE_Z;
  f32 SIDE_X;
  f32 DISTANCE;

  if (PRESSED & PAD_KEY_X) {
    set_text(&PREVIEW->CAMERA, "cam0");
    LayoutSelectCamera(PREVIEW->LAYOUT, &PREVIEW->CAMERA);
  }
  if (PRESSED & PAD_KEY_Y) {
    set_text(&PREVIEW->CAMERA, "camChara0");
    LayoutSelectCamera(PREVIEW->LAYOUT, &PREVIEW->CAMERA);
  }
  CAMERA = LayoutFindCamera(PREVIEW->LAYOUT, &PREVIEW->CAMERA);
#ifdef __MWERKS__
  { const Vec &PLACE = SceneWidgetGetPosition(CAMERA); X = PLACE.x; Y = PLACE.y; Z = PLACE.z; }
  { const Vec &AHEAD = SceneWidgetGetDirection(CAMERA); AHEAD_X = AHEAD.x; AHEAD_Z = AHEAD.z; }
  { const Vec &TURN = SceneWidgetGetRotation(CAMERA); TURN_X = TURN.x; TURN_Y = TURN.y; TURN_Z = TURN.z; }
#else
  X = CAMERA->POSITION.x;
  Y = CAMERA->POSITION.y;
  Z = CAMERA->POSITION.z;
  AHEAD_X = CAMERA->DIRECTION.x;
  AHEAD_Z = CAMERA->DIRECTION.z;
  TURN_X = CAMERA->ROTATION.x;
  TURN_Y = CAMERA->ROTATION.y;
  TURN_Z = CAMERA->ROTATION.z;
#endif
  SIDE.x = AHEAD_X;
  SIDE.y = 0.0f;
  SIDE.z = AHEAD_Z;
  PSMTXRotRad(QUARTER, 'Y', -1.5707964f);
  PSMTXMultVec(QUARTER, &SIDE, &SIDE);
  SIDE_X = SIDE.x;
  SIDE_Z = SIDE.z;
  if (HELD & PAD_KEY_B) {
    SPEED = 4.0f;
  }
  X += AHEAD_X * PLAYER_PAD->status->stickY / 16.0f;
  Z += AHEAD_Z * PLAYER_PAD->status->stickY / 16.0f;
  X += SIDE_X * PLAYER_PAD->status->stickX / 16.0f;
  Z += SIDE_Z * PLAYER_PAD->status->stickX / 16.0f;
  if (HELD & PAD_KEY_L) {
    Y += 0.5f * SPEED;
  } else if (HELD & PAD_KEY_R) {
    Y -= 0.5f * SPEED;
  }
  DISTANCE = SceneCameraGetDistance(CAMERA);
  if (HELD & PAD_KEY_UP) {
    DISTANCE -= 1.0f;
  } else if (HELD & PAD_KEY_DOWN) {
    DISTANCE += 1.0f;
  }
  SceneCameraSetDistance(CAMERA, DISTANCE);
  if (PLAYER_PAD->status->substickX < -32) {
    TURN_Y += 1.0f;
  } else if (PLAYER_PAD->status->substickX > 32) {
    TURN_Y += -1.0f;
  }
  if (HELD & PAD_C_UP) {
    TURN_X += -1.0f;
    if (TURN_X < -80.0f) {
      TURN_X = -80.0f;
    }
  } else if (HELD & PAD_C_DOWN) {
    TURN_X += 1.0f;
  }
#ifdef __MWERKS__
  CAMERA->setPos(X, Y, Z);
  CAMERA->setRot(TURN_X, TURN_Y, TURN_Z);
#else
  CAMERA->v7(X, Y, Z);
  CAMERA->v9(TURN_X, TURN_Y, TURN_Z);
#endif
}

extern "C" {

// the list of effects from the file at PATH. a row of the file has the name to show and the file of the effect
void PreviewLoadEffects(BattlePreview *PREVIEW, const Str &PATH) {
  TTexDb *DB;

  DB = new TTexDb(PATH, Str("TEXT"));
  Str LABEL;
  Str FILE;
  TexDbSetFilter(DB, Str("class"), Name("EffectList"));
  while ((u8)TexDbNextRow(DB)) {
    set_text(&LABEL, TexDbGetName(DB));
    set_text(&FILE, TexDbGetValue(DB).s);
    EffectWinAdd(lbl_80375E50, bytes_of(StrCopy(LABEL)));
    add_file(&PREVIEW->EFFECTS, FILE);
  }
  TexDbDestroy(DB, 1);
}

// the lists of terrains and skies, which the window for a fight shows too
void PreviewLoadTerrains(BattlePreview *PREVIEW, const Str &PATH) {
  TTexDb *DB;

  DB = new TTexDb(PATH, Str("TEXT"));
  Str LABEL;
  Str FILE;
  TexDbSetFilter(DB, Str("class"), Name("TerrainList"));
  while ((u8)TexDbNextRow(DB)) {
    set_text(&LABEL, TexDbGetName(DB));
    set_text(&FILE, TexDbGetValue(DB).s);
    SceneryWinAddTerrain(SCENERY_WIN, &LABEL);
    add_file(&PREVIEW->TERRAINS, FILE);
  }
  TexDbSetFilter(DB, Str("class"), Name("SkyList"));
  while ((u8)TexDbNextRow(DB)) {
    set_text(&LABEL, TexDbGetName(DB));
    set_text(&FILE, TexDbGetValue(DB).s);
    SceneryWinAddSky(SCENERY_WIN, &LABEL);
    add_file(&PREVIEW->SKIES, FILE);
  }
  DropBoxSetNames(BATTLE_WIN->TERRAIN_BOX, names_of(SCENERY_WIN->TERRAIN_BOX));
  DropBoxSetNames(BATTLE_WIN->SKY_BOX, names_of(SCENERY_WIN->SKY_BOX));
  TexDbDestroy(DB, 1);
}

// the list of weapons, for the three fighters of the window for a fight too
void PreviewLoadWeapons(BattlePreview *PREVIEW, const Str &PATH) {
  TTexDb *DB;

  DB = new TTexDb(PATH, Str("TEXT"));
  Str LABEL;
  Str FILE;
  TexDbSelectAny(DB, 0);
  do {
    set_text(&LABEL, TexDbGetName(DB));
    set_text(&FILE, TexDbGetValue(DB).s);
    WeaponWinAddName(WEAPON_WIN, bytes_of(StrCopy(LABEL)));
    add_file(&PREVIEW->WEAPONS, FILE);
  } while ((u8)TexDbNextRow(DB));
  DropBoxSetNames(BATTLE_WIN->WEAPON_BOX[0], names_of((ListBox800DDC34 *)WEAPON_WIN->LIST));
  DropBoxSetNames(BATTLE_WIN->WEAPON_BOX[1], names_of((ListBox800DDC34 *)WEAPON_WIN->LIST));
  DropBoxSetNames(BATTLE_WIN->WEAPON_BOX[2], names_of((ListBox800DDC34 *)WEAPON_WIN->LIST));
  TexDbDestroy(DB, 1);
}

// the list of models, with "none" in front. the first two fighters start with the first model
void PreviewLoadModels(BattlePreview *PREVIEW, const Str &PATH) {
  TTexDb *DB;

  DB = new TTexDb(PATH, Str("TEXT"));
  Str LABEL;
  Str FILE;
  TexDbSelectAny(DB, 0);
  ClassWinAdd(CLASS_WIN, bytes_of(Str("\202\310\202\265")));
  add_file(&PREVIEW->MODELS, Str(""));
  do {
    set_text(&LABEL, TexDbGetName(DB));
    set_text(&FILE, TexDbGetValue(DB).s);
    ClassWinAdd(CLASS_WIN, bytes_of(StrCopy(LABEL)));
    add_file(&PREVIEW->MODELS, FILE);
  } while ((u8)TexDbNextRow(DB));
  DropBoxSetNames(BATTLE_WIN->CLASS_BOX[0], names_of(CLASS_WIN->LIST));
  DropBoxSetNames(BATTLE_WIN->CLASS_BOX[1], names_of(CLASS_WIN->LIST));
  DropBoxSetNames(BATTLE_WIN->CLASS_BOX[2], names_of(CLASS_WIN->LIST));
  DropBoxSelect(BATTLE_WIN->CLASS_BOX[0], 1);
  DropBoxSelect(BATTLE_WIN->CLASS_BOX[1], 1);
  TexDbDestroy(DB, 1);
}

// gives a frame of the motion a tag with this name
void PreviewTagMotion(BattlePreview *PREVIEW, const Str &NAME, const Str &MOTION, s32 FRAME) {
  ActorWidgetSetTag(PREVIEW->ACTOR, raw_of(StrCopy(NAME)), raw_of(StrCopy(MOTION)), FRAME);
}

// takes the sky at INDEX of its list: the model "sky" from "zbg/NAME/NAME" and an actor for it that plays its animation all the time
void PreviewSetSky(BattlePreview *PREVIEW, sptr INDEX) {
  Str SKY;
  Str PATH;
#ifdef __MWERKS__
  void *MODEL;
  void *ACTOR;
  s32 *MAP;
#endif

  set_text(&SKY, PREVIEW->SKIES.DATA[INDEX]);
  PREVIEW->LAYOUT->v6("Actor", "sky0");
  PREVIEW->LAYOUT->v6("Model", "sky");
  set_text(&PATH, "zbg/");
  add_text(&PATH, &SKY);
  add_text(&PATH, "/");
  add_text(&PATH, &SKY);
#ifdef __MWERKS__
  MODEL = (MODEL = __nw__FUl(0x78)) ? ModelCreate(MODEL, PREVIEW->LAYOUT, Str("sky"), &PATH) : MODEL;
  ModelAddMotion(MODEL, Str("anime"), &PATH);
  PREVIEW->LAYOUT->v5(MODEL);
  ACTOR = (ACTOR = __nw__FUl(0x118)) ?
    ActorWidgetCreateNamed(ACTOR, PREVIEW->LAYOUT, Str("Actor"), Str("sky0"), Str("sky"), Str("default")) : ACTOR;
  ((PreviewActor *)ACTOR)->setScale(lbl_80376528->SKY_SCALE_X, lbl_80376528->SKY_SCALE_Y, lbl_80376528->SKY_SCALE_Z);
  ActorWidgetStartMotion(ACTOR, "anime", 1, 0, 0, 10, 0.01f);
  ActorWidgetSetNoMist(ACTOR);
  ActorWidgetSetBrighter(ACTOR);
  PREVIEW->LAYOUT->v5(ACTOR);
  MAP = (s32 *)MapGetCurrent();
  if (MAP) {
    MAP[0xD] = (s32)ActorWidgetGetNode(ACTOR);
  }
#else
  Widget800DE674 *MODEL = static_cast<Widget800DE674 *>(__nw__FUl(sizeof(Widget800DE674)));
  if (MODEL != NULL) {
    MODEL = ModelCreate(MODEL, PREVIEW->LAYOUT, raw_of(Str("sky")), raw_of(PATH));
    ModelAddMotion(MODEL, raw_of(Str("anime")), raw_of(PATH));
  }
  if (MODEL != NULL) PREVIEW->LAYOUT->v5(MODEL);
  Actor800E68A4 *ACTOR = static_cast<Actor800E68A4 *>(__nw__FUl(sizeof(Actor800E68A4)));
  if (ACTOR != NULL) {
    ActorWidgetCreateNamed(ACTOR, PREVIEW->LAYOUT, raw_of(Str("Actor")), raw_of(Str("sky0")), raw_of(Str("sky")), raw_of(Str("default")));
    ACTOR->SCALE = {lbl_80376528->SKY_SCALE_X, lbl_80376528->SKY_SCALE_Y, lbl_80376528->SKY_SCALE_Z};
    port_actor_initial_motion(ACTOR, "anime", 0.01f, 1);
    if (ACTOR->NODE != NULL) ACTOR->NODE->flags |= NODE_NO_MIST | NODE_BRIGHTER;
    PREVIEW->LAYOUT->v5(ACTOR);
    s32 *MAP = (s32 *)MapGetCurrent();
    if (MAP != NULL) MAP[0xD] = PORT_ADDR32(ACTOR->NODE);
  }
#endif
}

// takes the weapon at INDEX of its list, 0 is none
void PreviewSetWeapon(BattlePreview *PREVIEW, s32 INDEX) {
  Str NAME;
  Str FILE;

  if (PREVIEW->ACTOR == NULL) {
    return;
  }
  if (PREVIEW->WEAPON != NULL) {
    set_text(&NAME, ActorWidgetGetModelName(PREVIEW->WEAPON));
    PREVIEW->LAYOUT->v6("Weapon", StrChars(&NAME));
  }
  PREVIEW->LAYOUT->v6("Actor", "weapon0");
  if (PREVIEW->WEAPON != NULL) {
    PREVIEW->LAYOUT->v6("Model", StrChars(&NAME));
  }
  if (INDEX == 0) {
    BattleActorSetMotionPrefix(PREVIEW->ACTOR, Str("no"));
    PREVIEW->WEAPON = 0;
    return;
  }
  set_text(&NAME, PREVIEW->WEAPONS.DATA[INDEX]);
  set_text(&FILE, "xwp/");
  add_text(&FILE, &NAME);
  add_text(&FILE, ".dbx");
  LayoutAddFile(PREVIEW->LAYOUT, FILE);
  PREVIEW->WEAPON = (Weapon8019B8E4 *)PREVIEW->LAYOUT->v2("Weapon", StrChars(&NAME));
  BattleActorTakeWeapon(PREVIEW->ACTOR, PREVIEW->WEAPON);
  if (PREVIEW->LIT) {
    ActorWidgetSetLit(PREVIEW->WEAPON);
  }
  ActorWidgetAddShadow((Actor800E68A4 *)PREVIEW->WEAPON);
  ActorWidgetSetPictureAlpha(PREVIEW->WEAPON, 0xFF);
  ActorWidgetSetExtraLights(PREVIEW->WEAPON);
  ActorWidgetSetDepthFirst(PREVIEW->WEAPON);
  if (ActorWidgetGetNode(PREVIEW->WEAPON) != NULL) {
    WeaponSetForgeColor(ActorWidgetGetNode(PREVIEW->WEAPON), 0);
  }
}

// takes the model at INDEX of its list, with the motions for the weapon it has
void PreviewSetModel(BattlePreview *PREVIEW, s32 INDEX, u8 LIT) {
  Str FILE;
  Str WEAPON_KIND;
  void *ACTOR;
  void *OLD_MOTIONS;

  PREVIEW->LIT = LIT;
  PREVIEW->LAYOUT->v6("Actor", "chara0");
  PREVIEW->LAYOUT->v6("Model", StrChars(&PREVIEW->MODEL));
  PREVIEW->ACTOR = 0;
  set_text(&PREVIEW->MODEL, PREVIEW->MODELS.DATA[INDEX]);
  if (PREVIEW->WEAPON != NULL) {
    set_text(&WEAPON_KIND, BattleWeaponGetMotionName(PREVIEW->WEAPON));
  } else {
    set_text(&WEAPON_KIND, "no");
  }
  LayoutSetMotionPrefix(PREVIEW->LAYOUT, &WEAPON_KIND);
  OLD_MOTIONS = PREVIEW->MOTIONS;
  PREVIEW->MOTIONS = PreviewLoadMotions(PREVIEW, &PREVIEW->MODEL, PREVIEW->WEAPON);
  if (OLD_MOTIONS != NULL) {
    CacheRelease(OLD_MOTIONS);
    CacheSweep();
  }
  {
    Str FOLDER("zu/");
    set_text(&FILE, StrConcatChars(StrConcat(FOLDER, PREVIEW->MODEL), ".dbx"));
    LayoutAddFile(PREVIEW->LAYOUT, FILE);
    PREVIEW->ACTOR = (Actor8011848C *)NEW_OBJECT(ACTOR, sizeof(Actor8011848C),
      BattleActorConstruct(ACTOR, PREVIEW->LAYOUT, Str("chara0"), StrCopy(PREVIEW->MODEL), 0, 0));
#ifndef __MWERKS__
    if (PREVIEW->ACTOR == NULL) return;
#endif
    BattleActorReadParam(PREVIEW->ACTOR, StrConcatChars(StrConcat(FOLDER, PREVIEW->MODEL), "_prm.dbx"));
    BattleActorSetColors(PREVIEW->ACTOR, 0, Str(""), Str(""));
    TURN_ACTOR(PREVIEW->ACTOR, 0.0f, -90.0f, 0.0f);
    PREVIEW->LAYOUT->v5(PREVIEW->ACTOR);
    if (PREVIEW->WEAPON != NULL) {
      BattleActorTakeWeapon(PREVIEW->ACTOR, PREVIEW->WEAPON);
    }
    if (LIT) {
      ActorWidgetSetLit(PREVIEW->ACTOR);
    }
    ActorWidgetAddShadow((Actor800E68A4 *)PREVIEW->ACTOR);
    ActorWidgetSetPictureAlpha(PREVIEW->ACTOR, 0xFF);
    ActorWidgetSetExtraLights(PREVIEW->ACTOR);
    ActorWidgetSetDepthFirst(PREVIEW->ACTOR);
  }
}

// loads the packed motions of a model for a kind of weapon, "zu/MODEL/MODEL_KIND.cmp" or the same with .pak. NULL without either
void *PreviewLoadMotions(BattlePreview *PREVIEW, Str *MODEL, Weapon8019B8E4 *WEAPON) {
  Str WEAPON_KIND;
  Str PATH;

  if (WEAPON != NULL) {
    set_text(&WEAPON_KIND, BattleWeaponGetMotionName(WEAPON));
  } else {
    set_text(&WEAPON_KIND, "no");
  }
  set_text(&PATH, StrConcatChars(StrConcat(StrConcatChars(StrConcat(StrConcatChars(StrConcatToChars("zu/", *MODEL), "/"), *MODEL), "_"),
    WEAPON_KIND), ".cmp"));
  if ((u16)CacheGetFlagsOrDisc(StrChars(&PATH)) != CACHE_NOT_FOUND) {
    return CacheLoad(StrChars(&PATH));
  }
  set_text(&PATH, StrConcatChars(StrConcat(StrConcatChars(StrConcat(StrConcatChars(StrConcatToChars("zu/", *MODEL), "/"), *MODEL), "_"),
    WEAPON_KIND), ".pak"));
  if ((u16)CacheGetFlagsOrDisc(StrChars(&PATH)) != CACHE_NOT_FOUND) {
    return CacheLoad(StrChars(&PATH));
  }
  return NULL;
}

// takes the terrain at INDEX of its list, "zbg/NAME/"
static inline void take_terrain(BattlePreview *PREVIEW, sptr INDEX) {
#ifdef __MWERKS__
  void *TERRAIN;
#endif
  Str NAME;
  Str FOLDER;

  set_text(&NAME, PREVIEW->TERRAINS.DATA[INDEX]);
  PREVIEW->LAYOUT->v6("BattleTerrain", "bg");
  set_text(&FOLDER, "zbg/");
  add_text(&FOLDER, &NAME);
  add_text(&FOLDER, "/");
#ifdef __MWERKS__
  TERRAIN = (TERRAIN = __nw__FUl(0x54)) ? TerrainNew(TERRAIN, PREVIEW->LAYOUT, Str("bg"), FOLDER) : TERRAIN;
  PREVIEW->LAYOUT->v5(TERRAIN);
#else
  Terrain80167050 *TERRAIN = static_cast<Terrain80167050 *>(__nw__FUl(sizeof(Terrain80167050)));
  if (TERRAIN != NULL) {
    PREVIEW->LAYOUT->v5(TerrainNew(TERRAIN, PREVIEW->LAYOUT, raw_of(Str("bg")), &FOLDER));
  }
#endif
}

#ifdef __MWERKS__
#define ADD_WINDOW(WINDOW) \
  WordVectorInsert(&PREVIEW->PANES, (u32 *)(PREVIEW->PANES.DATA + PREVIEW->PANES.SIZE), 1, (const u32 *)&(WINDOW))
#else
PORT_CPP_BEGIN
template<class T, class CONSTRUCTOR>
static T *make_window(CONSTRUCTOR CREATE, Layout800E8D50 *LAYOUT, s32 X, s32 Y) {
  void *STORAGE = __nw__FUl(sizeof(T));
  return STORAGE == NULL ? NULL : static_cast<T *>(CREATE(static_cast<T *>(STORAGE), LAYOUT, X, Y));
}
PORT_CPP_END
#endif

// makes the battle preview: the layout with the cameras, the windows, the lists and the first terrain
BattlePreview *PreviewCreate(BattlePreview *PREVIEW) {
#ifdef __MWERKS__
  void *P;
  s32 i;

  PREVIEW->PANES.CAP = 0;
  PREVIEW->PANES.SIZE = 0;
  PREVIEW->PANES.DATA = 0;
  PREVIEW->MODELS.CAP = 0;
  PREVIEW->MODELS.SIZE = 0;
  PREVIEW->MODELS.DATA = 0;
  PREVIEW->WEAPONS.CAP = 0;
  PREVIEW->WEAPONS.SIZE = 0;
  PREVIEW->WEAPONS.DATA = 0;
  PREVIEW->TERRAINS.CAP = 0;
  PREVIEW->TERRAINS.SIZE = 0;
  PREVIEW->TERRAINS.DATA = 0;
  PREVIEW->SKIES.CAP = 0;
  PREVIEW->SKIES.SIZE = 0;
  PREVIEW->SKIES.DATA = 0;
  PREVIEW->EFFECTS.CAP = 0;
  PREVIEW->EFFECTS.SIZE = 0;
  PREVIEW->EFFECTS.DATA = 0;
  zero_text(&PREVIEW->MODEL);
  zero_text(&PREVIEW->CAMERA);
  {
    Str LISTS("zdbx/");
    Str WINDOWS("ztool/");
    MapSetCurrent((sptr)MapInitRecord(1));
    BattleArchiveLoad((s32 *)&PREVIEW->ARCHIVE);
    PREVIEW->LAYOUT = (Layout800E8D50 *)NEW_OBJECT(P, 0x48, LayoutConstruct(P, 0, StrConcatChars(LISTS, "system.dbx")));
    LayoutAddFile(PREVIEW->LAYOUT, StrConcatChars(WINDOWS, "preview.dbx"));
    LayoutAddFile(PREVIEW->LAYOUT, StrConcatChars(LISTS, "lensflare.dbx"));
    PREVIEW_WIN = (MenuObj800D7E98 *)NEW_OBJECT(P, sizeof(MenuObj800D7E98), PreviewWinCreate(P, PREVIEW->LAYOUT, 16, 8));
    CLASS_WIN = (G80375B40 *)NEW_OBJECT(P, sizeof(G80375B40), ClassWinCreate(P, PREVIEW->LAYOUT, 20, 60));
    ANIME_WIN = (G80375B50 *)NEW_OBJECT(P, sizeof(G80375B50), AnimeWinCreate(P, PREVIEW->LAYOUT, 20, 60));
    ANIME_CONTROL = (G80375B70 *)NEW_OBJECT(P, sizeof(G80375B70), AnimeControlCreate(P, PREVIEW->LAYOUT, 200, 340));
    lbl_80375BC0 = (G80375BC0 *)NEW_OBJECT(P, sizeof(G80375BC0), TagWinInit(P, PREVIEW->LAYOUT, 200, 100));
    BATTLE_WIN = (G80375B68 *)NEW_OBJECT(P, sizeof(G80375B68), BattleWinCreate(P, PREVIEW->LAYOUT, 60, 80));
    WEAPON_WIN = (G80375C70 *)NEW_OBJECT(P, sizeof(G80375C70), WeaponWinCreate(P, PREVIEW->LAYOUT, 40, 80));
    TEXTURE_WIN = (G80375C78 *)NEW_OBJECT(P, sizeof(G80375C78), TextureWinCreate(P, PREVIEW->LAYOUT, 60, 100));
    SCENERY_WIN = (G80375CF8 *)NEW_OBJECT(P, sizeof(G80375CF8), SceneryWinCreate(P, PREVIEW->LAYOUT, 40, 80));
    lbl_80375E50 = (G80375E50 *)NEW_OBJECT(P, sizeof(G80375E50), EffectWinCreate(P, PREVIEW->LAYOUT, 40, 80));
    ADD_WINDOW(PREVIEW_WIN);
    ADD_WINDOW(CLASS_WIN);
    ADD_WINDOW(ANIME_WIN);
    ADD_WINDOW(ANIME_CONTROL);
    ADD_WINDOW(lbl_80375BC0);
    ADD_WINDOW(BATTLE_WIN);
    ADD_WINDOW(WEAPON_WIN);
    ADD_WINDOW(TEXTURE_WIN);
    ADD_WINDOW(SCENERY_WIN);
    ADD_WINDOW(lbl_80375E50);
    PREVIEW->WINDOW_COUNT = PREVIEW->PANES.SIZE;
    PREVIEW->FOCUS = 0;
    PREVIEW->FOCUS_INDEX = -1;
    if (PREVIEW->FOCUS != 0) {
      ToolWinBlur(PREVIEW->FOCUS);
    }
    PREVIEW->FOCUS = 0;
    i = PREVIEW->FOCUS_INDEX + 1;
    while (PREVIEW->FOCUS == 0) {
      Menu800D7AA0 *WINDOW;
      if (i >= PREVIEW->WINDOW_COUNT) {
        i = 0;
      }
      WINDOW = PREVIEW->PANES.DATA[i];
      if (WINDOW->ACTIVE) {
        PREVIEW->FOCUS = WINDOW;
        ToolWinFocus(PREVIEW->FOCUS);
        PREVIEW->FOCUS_INDEX = i;
      }
      i++;
    }
    lbl_80376528 = (Cfg80376528 *)NEW_OBJECT(P, sizeof(Cfg80376528), BattleParamInit((Cfg80376528 *)P));
    PreviewLoadModels(PREVIEW, StrConcatChars(LISTS, "classList.dbx"));
    set_text(&PREVIEW->MODEL, "");
    PreviewLoadWeapons(PREVIEW, StrConcatChars(LISTS, "weaponList.dbx"));
    PreviewLoadTerrains(PREVIEW, StrConcatChars(LISTS, "bgList.dbx"));
    PreviewLoadEffects(PREVIEW, StrConcatChars(LISTS, "effectList.dbx"));
    take_terrain(PREVIEW, 0);
    PREVIEW_HAS_TERRAIN = 1;
    PREVIEW->F14 = 0;
    PREVIEW->ACTOR = 0;
    PREVIEW->WEAPON = 0;
    set_text(&PREVIEW->CAMERA, "cam0");
    PREVIEW->LIT = 0;
    PREVIEW->DONE = 0;
    PREVIEW_FIGHT_ASKED = 0;
    PREVIEW->MOTIONS = 0;
    BattleSubOpen();
  }
#else
  const Str LISTS("zdbx/");
  const Str WINDOWS("ztool/");
  MapSetCurrent((sptr)MapInitRecord(1));
  port_class_change_resource(&PREVIEW->ARCHIVE);
  PREVIEW->LAYOUT = new Layout800E8D50(0, *raw_of(StrConcatChars(LISTS, "system.dbx")));
  PREVIEW->LAYOUT->v12(raw_of(StrConcatChars(WINDOWS, "preview.dbx")));
  PREVIEW->LAYOUT->v0();
  PREVIEW->LAYOUT->v12(raw_of(StrConcatChars(LISTS, "lensflare.dbx")));
  PREVIEW->LAYOUT->v0();
  Layout800E8D50 *LAYOUT = PREVIEW->LAYOUT;
  PREVIEW_WIN = make_window<MenuObj800D7E98>(PreviewWinCreate, LAYOUT, 16, 8);
  CLASS_WIN = make_window<G80375B40>(ClassWinCreate, LAYOUT, 20, 60);
  ANIME_WIN = make_window<G80375B50>(AnimeWinCreate, LAYOUT, 20, 60);
  ANIME_CONTROL = make_window<G80375B70>(AnimeControlCreate, LAYOUT, 200, 340);
  lbl_80375BC0 = make_window<G80375BC0>(TagWinInit, LAYOUT, 200, 100);
  BATTLE_WIN = make_window<G80375B68>(BattleWinCreate, LAYOUT, 60, 80);
  WEAPON_WIN = make_window<Menu80108F60>(WeaponWinCreate, LAYOUT, 40, 80);
  TEXTURE_WIN = make_window<Menu801091F0>(TextureWinCreate, LAYOUT, 60, 100);
  SCENERY_WIN = make_window<G80375CF8>(SceneryWinCreate, LAYOUT, 40, 80);
  lbl_80375E50 = make_window<Menu8015273C>(EffectWinCreate, LAYOUT, 40, 80);

  Menu800D7AA0 *const WINDOW_LIST[] = {
    PREVIEW_WIN, CLASS_WIN, ANIME_WIN, ANIME_CONTROL, lbl_80375BC0,
    BATTLE_WIN, WEAPON_WIN, TEXTURE_WIN, SCENERY_WIN, lbl_80375E50,
  };
  PREVIEW->WINDOW_COUNT = sizeof(WINDOW_LIST) / sizeof(WINDOW_LIST[0]);
  PREVIEW->FOCUS_INDEX = -1;
  for (s32 i = 0; i < PREVIEW->WINDOW_COUNT; ++i) {
    PREVIEW->PANES[i] = WINDOW_LIST[i];
    if (PREVIEW->FOCUS == NULL && WINDOW_LIST[i] != NULL && WINDOW_LIST[i]->ACTIVE) {
      PREVIEW->FOCUS = WINDOW_LIST[i];
      ToolWinFocus(PREVIEW->FOCUS);
      PREVIEW->FOCUS_INDEX = i;
    }
  }
  Cfg80376528 *PARAM = (Cfg80376528 *)__nw__FUl(sizeof(Cfg80376528));
  lbl_80376528 = PARAM == NULL ? NULL : BattleParamInit(PARAM);
  PreviewLoadModels(PREVIEW, StrConcatChars(LISTS, "classList.dbx"));
  set_text(&PREVIEW->MODEL, "");
  PreviewLoadWeapons(PREVIEW, StrConcatChars(LISTS, "weaponList.dbx"));
  PreviewLoadTerrains(PREVIEW, StrConcatChars(LISTS, "bgList.dbx"));
  PreviewLoadEffects(PREVIEW, StrConcatChars(LISTS, "effectList.dbx"));
  take_terrain(PREVIEW, 0);
  PREVIEW_HAS_TERRAIN = 1;
  PREVIEW->CAMERA = Str("cam0");
  PREVIEW_FIGHT_ASKED = 0;
  BattleSubOpen();
#endif
  return PREVIEW;
}

// WINDOW gets the pad from now on
void PreviewFocusWindow(sptr WINDOW) {
  BattlePreview *PREVIEW = BATTLE_PREVIEW;
  if (PREVIEW->FOCUS != 0) {
    ToolWinBlur(PREVIEW->FOCUS);
  }
  PREVIEW->FOCUS = (Menu800D7AA0 *)WINDOW;
  ToolWinFocus(PREVIEW->FOCUS);
}

// shows a class change next
void PreviewAskClassChange(void) {
  PREVIEW_CLASS_CHANGE_ASKED = 1;
  PREVIEW_HAS_TERRAIN = 0;
}

// lets a fight that repeats be the last
void PreviewStopFights(void) {
  PREVIEW_FIGHT_ASKED = 0;
  PREVIEW_FIGHT_REPEATS = 0;
}

// shows the fight the window has set up next, REPEATS for again and again
void PreviewAskFight(s32 REPEATS) {
  PREVIEW_FIGHT_ASKED = 1;
  PREVIEW_HAS_TERRAIN = 0;
  PREVIEW_FIGHT_REPEATS = REPEATS;
}

// ends the preview
void PreviewExit(void) {
  BATTLE_PREVIEW->DONE = 1;
}

static inline char *chars_of(const StrRaw *TEXT) {
  return StrChars(TEXT);
}

// writes the tags of the model's motions to "zdbx/MODEL_tag.dbx", a database like the game's others. in the finished game the
// functions for such files do nothing
static inline void write_tags(BattlePreview *PREVIEW) {
  Str PATH;
  void *FILE;
  s32 i;
  s32 COUNT;
  ActorTag800E5ABC *TAG;
  char *NAME;
  char *MOTION;
  s32 FRAME;

  set_text(&PATH, "zdbx/");
  add_text(&PATH, &PREVIEW->MODEL);
  add_text(&PATH, "_tag.dbx");
  FILE = DevFileOpen(StrChars(&PATH), "w");
  if (FILE == NULL) {
    return;
  }
  COUNT = ActorWidgetCountTags(PREVIEW->ACTOR);
  for (i = 0; i < COUNT; i++) {
    TAG = (ActorTag800E5ABC *)ActorWidgetGetTag(PREVIEW->ACTOR, i);
    NAME = chars_of(&TAG->NAME);
    MOTION = chars_of(&TAG->MOTION);
    FRAME = TAG->FRAME;
    DevFilePrint((const char *)FILE, "\012");
    DevFilePrint((const char *)FILE, "{\012");
    DevFilePrint((const char *)FILE, "\011class\011MotionTag\015\012");
    DevFilePrint((const char *)FILE, "\011name\011%s\015\012", NAME);
    DevFilePrint((const char *)FILE, "\011motion\011%s\015\012", MOTION);
    DevFilePrint((const char *)FILE, "\011frame\011%d\015\012", FRAME);
    DevFilePrint((const char *)FILE, "}\015\012");
  }
  DevFilePrint((const char *)FILE, "\134\015\012");
  DevFileClose(FILE);
}

void PreviewWriteTags(void) {
  write_tags(BATTLE_PREVIEW);
}

// the same for the model the preview shows
void PreviewAddTag(const StrRaw *NAME, const StrRaw *MOTION, s32 FRAME) {
  PreviewTagMotion(BATTLE_PREVIEW, StrCopy(*(const Str *)NAME), StrCopy(*(const Str *)MOTION), FRAME);
}

// plays the motion NAME of the model, with LOOP over and over
void PreviewPlayMotion(const char *NAME, s32 LOOP) {
  BattlePreview *PREVIEW = BATTLE_PREVIEW;
  BattleActorPlayMotion((u8 *)PREVIEW->ACTOR, NAME, lbl_80376528->BLEND_TIME, LOOP, 1);
  BattleActorTakeWeapon(PREVIEW->ACTOR, 0);
}

// the model the preview shows, NULL without one
void *PreviewGetActor(void) {
  return BATTLE_PREVIEW->ACTOR;
}

// plays the effect at INDEX of its list at the middle of the scene
static inline void play_effect(BattlePreview *PREVIEW, s32 INDEX) {
#ifdef __MWERKS__
  void *EFFECT;
  Str FILE;

  set_text(&FILE, PREVIEW->EFFECTS.DATA[INDEX]);
  PREVIEW->LAYOUT->v5(NEW_OBJECT(EFFECT, 0xC8,
    __ct__4UnitFP3MgrRC3StrRC3Str3Vec3Vecl(EFFECT, PREVIEW->LAYOUT, Str("test"), FILE, Vec3Zero(), Vec3Zero(), 0)));
#else
  const Vec ZERO = {};
  Str FILE;

  set_text(&FILE, PREVIEW->EFFECTS.DATA[INDEX]);
  PREVIEW->LAYOUT->v5(new EffectUnit8015295C(PREVIEW->LAYOUT, Str("test"), FILE, ZERO, ZERO));
#endif
}

void PreviewPlayEffect(s32 INDEX) {
  play_effect(BATTLE_PREVIEW, INDEX);
}

// the endings of the texture files the model "amr1" comes with
extern void *PREVIEW_TEXTURE_ENDINGS[];

// gives the model "amr1" one of its other textures
void PreviewSetTexture(s32 INDEX) {
  Str PATH;
  BattlePreview *PREVIEW = BATTLE_PREVIEW;

  if (PREVIEW->ACTOR != NULL && compare(PREVIEW->MODEL, "amr1") == 0) {
    set_text(&PATH, "zu/");
    add_text(&PATH, &PREVIEW->MODEL);
    add_text(&PATH, "/");
    add_text(&PATH, &PREVIEW->MODEL);
    add_text(&PATH, (char *)PREVIEW_TEXTURE_ENDINGS[INDEX]);
    ActorWidgetSetTextures(PREVIEW->ACTOR, StrChars(&PATH));
  }
}

// takes the terrain and the sky at these places of their lists
void PreviewSetTerrain(s32 TERRAIN, s32 SKY, s32 OBJECT) {
  take_terrain(BATTLE_PREVIEW, TERRAIN);
  PreviewSetSky(BATTLE_PREVIEW, SKY);
}

// the entries for the windows: a weapon, and below a model
void PreviewPickWeapon(s32 INDEX) {
  PreviewSetWeapon(BATTLE_PREVIEW, INDEX);
}

#ifdef __MWERKS__
void PreviewCopyWeaponFile(StrBytes *RESULT, BattlePreview *PREVIEW, s32 INDEX);
void PreviewCopyModelFile(StrBytes *RESULT, BattlePreview *PREVIEW, s32 INDEX);

// the file of the weapon at INDEX of its list
Str PreviewGetWeaponFile(sptr INDEX) {
  return (*(Str (*)(BattlePreview *, sptr))&PreviewCopyWeaponFile)(BATTLE_PREVIEW, INDEX);
}

void PreviewCopyWeaponFile(StrBytes *RESULT, BattlePreview *PREVIEW, s32 INDEX) {
  (*(void (*)(StrBytes *, const StrRaw *))&StrCopy)(RESULT, &PREVIEW->WEAPONS.DATA[INDEX]);
}
#else
Str PreviewGetWeaponFile(sptr INDEX) {
  return Str(port_str_data(BATTLE_PREVIEW->WEAPONS.DATA[INDEX].data));
}
#endif

void PreviewPickModel(s32 INDEX, u8 LIT) {
  PreviewSetModel(BATTLE_PREVIEW, INDEX, LIT);
}

#ifdef __MWERKS__
// the file of the model at INDEX of its list
Str PreviewGetModelFile(sptr INDEX) {
  return (*(Str (*)(BattlePreview *, sptr))&PreviewCopyModelFile)(BATTLE_PREVIEW, INDEX);
}

void PreviewCopyModelFile(StrBytes *RESULT, BattlePreview *PREVIEW, s32 INDEX) {
  (*(void (*)(StrBytes *, const StrRaw *))&StrCopy)(RESULT, &PREVIEW->MODELS.DATA[INDEX]);
}
#else
Str PreviewGetModelFile(sptr INDEX) {
  return Str(port_str_data(BATTLE_PREVIEW->MODELS.DATA[INDEX].data));
}
#endif

#ifdef __MWERKS__
// the parameters of the battle scene as far as freeing them goes: the three strings in them
struct BattleParamStrings {
  Str FOLDER;
  u8 PAD0C[0x19C - 0xC];
  Str FLASH_EFFECT;
  Str FLASH_EFFECT2;
};

static inline void free_battle_param(BattleParamStrings *PARAM) {
  delete PARAM;
}
#endif

// the pad goes to the next window that shows
static inline void focus_next(BattlePreview *PREVIEW) {
  s32 i;
  Menu800D7AA0 *WINDOW;
  if (PREVIEW->FOCUS != 0) {
    ToolWinBlur(PREVIEW->FOCUS);
  }
  PREVIEW->FOCUS = 0;
  for (i = PREVIEW->FOCUS_INDEX + 1; PREVIEW->FOCUS == 0; i++) {
    if (i >= PREVIEW->WINDOW_COUNT) {
      i = 0;
    }
#ifdef __MWERKS__
    WINDOW = PREVIEW->PANES.DATA[i];
    if (WINDOW->ACTIVE != 0) {
#else
    WINDOW = PREVIEW->PANES[i];
    if (WINDOW != NULL && WINDOW->ACTIVE != 0) {
#endif
      PREVIEW->FOCUS = WINDOW;
      ToolWinFocus(PREVIEW->FOCUS);
      PREVIEW->FOCUS_INDEX = i;
    }
  }
}

inline BattlePreview::~BattlePreview() {
  PREVIEW_IS_OPEN = 0;
#ifndef __MWERKS__
  for (s32 i = 0; i < WINDOW_COUNT; ++i) {
    delete PANES[i];
  }
  PREVIEW_WIN = NULL;
  CLASS_WIN = NULL;
  ANIME_WIN = NULL;
  ANIME_CONTROL = NULL;
  lbl_80375BC0 = NULL;
  BATTLE_WIN = NULL;
  WEAPON_WIN = NULL;
  TEXTURE_WIN = NULL;
  SCENERY_WIN = NULL;
  lbl_80375E50 = NULL;
#endif
  delete LAYOUT;
  LAYOUT = 0;
#ifdef __MWERKS__
  free_battle_param((BattleParamStrings *)lbl_80376528);
#else
  port_cfg_destroy(lbl_80376528);
  lbl_80376528 = NULL;
#endif
  BattleSubClose();
  if (MOTIONS != NULL) {
    CacheRelease(MOTIONS);
  }
  BattleArchiveRelease(&ARCHIVE);
  MapFree(0);
}

static inline u32 pressed_buttons() {
  u32 HELD = PLAYER_PAD->held;
  return HELD & (PLAYER_PAD->prev ^ HELD);
}

// a tick of the preview. a fight or a class change that was asked for runs first, without the terrain of the preview, which comes back
// afterwards. z goes to the next window, and with none in the layout's way the pad moves the camera
void PreviewTick(Proc802B0BB8 *PROC) {
  BattlePreview *PREVIEW;

  if (PREVIEW_FIGHT_ASKED) {
    BATTLE_PREVIEW->LAYOUT->v6("BattleTerrain", "bg");
    BattleSubClose();
    ProcGoto(PROC, 1);
    if (!PREVIEW_FIGHT_REPEATS) {
      PREVIEW_FIGHT_ASKED = 0;
    }
    return;
  }
  if (PREVIEW_CLASS_CHANGE_ASKED) {
    BATTLE_PREVIEW->LAYOUT->v6("BattleTerrain", "bg");
    ProcGoto(PROC, 2);
    PREVIEW_CLASS_CHANGE_ASKED = 0;
    return;
  }
  if (!PREVIEW_HAS_TERRAIN) {
    BattleSubOpen();
    PREVIEW = BATTLE_PREVIEW;
    take_terrain(PREVIEW, 0);
    PREVIEW_HAS_TERRAIN = 1;
  }
  PREVIEW = BATTLE_PREVIEW;
  AnimeControlUpdate(ANIME_CONTROL, 1);
  if (pressed_buttons() & PAD_KEY_Z) {
    focus_next(PREVIEW);
  }
  if (PREVIEW->FOCUS != 0) {
    ToolWinUpdate(PREVIEW->FOCUS);
    if (PREVIEW->FOCUS->ACTIVE == 0) {
      focus_next(PREVIEW);
    }
  }
  if (!LayoutPadIsUsed(PREVIEW->LAYOUT)) {
    PreviewMoveCamera(PREVIEW);
  }
  // the weapon leaves the hand in the animation of a throw
  if (PREVIEW->ACTOR != NULL && (u8)ActorWidgetHasMark(PORT_CAST(Actor800E68A4 *, PREVIEW->ACTOR), MOTION_KEY_RELEASE) &&
      BattleActorGetWeaponStyle(PREVIEW->ACTOR) == WEAPON_STYLE_THROW && BattleActorGetWeaponType(PREVIEW->ACTOR) != WEAPON_TYPE_BOW) {
    BattleActorShoot(PREVIEW->ACTOR);
  }
  if (PREVIEW->DONE == 0 && PREVIEW->LAYOUT != NULL) {
#ifdef __MWERKS__
    PREVIEW->LAYOUT->v13(1);
    PREVIEW->LAYOUT->v14();
    PREVIEW->LAYOUT->v16(0, 0);
    PREVIEW->LAYOUT->v15();
#else
    LayoutUpdate(PREVIEW->LAYOUT, 1);
    LayoutPlace(PREVIEW->LAYOUT);
    LayoutDraw(PREVIEW->LAYOUT);
    LayoutAfterDraw(PREVIEW->LAYOUT);
#endif
    BattleQueueScreenPasses();
  }
  if (PREVIEW->DONE != 0) {
#ifdef __MWERKS__
    delete BATTLE_PREVIEW;
#else
    BATTLE_PREVIEW->~BattlePreview();
    __dl__FPv(BATTLE_PREVIEW);
#endif
    ProcWake(PROC);
  }
}

// opens the battle preview and waits until it ends
void PreviewOpen(Proc802B0BB8 *PARENT) {
  BattlePreview *PREVIEW;
  Fog80067510 *FOG;

  DebugPrint("BattlePreview\012");
  PREVIEW_IS_OPEN = 1;
  FOG = (Fog80067510 *)FogGet();
  FOG->KIND = 0;
  PREVIEW = (BattlePreview *)__nw__FUl(sizeof(BattlePreview));
  if (PREVIEW != NULL) {
#ifdef __MWERKS__
    PREVIEW = PreviewCreate(PREVIEW);
#else
    PREVIEW = PreviewCreate(::new (PREVIEW) BattlePreview());
#endif
  }
  BATTLE_PREVIEW = PREVIEW;
  ProcStartBlocking(PREVIEW_SCRIPT, PARENT);
}

}

// label 1 runs a fight and label 2 a class change, each with a fade before and after, and back to the preview
PORT_SECTION(".data") ProcWord PREVIEW_SCRIPT[26] = {
  0x00002003, (ProcWord)"E_BattlePreview",
  0x00001001,
  0x0000201A, (ProcWord)&PreviewTick,
  0x0003100C,
  0x00011001,
  0x00022102, 0x000001F4,
  0x0000200F, (ProcWord)&BattleEntry,
  0x0000100A,
  0x00022102, 0x000001F4,
  0x0000100C,
  0x00021001,
  0x00022102, 0x000001F4,
  0x0000200F, (ProcWord)&ClassChangeEntry,
  0x0000100A,
  0x00022102, 0x000001F4,
  0x0000100C,
  0x00031001,
  0x00000000
};

PORT_SECTION(".data") void *PREVIEW_TEXTURE_ENDINGS[4] = {(void *)"_b.tpl", (void *)".tpl", (void *)".tpl", (void *)0};
