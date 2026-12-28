#include "m2c/m2c_prelude.h"
#include "game/menu/menu_model_cxx.h"
#include "game/menu/class_tags.h"
#include "game/unit/skill_ids.h"
#include "game/text/text_colors.h"
#include "game/unit/unit_ids.h"
#include "game/screen/class_change_script.h"
#include "game/menu/question_menu_vtbl.h"
#include "game/menu/menu_window_vtbl.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/menu/menu_item_vtbl.h"
#include "game/menu/menu_vtables.h"
#include "game/native_vtbl.h"
#include "game/map/mu_effect_work.h"
#include "game/system/proc_record.h"
#include "game/map/mind_record.h"
#include "game/battle/battle_record.h"
#include "game/map/game_state.h"
#include "game/system/database_tables.h"
#include "game/system/game_flags.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/gfx/camera_record.h"
#include "game/map/map_record.h"
#include "game/model/node.h"
#include "game/gxcolor.h"
#include "game/item/item_ids.h"
#include "game/mtx.h"
#include "game/battle/string_tree.h"
#include "game/battle/camera_anime_widget.h"
#include "game/res_name.h"
#include "game/sound/sound_slots.h"
#include "game/game_new.h"
#include "game/battle/battle_runtime.h"
#ifndef __MWERKS__
#include "game/widget/layout_record.h"
#include "game/str_lifecycle.h"
#endif
PORT_C_BEGIN
#include "game/proto/text_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/map_functions.h"
#include "game/proto/map_is_loaded.h"
#include "game/proto/map_functions_apart.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/model_functions.h"
#include "game/proto/widget_functions.h"
#include "game/proto/battle_functions.h"
#include "game/proto/battle_side_clear.h"
#include "game/proto/menu_providers.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/text_draw.h"
#include "game/proto/bmap_main.h"
#include "game/proto/map_unload.h"
#include "game/proto/map_buildings.h"
#include "game/proto/mu_effect.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/file_cache.h"
#include "game/proto/GActor.h"
#include "game/proto/GAnim.h"
#include "game/proto/skeleton.h"
#include "game/proto/GCamera.h"
#include "game/proto/model_file.h"
#include "game/proto/menu_frames.h"
#include "game/proto/item_draw.h"
#include "game/proto/arena.h"
#include "game/proto/actor_widget.h"
#include "game/proto/sound_manager.h"
#include "game/proto/bm_state.h"
#include "game/proto/bases_draw.h"
#include "game/proto/bases_main.h"
#include "game/proto/text_color_get.h"
#include "game/proto/level_up.h"
#include "game/proto/report_box.h"
#include "game/proto/battle_scene_effects.h"
#include "game/proto/camera_anime.h"
#include "game/proto/class_change.h"
PORT_C_END
#pragma cplusplus on
#include "game/proto/text_functions.h"
#include "game/proto/menu.h"
#include "game/screen/class_change_choices.h"
#include "game/screen/color_change_work.h"
#include "game/screen/class_change_work.h"
#include "game/widget/res_iface.h"
#include "game/battle/ui_ifaces.h"
#include "game/menu/menu_item_at.h"
#define STR_ARRAYS
#include "game/str_class_views.h"
#include "game/widget/texdb_class_views.h"
#undef NULL
#define NULL 0
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off

// the strings in the order the original has them
static void tu_pool_strings(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\202\310\202\265";
  P[5] = "\203v\203\214\203C\203\204\201[";
  P[6] = "\202b\202o";
  P[7] = "Terminate";
  P[8] = "Skip";
  P[9] = "Opened";
  P[10] = "Mine";
  P[11] = "Fragile";
  P[12] = "Unused";
  P[13] = "Torch";
  P[14] = "Shooter";
  P[15] = "Unused2";
  P[16] = "Pit";
  P[17] = "Rock";
  P[18] = "Tmp";
  P[19] = "DoorOpened";
  P[20] = "RoofOpened";
  P[21] = "TBoxOpened";
  P[22] = "VillageVisited";
  P[23] = "VillageDestroyed";
  P[24] = "FalledPit";
  P[25] = "FalledRock";
  P[26] = "Animated";
  P[27] = "Hide";
  P[28] = "E_ColorChange";
  P[29] = "E_CCCam";
  P[30] = "\216\251\214R";
  P[31] = "\223G\214R";
  P[32] = "\222\206\227\247";
  P[33] = "\226\241\225\373";
  P[34] = "E_CC";
  P[35] = "CC";
  P[36] = "MCA_SW";
  P[37] = "MCA_LA";
  P[38] = "MCA_AX";
  P[39] = "MCA_BW";
  P[40] = "MCA_FI";
  P[41] = "MCA_TH";
  P[42] = "MCA_WD";
  P[43] = "MCA_RD";
  P[44] = "MCA_KN";
  P[45] = "MNT_SW";
  P[46] = "MNT_LA";
  P[47] = "MNT_AX";
  P[48] = "MNT_BW";
  P[49] = "MNT_FI";
  P[50] = "MNT_TH";
  P[51] = "MNT_WD";
  P[52] = "MNT_RD";
  P[53] = "MNT_KN";
  P[54] = "MNT_AWL";
  P[55] = "GameController";
  P[56] = "BGM_BTL_CLASS_CHANGE1";
  P[57] = "EID_CLASSCHANGE";
  P[58] = "zu/";
  P[59] = "/";
  P[60] = "_no.pak";
  P[61] = ".tpl";
  P[62] = "PID_IKE";
  P[63] = "zbg/";
  P[64] = "TEXT";
  P[65] = "param.dbx";
  P[66] = "roomFlag";
  P[67] = "footEffect";
  P[68] = "footSound";
  P[69] = ".gs";
  P[70] = ".g";
  P[71] = ".ga";
  P[72] = "l_hand";
  P[73] = "r_hand";
  P[74] = "";
  P[75] = "+";
  P[76] = "xwp/";
  P[77] = ".cmp";
  P[78] = "zdbx/";
  P[79] = "jobList.dbx";
  P[80] = "class";
  P[81] = "JobList";
  P[82] = "=";
  P[83] = ".dbx";
  P[84] = "model";
  P[85] = "no_\221\322\213@";
  P[86] = "_prm.dbx";
  P[87] = "texnum";
  P[88] = "xcam/";
  P[89] = "class_chg.dbx";
  P[90] = "CameraAnime";
  P[91] = "class_chg";
  P[92] = "string compare: pos > len\012";
  P[93] = "basic_string::substr pos out of range\012";
  P[94] = "basic_string::assign pos out of range";
  P[95] = "basic_string::append pos out of range";
  P[96] = "string constructor: n > max_size\012";
  P[97] = "string copy constructor: pos > str len\012";
  P[98] = "basic_string::length error.  Resizing out of range\012";
  P[99] = "Memory allocation failure";
  P[100] = "basic_string::replace pos out of range\012";
  P[101] = "basic_string::length error\012";
  P[102] = "tree::insert length error\012";
  P[103] = "MNT_CCADDN";
  P[104] = "MNT_AWLH";
  P[105] = "SFX_SYS_ATT_WINDOW_OPEN1";
  P[106] = "SFX_SYS_ATT_WINDOW_CLOSE1";
  P[107] = "SFX_SYS_SELECT3";
  P[108] = "SFX_SYS_CANCEL1";
  P[109] = "SFX_SYS_MISS1";
  P[110] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
  P[111] = "N/A";
  P[112] = "DefaultMenuItem";
  P[113] = "\203w\203\213\203v\203f\203t\203H\203\213\203g\217\356\225\361";
}

extern "C" {
#ifdef PORT_GAME_SDK
u32 strlen(const char *TEXT);
char *strcpy(char *DEST, const char *SOURCE);
char *strncpy(char *DEST, const char *SOURCE, u32 LENGTH);
#endif
char *UnitGetModelName(Battle8033AEACSide *SIDE);
void NameMapClear(void *MAP);
#ifdef __MWERKS__
StrPair800D6218 *StrTreeGetEntry(StrTree800D6218 *TREE, const StrRaw *KEY);
void StrTreeDeleteNodes(StrTree800D6218 *TREE, RbNode *NODE);
s32 StrFindChars(const StrRaw *STRING, const char *TEXT, u32 START, u32 LENGTH);
Str StrSubstring(const Str &STRING, u32 START, u32 LENGTH);
void StrTreeInit(StrTree800D6218 *TREE, const Alloc &COMPARE = Alloc(), const Alloc &ALLOCATOR = Alloc());
#endif
}

#ifndef __MWERKS__
// the string functions with the class of str.h, as in str_class_views.h
static inline void StrAppend(Str *STRING, const Str &SOURCE, u32 START, u32 LENGTH) {
  StrRaw RESULT = port_str_view(*STRING);
  const StrRaw INPUT = port_str_view(SOURCE);
  StrAppend(&RESULT, &INPUT, START, LENGTH);
  STRING->a = RESULT.size;
  STRING->b = RESULT.cap;
  STRING->p = RESULT.data;
}

static inline Str StrSubstring(const Str &STRING, u32 START, u32 LENGTH) {
  const StrRaw SOURCE = port_str_view(STRING);
  StrRaw RESULT;
  StrSubstring(&RESULT, &SOURCE, START, LENGTH);
  return port_str_adopt(RESULT);
}
#endif

// names by a key, a map of the c++ library over its tree
struct NameTree {
  StrTree800D6218 TREE;
  NameTree() { StrTreeInit(&TREE); }
#ifdef __MWERKS__
  ~NameTree() {
    if (TREE.HEAD.l != NULL) {
      StrTreeDeleteNodes(&TREE, TREE.HEAD.l);
    }
  }
#else
  ~NameTree() { port_str_tree_destroy(&TREE); }
#endif
};

struct NameMap : NameTree {
  // the name for a key, an empty one is added when there is none
  Str &operator[](const Str &KEY) { return *(Str *)&StrTreeGetEntry(&TREE, (const StrRaw *)&KEY)->VALUE; }
  void clear() { NameMapClear(this); }
};

static inline s32 compare(const Str &STRING, const char *TEXT, u32 LENGTH) {
  return StrCompare(&STRING, 0, STRING.a, TEXT, LENGTH);
}

// 0 when they are the same
static inline s32 compare(const Str &STRING, const char *TEXT) {
  return compare(STRING, TEXT, strlen(TEXT));
}

static inline void append(Str *STRING, const char *TEXT) {
  StrAppendChars(STRING, (sptr)TEXT, strlen(TEXT));
}

static inline void append(Str *STRING, const Str &SOURCE) {
  StrAppend(STRING, SOURCE, 0, -1);
}

inline Name::Name(const char *TEXT) {
  strncpy(s, TEXT, sizeof(s));
}

struct ArmyNames {
  const char *NAMES[4];
};

#ifdef __MWERKS__
// a file of the layout editor (layout_record.h)
struct Layout {
  u8 BYTES[0x48];
};
#endif

// which of the two a thing of the scene is for: the unit before the change and after it, the sides of the battle record
#define BEFORE_CHANGE 0
#define AFTER_CHANGE 1

// the files of the scene hang together by names, which it looks up at the start
struct ClassChangeScene {
  void *ARCHIVE;
  // the folder in zu/ for a class or a person, from zdbx/jobList.dbx
  NameMap MODEL_NAMES;
  // what the files of the two actors are called in their folder
  Str TEXTURES[2];
  Str ANIMATIONS[2];
  Str MODELS[2];
  // the keys of the person, the class and the person's own model
  Str PERSONS[2];
  Str CLASSES[2];
  Str PERSON_MODELS[2];
  // where the weapon is held
  s32 HAND_JOINT;
  // what param.dbx says about the ground
  s32 ROOM_FLAG;
  s32 FOOT_EFFECT;
  s32 FOOT_SOUND;
  void *ACTOR_FILES;
  GNode *ACTOR;
  GNode *ACTOR_SHADOW;
  void *WEAPON_FILES;
  GNode *WEAPON;
  GNode *WEAPON_SHADOW;
  void *SKY_FILES;
  GNode *SKY;
  s32 TICKS;
#ifndef __MWERKS__
  ClassChangeScene()
    : ARCHIVE(NULL), HAND_JOINT(0), ROOM_FLAG(0), FOOT_EFFECT(0), FOOT_SOUND(0), ACTOR_FILES(NULL), ACTOR(NULL), ACTOR_SHADOW(NULL),
      WEAPON_FILES(NULL), WEAPON(NULL), WEAPON_SHADOW(NULL), SKY_FILES(NULL), SKY(NULL), TICKS(0) {}
  static void *operator new(PORT_SIZE_T SIZE) throw() { return __nw__FUl(SIZE); }
  static void operator delete(void *SCENE) throw() { __dl__FPv(SCENE); }
#endif
};

extern "C" {
extern ProcWord COLOR_CHANGE_SCRIPT[];
extern ProcWord CC_CAM_SCRIPT[];
extern ProcWord CLASS_CHANGE_SCRIPT[];
extern ProcWord CLASS_CHANGE_CHOICE_SCRIPT[];
extern void *WEAPON_KIND_LABELS[];
extern void *WEAPON_KIND_NAMES[];
extern void *CLASS_CHANGE_UNIT;
#ifdef __MWERKS__
// the entries of the menu and the menu
extern u8 lbl_80343270[];
extern u8 lbl_80343278[];
extern u8 lbl_80343280[];
extern u8 lbl_80343288[];
extern u8 lbl_80343290[];
extern u8 lbl_80343298[];
extern u8 lbl_803432A0[];
extern u8 lbl_803432A8[];
extern u8 lbl_803432B0[];
extern ClassChangeChoices CLASS_CHANGE_MENU;
extern u8 lbl_80290128[];
extern void *CLASS_CHANGE_MENU_ITEMS[];
extern void *CLASS_CHANGE_MENU_SLOTS[];
extern void *CLASS_CHANGE_ITEM_SLOTS[];
void *__nw__FUl(u32 SIZE);
void __dl__FPv(void *OBJECT);
Layout *LayoutConstruct(Layout *LAYOUT, s32 CONTEXT, const Str &PATH);
void LayoutAddFile(Layout *LAYOUT, const Str &PATH);
ItemSlot *ItemSlotDestroy(ItemSlot *SLOT, s16 FLAGS);
void __destroy_arr(void *ARRAY, ItemSlot *(*DESTROY)(ItemSlot *SLOT, s16 FLAGS), u32 SIZE, u32 COUNT);
#endif

// what fills the time of the scene, one step after the other (ClassChangeSceneUpdate)
enum ClassChangeStep {
  STEP_WAIT,
  STEP_EFFECT,
  STEP_CHANGE,
  STEP_SHOW_NEW,
  STEP_WAIT_EFFECT,
  STEP_PANEL,
  STEP_CHOOSE,
  STEP_DONE,
  // nothing goes there
  STEP_DUMP
};

// the labels of the script CLASS_CHANGE_SCRIPT
enum ClassChangeLabel {
  AT_SCENE = 10,
  AT_END = 99
};

// nothing was picked in the menu of weapons
#define NO_CHOICE 0xFF

// milliseconds
#define SOUND_FADE 1000

#define CLASS_CHANGE_OF(PROC) PROC_VIEW_OF(ClassChangeProc, PROC)

void JointUndoOrientation(SkeletonJoint *JOINT, Mtx OUT);
#ifdef PORT_GAME_SDK
void PSMTXScale(Mtx MATRIX, f32 X, f32 Y, f32 Z);
void PSMTXRotRad(Mtx MATRIX, char AXIS, f32 ANGLE);
void PSMTXConcat(const Mtx FIRST, const Mtx SECOND, Mtx RESULT);
void PSMTXCopy(const Mtx SOURCE, Mtx DEST);
void PSMTXMultVec(const Mtx MATRIX, const Vec *SOURCE, Vec *DEST);
void PSVECAdd(const Vec *FIRST, const Vec *SECOND, Vec *RESULT);
#endif

void ClassChangeShowChoice(Proc802B0BB8 *PARENT);
void ClassChangeOpenChoices(Proc802B0BB8 *PARENT);
void ClassChangeReopenBase(ClassChangeProc *PROC);
void ClassChangeLeaveBase(ClassChangeProc *PROC);
void ClassChangeInit(ClassChangeProc *PROC);
void ClassChangeKill(ClassChangeProc *PROC);
void ClassChangeApply(ClassChangeProc *PROC);
void ClassChangeHoldEvent(ClassChangeProc *PROC);
void ClassChangeLoadMap(ClassChangeProc *PROC);
void ClassChangeFreeMap(ClassChangeProc *PROC);
void ClassChangeResumeSound(void);
void ClassChangeStopMusic(ClassChangeProc *PROC);
void ClassChangePlayMusic(ClassChangeProc *PROC);
void ClassChangePauseSound(void);
void ClassChangeSceneDelete(ClassChangeProc *PROC);
void ClassChangeTick(ClassChangeProc *PROC);
void ClassChangeMakeScene(ClassChangeProc *PROC);
void CCCamMove(CCCameraProc *PROC);
void CCCamNextKey(CCCameraProc *PROC);
void CCCamKill(CCCameraProc *PROC);
void CCCamInit(CCCameraProc *PROC);
void CCCamReadKey(CCCameraProc *PROC);
void ColorChangeUpdate(ColorChangeProc *CHANGE);
void ColorChangeWait(ColorChangeProc *CHANGE);

void ClassChangeSceneUpdate(ClassChangeProc *PROC);
void ClassChangeSceneCreate(ClassChangeProc *PROC);
void ClassChangeSceneLoadActor(ClassChangeScene *SCENE, s32 SIDE);
Str ClassChangeSceneFindModel(ClassChangeScene *SCENE, s32 SIDE);
void ClassChangeSceneDraw(ClassChangeProc *PROC);
void ClassChangeSceneLoadWeapon(ClassChangeScene *SCENE);
void ClassChangeSceneLoadSky(ClassChangeScene *SCENE, const char *NAME);
void ClassChangeSceneReadNames(ClassChangeScene *SCENE);

#pragma force_active on

PORT_SECTION(".rodata") Vec CC_CAM_START = {0.0f, 0.0f, 0.0f};
// what the texture of a person goes by in its file when the army decides it: "own army", "enemy army", "neutral", "allies"
extern const ArmyNames ARMY_TEXTURE_NAMES = {{"\216\251\214R", "\223G\214R", "\222\206\227\247", "\226\241\225\373"}};

// an actor changes its colour
PORT_SECTION(".data") ProcWord COLOR_CHANGE_SCRIPT[7] = {
  0x00002003, (ProcWord)"E_ColorChange",
  0x0000201A, (ProcWord)&ColorChangeWait,
  0x0000201A, (ProcWord)&ColorChangeUpdate,
  0x00000000
};

// the camera. it stands still until the scene has been made
PORT_SECTION(".data") ProcWord CC_CAM_SCRIPT[16] = {
  0x00002003, (ProcWord)"E_CCCam",
  0x0000200F, (ProcWord)&CCCamInit,
  0x00002004, (ProcWord)&CCCamKill,
  0x0000100A,
  0x00001001,
  0x0000100B,
  // one round for each key
  0x000A1001,
  0x0000200F, (ProcWord)&CCCamNextKey,
  0x0000201A, (ProcWord)&CCCamMove,
  0x000A100C,
  0x00000000
};

// a class change
PORT_SECTION(".data") ProcWord CLASS_CHANGE_SCRIPT[69] = {
  0x00002003, (ProcWord)"E_CC",
  0x0000200F, (ProcWord)&ClassChangeHoldEvent,
  0x00001104,
  0x0000100A,
  0x0000200F, (ProcWord)&ClassChangeInit,
  // the screen goes black, and the base or the map goes away
  0x0000200F, (ProcWord)&ClassChangePauseSound,
  0x00032102, 0x0000010A,
  0x00001104,
  0x0000100A,
  0x0000200F, (ProcWord)&ClassChangeLeaveBase,
  0x0000200F, (ProcWord)&ClassChangeFreeMap,
  0x0000100A,
  0x0000200F, (ProcWord)&BMapFreeHeap,
  0x0000100A,
  0x0000100C,
  // comes from a battle
  0x000A1001,
  0x0010100A,
  0x00001001,
  0x0000200F, (ProcWord)&ClassChangeApply,
  0x00002004, (ProcWord)&ClassChangeKill,
  0x00003105, (ProcWord)"CC", 0x00800000,
  0x0000100A,
  // the scene
  0x0000200F, (ProcWord)&ClassChangePlayMusic,
  0x0000200F, (ProcWord)&ClassChangeMakeScene,
  0x00022102, 0x0000010A,
  0x00001104,
  0x0000201A, (ProcWord)&ClassChangeTick,
  // everything comes back
  0x0000200F, (ProcWord)&ClassChangeStopMusic,
  0x00032102, 0x0000010A,
  0x00001104,
  0x0002100A,
  0x0000200F, (ProcWord)&ClassChangeSceneDelete,
  0x0000100A,
  0x00001106,
  0x0000200F, (ProcWord)&BMapMakeHeap,
  0x0000100A,
  0x0000200F, (ProcWord)&ClassChangeResumeSound,
  0x0000200F, (ProcWord)&ClassChangeLoadMap,
  0x0000100A,
  0x0000200F, (ProcWord)&ClassChangeReopenBase,
  0x0000100A,
  0x00022102, 0x0000010A,
  0x00001104,
  0x00631001,
  0x00000000
};

// the messages with the names of the kinds: in the menu, and in the text about a picked one
PORT_SECTION(".data") void *WEAPON_KIND_LABELS[9] = {
  (void *)"MCA_SW", (void *)"MCA_LA", (void *)"MCA_AX", (void *)"MCA_BW", (void *)"MCA_FI",
  (void *)"MCA_TH", (void *)"MCA_WD", (void *)"MCA_RD", (void *)"MCA_KN"
};

PORT_SECTION(".data") void *WEAPON_KIND_NAMES[9] = {
  (void *)"MNT_SW", (void *)"MNT_LA", (void *)"MNT_AX", (void *)"MNT_BW", (void *)"MNT_FI",
  (void *)"MNT_TH", (void *)"MNT_WD", (void *)"MNT_RD", (void *)"MNT_KN"
};

// the entries of the menu, one for each kind
#ifdef __MWERKS__
PORT_SECTION(".data") void *CLASS_CHANGE_MENU_ITEMS[10] = {
  lbl_80343270, lbl_80343278, lbl_80343280, lbl_80343288, lbl_80343290,
  lbl_80343298, lbl_803432A0, lbl_803432A8, lbl_803432B0, 0
};
#else
static ClassChangeChoice CLASS_CHANGE_CHOICES[9];
static Item8028E4B4 *const CLASS_CHANGE_ENTRIES[] = {
  &CLASS_CHANGE_CHOICES[0], &CLASS_CHANGE_CHOICES[1], &CLASS_CHANGE_CHOICES[2], &CLASS_CHANGE_CHOICES[3], &CLASS_CHANGE_CHOICES[4],
  &CLASS_CHANGE_CHOICES[5], &CLASS_CHANGE_CHOICES[6], &CLASS_CHANGE_CHOICES[7], &CLASS_CHANGE_CHOICES[8], NULL
};
ClassChangeChoices CLASS_CHANGE_MENU;
#endif

// lets the player pick a weapon and says which it is
PORT_SECTION(".data") ProcWord CLASS_CHANGE_CHOICE_SCRIPT[11] = {
  0x0000200F, (ProcWord)&BasesPicturesLoad,
  0x00002004, (ProcWord)&BasesPicturesRelease,
  0x0000200F, (ProcWord)&ClassChangeOpenChoices,
  0x000A100A,
  0x0000200F, (ProcWord)&ClassChangeShowChoice,
  0x0000100A,
  0x00000000
};

// says which weapon the unit can use now
void ClassChangeShowChoice(Proc802B0BB8 *PARENT) {
  MessageSetVariable(0, MessageGet((char *)WEAPON_KIND_NAMES[lbl_802F99A8.VALUE]));
  ReportOpen(MessageGet("MNT_AWL"), NULL, PARENT, 0);
}

// opens the menu in which the player picks a weapon for the new class
void ClassChangeOpenChoices(Proc802B0BB8 *PARENT) {
  MenuOpen(&CLASS_CHANGE_MENU, PARENT, 0);
}

// a class change in the base after bonus experience. the base closes and opens again when it is over
void ClassChangeOpenAtExp(sptr UNIT, void *BASE) {
  ClassChangeProc *PROC = CLASS_CHANGE_OF(ProcStartBlocking(CLASS_CHANGE_SCRIPT, ProcFindByName("GameController")));
  PROC->W.UNIT = (Unit802BB9C4 *)UNIT;
  PROC->W.ORIGIN = CLASS_CHANGE_AT_EXP;
  ProcStartBlocking(lbl_803751A0, (Proc802B0BB8 *)BASE);
}

// the same after a master seal was used in the outfit
void ClassChangeOpenAtOutfit(void *UNIT, void *BASE) {
  ClassChangeProc *PROC = CLASS_CHANGE_OF(ProcStartBlocking(CLASS_CHANGE_SCRIPT, ProcFindByName("GameController")));
  PROC->W.UNIT = (Unit802BB9C4 *)UNIT;
  PROC->W.ORIGIN = CLASS_CHANGE_AT_OUTFIT;
  ProcStartBlocking(lbl_803751A0, (Proc802B0BB8 *)BASE);
}

// a class change after a battle with its scene
void ClassChangeOpenAfterBattle(void *UNIT, sptr PARENT) {
  ClassChangeProc *PROC = CLASS_CHANGE_OF(ProcStartBlocking(CLASS_CHANGE_SCRIPT, (Proc802B0BB8 *)PARENT));
  PROC->W.UNIT = (Unit802BB9C4 *)UNIT;
  PROC->W.ORIGIN = CLASS_CHANGE_AFTER_BATTLE;
}

// a class change on the map
void ClassChangeOpen(void *UNIT, Proc802B0BB8 *PARENT) {
  ClassChangeProc *PROC = CLASS_CHANGE_OF(ProcStartBlocking(CLASS_CHANGE_SCRIPT, PARENT));
  PROC->W.UNIT = (Unit802BB9C4 *)UNIT;
  PROC->W.ORIGIN = CLASS_CHANGE_ON_MAP;
}

// opens the base again where it was left
void ClassChangeReopenBase(ClassChangeProc *PROC) {
  switch (PROC->W.ORIGIN) {
  case CLASS_CHANGE_AT_EXP:
    BasesOpenAtExp(PROC_OF(PROC)->PARENT);
    ProcGoto(PROC_OF(PROC), AT_END);
    return;
  case CLASS_CHANGE_AT_OUTFIT:
    BasesOpenAtOutfit(PROC_OF(PROC)->PARENT);
    ProcGoto(PROC_OF(PROC), AT_END);
    return;
  }
}

// closes the base
void ClassChangeLeaveBase(ClassChangeProc *PROC) {
  switch (PROC->W.ORIGIN) {
  case CLASS_CHANGE_AT_EXP:
  case CLASS_CHANGE_AT_OUTFIT:
    BasesEnd(PROC);
    break;
  }
}

void ClassChangeInit(ClassChangeProc *PROC) {
  PROC->W.MUSIC = -1;
  PROC->W.MAP_WAS_LOADED = 1;
  PROC->W.SAVED_ATTACKER = NULL;
  PROC->W.SAVED_DEFENDER = NULL;
  switch (PROC->W.ORIGIN) {
  case CLASS_CHANGE_AFTER_BATTLE:
    ProcGoto(PROC_OF(PROC), AT_SCENE);
    break;
  }
}

#ifdef __MWERKS__
// deletes a side of the battle record. it is a class over several others, which have nothing of their own to clean up
static inline void delete_side(Battle8033AEACSide *SIDE) {
  if (SIDE != NULL) {
    BattleSideClear(SIDE);
    ItemSlotDestroy(&SIDE->HELD, -1);
    ItemSlotDestroy(&SIDE->WEAPON, -1);
    if (SIDE != NULL) {
      if (SIDE != NULL) {
        if (SIDE != NULL) {
          if (SIDE != NULL) {
            if (SIDE != NULL) {
              if (SIDE != NULL) {
                if (SIDE != NULL) {
                  __destroy_arr(&SIDE->unit.ITEMS[4], ItemSlotDestroy, sizeof(ItemSlot), 4);
                  __destroy_arr(SIDE->unit.ITEMS, ItemSlotDestroy, sizeof(ItemSlot), 4);
                }
              }
            }
          }
        }
      }
    }
    __dl__FPv(SIDE);
  }
}
#else
static inline void delete_side(Battle8033AEACSide *SIDE) {
  port_battle_destroy_side(SIDE);
  __dl__FPv(SIDE);
}
#endif

// the end: the event can be skipped again if it could before, the battle record is as it was, and the unit can use the weapon
// that was picked
void ClassChangeKill(ClassChangeProc *PROC) {
  Unit802BB9C4 *UNIT;

  if (PROC->W.NO_SKIP == 0) {
    lbl_803753B0 &= ~EVENT_NO_SKIP;
  }
  if (PROC->W.SAVED_ATTACKER != NULL) {
    BattleSideCopy((char *)&lbl_8033AEAC, (char *)PROC->W.SAVED_ATTACKER);
    delete_side(PROC->W.SAVED_ATTACKER);
    PROC->W.SAVED_ATTACKER = NULL;
  }
  if (PROC->W.SAVED_DEFENDER != NULL) {
    BattleSideCopy((char *)&lbl_8033AEAC.sides[1], (char *)PROC->W.SAVED_DEFENDER);
    delete_side(PROC->W.SAVED_DEFENDER);
    PROC->W.SAVED_DEFENDER = NULL;
  }
  if (lbl_802F99A8.VALUE != NO_CHOICE) {
    UNIT = PROC->W.UNIT;
    switch (lbl_802F99A8.VALUE) {
    case ITEM_KIND_SWORD:
      SkillSetAdd(UNIT->SKILLW, SID_EQSW);
      break;
    case ITEM_KIND_LANCE:
      SkillSetAdd(UNIT->SKILLW, SID_EQLA);
      break;
    case ITEM_KIND_AXE:
      SkillSetAdd(UNIT->SKILLW, SID_EQAX);
      break;
    case ITEM_KIND_BOW:
      SkillSetAdd(UNIT->SKILLW, SID_EQBW);
      break;
    case ITEM_KIND_ROD:
      SkillSetAdd(UNIT->SKILLW, SID_EQRD);
      break;
    case ITEM_KIND_KNIFE:
      SkillSetAdd(UNIT->SKILLW, SID_EQUIPKNIFE);
      break;
    }
    UnitAddSkillRanks(UNIT);
  }
}

static inline Battle8033AEACSide *new_side(void) {
  Battle8033AEACSide *SIDE = (Battle8033AEACSide *)__nw__FUl(sizeof(Battle8033AEACSide));
  if (SIDE) {
    SIDE = BattleSideConstruct(SIDE);
  }
  return SIDE;
}

// changes the class of the unit. the battle record gets the unit as it was and as it is now, for the scene and the panel
void ClassChangeApply(ClassChangeProc *PROC) {
  Battle8033AEACSide *DEFENDER;

  if (lbl_8033AEAC.sides[0].unit.PERSON != NULL) {
    PROC->W.SAVED_ATTACKER = new_side();
    BattleSideCopy((char *)PROC->W.SAVED_ATTACKER, (char *)&lbl_8033AEAC.sides[0]);
  }
  DEFENDER = &lbl_8033AEAC.sides[1];
  if (DEFENDER->unit.PERSON != NULL) {
    PROC->W.SAVED_DEFENDER = new_side();
    BattleSideCopy((char *)PROC->W.SAVED_DEFENDER, (char *)DEFENDER);
  }
  lbl_802F99A8.VALUE = NO_CHOICE;
  BattleSetUpClassChange((Battle8033AEAC *)&lbl_8033AEAC.sides[0], PROC->W.UNIT);
  UnitPromote(PROC->W.UNIT);
}

// start doesn't skip the event while this runs
void ClassChangeHoldEvent(ClassChangeProc *PROC) {
  PROC->W.NO_SKIP = lbl_803753B0 & EVENT_NO_SKIP;
  lbl_803753B0 |= EVENT_NO_SKIP;
}

static inline u8 is_in_base(void) {
  Proc802B0BB8 *PROC = ProcFind(CLASS_CHANGE_SCRIPT);
  if (PROC != NULL) {
    switch (CLASS_CHANGE_OF(PROC)->W.ORIGIN) {
    case CLASS_CHANGE_AT_EXP:
    case CLASS_CHANGE_AT_OUTFIT:
      return 1;
    }
  }
  return 0;
}

// brings the map and the models of the units back
void ClassChangeLoadMap(ClassChangeProc *PROC) {
  if (PROC->W.MAP_WAS_LOADED) {
    BMLoadMap(&lbl_8033A708, lbl_8033A708.NAME);
    BMRestoreMapEvents(&lbl_8033A708);
  }
  if (is_in_base()) {
    UnitsLoadModels();
  } else {
    UnitsLoadModelsOnMap();
  }
  UnitsUpdatePlaces();
  UnitsRequestSmallFaces();
}

// makes room for the scene
void ClassChangeFreeMap(ClassChangeProc *PROC) {
  PROC->W.MAP_WAS_LOADED = MapIsLoaded(PROC);
  if (PROC->W.MAP_WAS_LOADED) {
    BMFreeMap(&lbl_8033A708, PROC);
  }
  UnitsFreeModels();
}

static inline void resume_music(s32 INDEX) {
  Slot80339F08 *SLOT = &BGM_SLOTS[INDEX];
  SoundMapMusicOn();
  SoundResume(SLOT, SOUND_FADE);
  SoundFadeTo((u8 *)SLOT, 100, SOUND_FADE);
}

void ClassChangeResumeSound(void) {
  resume_music(0);
}

void ClassChangeStopMusic(ClassChangeProc *PROC) {
  SoundStop(&BGM_SLOTS[(u8)PROC->W.MUSIC], SOUND_FADE);
}

void ClassChangePlayMusic(ClassChangeProc *PROC) {
  PROC->W.MUSIC = BGMPlay("BGM_BTL_CLASS_CHANGE1", 1);
}

void ClassChangePauseSound(void) {
  BGMPauseAll(SOUND_FADE);
  ENVStopAll(SOUND_FADE);
  SoundMapMusicOff();
}

static inline void set_color(GXColor *DEST, const GXColor &COLOR) {
  DEST->r = COLOR.r;
  DEST->g = COLOR.g;
  DEST->b = COLOR.b;
  DEST->a = COLOR.a;
}

static inline void set_up_color_change(ColorChangeProc *CHANGE, GNode *MODEL, GXColor FROM, GXColor TO, s32 DELAY) {
  CHANGE->W.MODEL = MODEL;
  CHANGE->W.DURATION = 300;
  set_color(&CHANGE->W.FROM, FROM);
  set_color(&CHANGE->W.TO, TO);
  CHANGE->W.DELAY = DELAY;
  CHANGE->W.ELAPSED = 0;
  ActorSetColor(MODEL, FROM.r, FROM.g, FROM.b);
  ActorSetAlpha(MODEL, FROM.a);
}

// takes an actor from one colour to the other, after DELAY ticks in the first one
static inline void change_color(GNode *MODEL, ClassChangeProc *PROC, const GXColor &FROM, const GXColor &TO, s32 DELAY) {
  ColorChangeProc *CHANGE = PROC_VIEW_OF(ColorChangeProc, ProcStart(COLOR_CHANGE_SCRIPT, PROC_OF(PROC)));
  set_up_color_change(CHANGE, MODEL, FROM, TO, DELAY);
}

static inline void change_colors(ClassChangeProc *PROC, const GXColor &FROM, const GXColor &TO, s32 DELAY) {
  GNode *ACTOR = PROC->W.SCENE->ACTOR;
  if (ACTOR != NULL) {
    change_color(ACTOR, PROC, FROM, TO, DELAY);
  }
  GNode *WEAPON = PROC->W.SCENE->WEAPON;
  if (WEAPON != NULL) {
    change_color(WEAPON, PROC, FROM, TO, DELAY);
  }
}

// the unit as it was goes, with its splashes and its changes of colour
static inline void delete_actor(ClassChangeScene *SCENE) {
#ifndef __MWERKS__
  if (SCENE == NULL) return;
#endif
  if (SCENE->ACTOR_FILES != NULL) {
    BattleLightRemoveActor(SCENE->ACTOR);
    SplashEnd();
    ProcEndScript(COLOR_CHANGE_SCRIPT);
    ActorDelete(SCENE->ACTOR_SHADOW);
    SCENE->ACTOR_SHADOW = NULL;
    ActorDelete(SCENE->ACTOR);
    SCENE->ACTOR = NULL;
    CacheRelease(SCENE->ACTOR_FILES);
    SCENE->ACTOR_FILES = NULL;
  }
}

static inline void preload_actor(ClassChangeScene *SCENE, s32 SIDE) {
  Str PATH(STR_NO_TEXT);
  Str NAME = ClassChangeSceneFindModel(SCENE, SIDE);
  Str FOLDER = StrConcatChars(StrConcatToChars("zu/", NAME), "/");
  PATH = StrConcatChars(StrConcat(FOLDER, NAME), "_no.pak");
  CachePreload(StrChars(&PATH));
  PATH = StrConcatChars(StrConcat(FOLDER, SCENE->TEXTURES[SIDE]), ".tpl");
  CachePreload(StrChars(&PATH));
}

// how many weapons the unit can choose from
static inline s32 count_choices(void) {
  Battle8033AEAC *BATTLE = &lbl_8033AEAC;
  s32 COUNT = 0;
  s32 i;
  for (i = 0; i <= ITEM_KIND_KNIFE; i++) {
    COUNT += (u8)ClassMayPickWeaponKind(BATTLE->sides[1].unit.CLASS, i);
  }
  return COUNT;
}

// one tick of the scene
void ClassChangeSceneUpdate(ClassChangeProc *PROC) {
  if (PROC->W.WAIT != 0) {
    PROC->W.WAIT--;
    return;
  }
  switch (PROC->W.STEP) {
  case STEP_WAIT:
    PROC->W.WAIT = 60;
    PROC->W.STEP = STEP_EFFECT;
    break;
  // the scene gets dark around the actor, which turns white
  case STEP_EFFECT: {
    GXColor LIGHT, FROM, TO;
    MuEffectProc *EFFECT = PROC_VIEW_OF(MuEffectProc, MuEffectStart("EID_CLASSCHANGE", (uptr)PROC));
    MuEffectSetPosition(EFFECT, 0.0f, 0.0f, 0.0f);
    EFFECT->W.DATA->DEPTH = 100.0f;
    PROC->W.WAIT = 500;
    PROC->W.STEP = STEP_CHANGE;
    LIGHT = GX_COLOR(0x40, 0x40, 0x40, 0xFF);
    BattleLightChange(LIGHT, 120, PROC_OF(PROC), 0);
    BattleLightAddActor(PROC->W.SCENE->ACTOR);
    BattleLightAddActor(PROC->W.SCENE->WEAPON);
    FROM = GX_COLOR(0x80, 0x80, 0x80, 0xFF);
    TO = GX_COLOR(0xFF, 0xFF, 0xFF, 0xFF);
    change_colors(PROC, FROM, TO, 240);
    break;
  }
  case STEP_DUMP:
    vm_ArenaDump();
    PROC->W.WAIT = 34463;
    break;
  // the old actor goes while nothing of it can be seen
  case STEP_CHANGE:
    delete_actor(PROC->W.SCENE);
    preload_actor(PROC->W.SCENE, AFTER_CHANGE);
    PROC->W.STEP = STEP_SHOW_NEW;
    PROC->W.WAIT = 180;
    break;
  // the new one gets its colours back
  case STEP_SHOW_NEW: {
    GXColor LIGHT, FROM, TO;
    ClassChangeSceneLoadActor(PROC->W.SCENE, AFTER_CHANGE);
    LIGHT = GX_COLOR(0x80, 0x80, 0x80, 0xFF);
    BattleLightChange(LIGHT, 180, PROC_OF(PROC), 0);
    FROM = GX_COLOR(0xFF, 0xFF, 0xFF, 0xFF);
    TO = GX_COLOR(0x80, 0x80, 0x80, 0xFF);
    change_colors(PROC, FROM, TO, 60);
    PROC->W.STEP = STEP_WAIT_EFFECT;
    break;
  }
  case STEP_WAIT_EFFECT:
    if (MuEffectsAreRunning(PROC) == 0) {
      ScreenBlurClose();
      PROC->W.STEP = STEP_PANEL;
      PROC->W.WAIT = 30;
    }
    break;
  case STEP_PANEL:
    ClassChangePanelOpen((sptr)&lbl_8033AEAC, PROC);
    BasesPicturesPreload();
    PROC->W.STEP = STEP_CHOOSE;
    PROC->W.WAIT = 1;
    break;
  case STEP_CHOOSE:
    if (count_choices() != 0) {
      CLASS_CHANGE_UNIT = lbl_8033AEAC.sides[1].original;
      ProcStartBlocking(CLASS_CHANGE_CHOICE_SCRIPT, PROC_OF(PROC));
    }
    PROC->W.STEP = STEP_DONE;
    PROC->W.WAIT = 30;
    break;
  case STEP_DONE:
    ProcWake(PROC_OF(PROC));
    break;
  }
}

// loads the ground the scene plays on, the map in zbg/NAME, and what its param.dbx says
static inline void load_ground(ClassChangeScene *SCENE, const char *NAME) {
  Obj8037554C *MAP;
  TTexDb *PARAMETERS;
  Str PATH("zbg/");
  append(&PATH, NAME);
  append(&PATH, "/");
  MapSetCurrent((sptr)MapInitRecord(1));
  MAP = (Obj8037554C *)MapGetCurrent();
  MapLoadFiles(MAP, StrChars(&PATH));
  PARAMETERS = new TTexDb(StrConcatChars(PATH, "param.dbx"), Str("TEXT"));
  SCENE->ROOM_FLAG = TexDbFind(PARAMETERS, Str("roomFlag")).i;
  SCENE->FOOT_EFFECT = TexDbFind(PARAMETERS, Str("footEffect")).i;
  SCENE->FOOT_SOUND = TexDbFind(PARAMETERS, Str("footSound")).i;
  TexDbDestroy(PARAMETERS, 1);
}

static inline void start_camera(CCCameraProc *CAMERA) {
  ProcGoto(PROC_OF(CAMERA), 10);
  CAMERA->W.KEY_INDEX = 0;
}

#pragma push
#pragma use_lmw_stmw on
#pragma opt_common_subs off
// makes the scene with the unit as it was
void ClassChangeSceneCreate(ClassChangeProc *PROC) {
  Cam80375590 *CAMERA;
  const char *GROUND;
  const char *SKY;

  PROC->W.SCENE = new ClassChangeScene;
#ifndef __MWERKS__
  if (PROC->W.SCENE == NULL) return;
#endif
  CAMERA = CameraGet();
  CAMERA->at.x = 0.0f;
  CAMERA->at.y = 0.0f;
  CAMERA->at.z = 0.0f;
  CAMERA->pos.x = 0.0f;
  CAMERA->pos.y = 20.0f;
  CAMERA->pos.z = 60.0f;
  CAMERA->up.x = 0.0f;
  CAMERA->up.y = 1.0f;
  CAMERA->up.z = 0.0f;
  BattleSubOpen();
  ClassChangeSceneReadNames(PROC->W.SCENE);
  if (compare(PROC->W.SCENE->PERSONS[BEFORE_CHANGE], "PID_IKE") == 0 || is_in_base()) {
    Tbl803754A4 *CHAPTER = (Tbl803754A4 *)BMGetChapterData(&lbl_8033A708);
    GROUND = PORT_BPTR(char, CHAPTER->SCENE_GROUND);
    SKY = PORT_BPTR(char, CHAPTER->SCENE_SKY);
  } else {
    GROUND = lbl_8033AEAC.name;
    SKY = lbl_8033AEAC.name2;
  }
#ifndef __MWERKS__
  // a unit on a tile without terrain has no scene, the chapter's own stands in for it
  if (GROUND == NULL || SKY == NULL) {
    Tbl803754A4 *CHAPTER = (Tbl803754A4 *)BMGetChapterData(&lbl_8033A708);
    GROUND = PORT_BPTR(char, CHAPTER->SCENE_GROUND);
    SKY = PORT_BPTR(char, CHAPTER->SCENE_SKY);
  }
#endif
  load_ground(PROC->W.SCENE, GROUND);
  ClassChangeSceneLoadSky(PROC->W.SCENE, SKY);
  ClassChangeSceneLoadWeapon(PROC->W.SCENE);
  ClassChangeSceneLoadActor(PROC->W.SCENE, BEFORE_CHANGE);
  MuEffectPreload("EID_CLASSCHANGE");
  PROC->W.CAMERA = PROC_VIEW_OF(CCCameraProc, ProcStart(CC_CAM_SCRIPT, PROC_OF(PROC)));
  PROC->W.DRAWING = (Proc802B0BB8 *)AutoCall((void *)ClassChangeSceneDraw, (sptr)PROC);
  PROC->W.WAIT = 0;
  PROC->W.STEP = STEP_WAIT;
  start_camera(PROC->W.CAMERA);
}
#pragma pop
// the linker drops the destructors mwcc puts out here
#pragma force_active off

static inline void delete_sky(ClassChangeScene *SCENE) {
#ifndef __MWERKS__
  if (SCENE == NULL) return;
#endif
  if (SCENE->SKY != NULL) {
    ActorDelete(SCENE->SKY);
    SCENE->SKY = NULL;
    CacheRelease(SCENE->SKY_FILES);
  }
}

#pragma force_active on

// it takes no argument
#define SCENE_LIGHTS_CLOSE() (*(void (*)(void))&BattleSubClose)()

// takes the scene away
void ClassChangeSceneDelete(ClassChangeProc *PROC) {
  ProcEnd(PROC_OF(PROC->W.CAMERA));
  ProcEnd(PROC->W.DRAWING);
  SCENE_LIGHTS_CLOSE();
  delete_actor(PROC->W.SCENE);
  delete_sky(PROC->W.SCENE);
  MapUnload((Obj8037554C *)MapGetCurrent());
  MapSetCurrent((sptr)MapInitRecord(0));
  ClassChangeScene *SCENE = PROC->W.SCENE;
#ifndef __MWERKS__
  if (SCENE != NULL)
#endif
  {
    SCENE->MODEL_NAMES.clear();
    BattleArchiveRelease(&SCENE->ARCHIVE);
    delete PROC->W.SCENE;
  }
#ifndef __MWERKS__
  PROC->W.SCENE = NULL;
#endif
  MuEffectsEnd();
}

void ClassChangeTick(ClassChangeProc *PROC) {
  ClassChangeSceneUpdate(PROC);
}

void ClassChangeMakeScene(ClassChangeProc *PROC) {
  ClassChangeSceneCreate(PROC);
}

// draws one tick: the ground, the sky, and the actor with its weapon in the hand and their shadows
void ClassChangeSceneDraw(ClassChangeProc *PROC) {
  Mtx HAND;
  Mtx MATRIX;
  Mtx TURN;
  Mtx SIZE;
  ClassChangeScene *SCENE;
  Obj8037554C *MAP;
  Mtx *JOINTS;
  s32 DARKNESS;

  SCENE = PROC->W.SCENE;
#ifndef __MWERKS__
  if (SCENE == NULL) return;
#endif
  MAP = (Obj8037554C *)MapGetCurrent();
  SCENE->TICKS++;
  if (MAP != NULL) {
    MapDraw(MAP);
  }
  if (SCENE->ACTOR != NULL) {
    PSMTXScale(SIZE, 1.0f, 1.0f, 1.0f);
    PSMTXRotRad(TURN, 'Y', 0.0f);
    PSMTXConcat(TURN, SIZE, MATRIX);
    PSMTXCopy(MATRIX, SCENE->ACTOR->m10);
    DARKNESS = ShadowGetDarkness();
    ShadowFlatten(SCENE->ACTOR_SHADOW, SCENE->ACTOR);
    ActorSetAlpha(SCENE->ACTOR_SHADOW, DARKNESS);
    if (SCENE->WEAPON != NULL) {
      JOINTS = (Mtx *)ActorGetMatrices(SCENE->ACTOR);
      JointUndoOrientation(&PORT_PTR(SkeletonJoint, ActorGetSkeleton(SCENE->ACTOR)->JOINTS)[SCENE->HAND_JOINT], HAND);
      PSMTXConcat(JOINTS[SCENE->HAND_JOINT], HAND, HAND);
      PSMTXConcat(SCENE->ACTOR->m10, HAND, SCENE->WEAPON->m10);
      ShadowFlatten(SCENE->WEAPON_SHADOW, SCENE->WEAPON);
      ActorSetAlpha(SCENE->WEAPON_SHADOW, DARKNESS);
    }
  }
  if (SCENE->SKY != NULL) {
    PSMTXScale(MATRIX, 5.0f, 5.0f, 5.0f);
    PSMTXCopy(MATRIX, SCENE->SKY->m10);
  }
  if (SCENE->SKY != NULL) {
    ActorUpdateAndDraw(SCENE->SKY);
  }
  if (SCENE->ACTOR != NULL) {
    ActorAdvance(SCENE->ACTOR);
    ActorUpdateAndDraw(SCENE->ACTOR);
    ActorAddDraw(SCENE->ACTOR_SHADOW);
    if (SCENE->WEAPON != NULL) {
      ActorUpdateAndDraw(SCENE->WEAPON);
      ActorUpdateAndDraw(SCENE->WEAPON_SHADOW);
    }
  }
  BattleQueueScreenPasses();
}

static inline u8 item_kind(const ItemRec *ITEM) {
  return ITEM ? ITEM->TYPE : ITEM_KIND_NONE;
}

// a flat shadow on the ground
static inline void make_shadow(GNode *&SHADOW, GNode *NODE) {
  SHADOW = GActorCreate();
  SHADOW->parent = NODE;
  ActorSetColor(SHADOW, 0, 0, 0);
  ActorSetAlpha(SHADOW, ShadowGetDarkness());
  SHADOW->LAYER = 0;
  SHADOW->flags |= NODE_DEPTH_NOT_WRITTEN | NODE_NO_BLEND | NODE_WRITES_ALPHA | NODE_DEPTH_ONLY | NODE_NO_TEXTURES | NODE_UNLIT;
}

static inline void set_look(GNode *&NODE) {
  NODE->flags |= NODE_WRITES_ALPHA;
  NODE->LIGHT_MASK |= 0xF0;
  NODE->OPAQUE_ALPHA = 0xFF;
  NODE->LAYER = 4;
}

// loads the model of a side
void ClassChangeSceneLoadActor(ClassChangeScene *SCENE, s32 SIDE) {
  ItemSlot *HELD;

  Str PATH(STR_NO_TEXT);
  Str NAME = ClassChangeSceneFindModel(SCENE, SIDE);
  Str FOLDER = StrConcatChars(StrConcatToChars("zu/", NAME), "/");
  PATH = StrConcatChars(StrConcat(FOLDER, NAME), "_no.pak");
  SCENE->ACTOR_FILES = CacheLoad(StrChars(&PATH));
  SCENE->ACTOR = GActorCreate();
  PATH = StrConcatChars(StrConcat(FOLDER, SCENE->MODELS[SIDE]), ".gs");
  SCENE->ACTOR->MODEL = ModelLoad(StrChars(&PATH));
  PATH = StrConcatChars(StrConcat(FOLDER, SCENE->MODELS[SIDE]), ".g");
  SCENE->ACTOR->SKELETON = (GInfo *)SkeletonLoad(StrChars(&PATH));
  PATH = StrConcatChars(StrConcat(FOLDER, SCENE->TEXTURES[SIDE]), ".tpl");
  SCENE->ACTOR->TEXTURES = TexturesLoad(StrChars(&PATH));
  PATH = StrConcatChars(StrConcat(FOLDER, SCENE->ANIMATIONS[SIDE]), ".ga");
  SCENE->ACTOR->ANIMATION = AnimLoad(StrChars(&PATH));
  ActorPrepare(SCENE->ACTOR);
  set_look(SCENE->ACTOR);
  make_shadow(SCENE->ACTOR_SHADOW, SCENE->ACTOR);
  HELD = &lbl_8033AEAC.sides[0].HELD;
  if (HELD != NULL && HELD->ITEM != NULL && item_kind(HELD->ITEM) == ITEM_KIND_BOW) {
    SCENE->HAND_JOINT = ActorFindJoint((u8 *)SCENE->ACTOR, (sptr)"l_hand");
  } else {
    SCENE->HAND_JOINT = ActorFindJoint((u8 *)SCENE->ACTOR, (sptr)"r_hand");
  }
  if (SCENE->FOOT_EFFECT == 2) {
    SplashOpen(SCENE->ACTOR);
    BattleLightAddActor(SCENE->ACTOR);
  }
}

#pragma push
#pragma opt_propagation off
// the folder of a side's model. the person's own model comes first, then the class with this person ("CLASS+PID"), then the class
Str ClassChangeSceneFindModel(ClassChangeScene *SCENE, s32 SIDE) {
  Str KEY(STR_NO_TEXT);
  Str NAME(STR_NO_TEXT);
  Str CLASS = SCENE->CLASSES[SIDE];
  Str PERSON = SCENE->PERSONS[SIDE];
  Str PERSON_MODEL = SCENE->PERSON_MODELS[SIDE];

  NAME = SCENE->MODEL_NAMES[PERSON_MODEL];
  if (compare(NAME, "") != 0) {
    return NAME;
  }
  KEY = StrConcat(StrConcatChars(CLASS, "+"), PERSON);
  NAME = SCENE->MODEL_NAMES[KEY];
  if (compare(NAME, "") != 0) {
    return NAME;
  }
  NAME = SCENE->MODEL_NAMES[CLASS];
  if (compare(NAME, "") != 0) {
    return NAME;
  }
  return Str("");
}

// the key of an item, its name begins behind the IID_
static inline const ResName *item_id(const ItemRec *ITEM) {
  return ITEM != NULL ? (const ResName *)ITEM->name : NULL;
}

// loads the model of the weapon in the unit's hand, if it has one
void ClassChangeSceneLoadWeapon(ClassChangeScene *SCENE) {
  Str PATH(STR_NO_TEXT);
  Str NAME(STR_NO_TEXT);
  Str FOLDER("xwp/");
  ItemSlot *HELD;
  const ResName *ID;

  SCENE->WEAPON_FILES = NULL;
  HELD = &lbl_8033AEAC.sides[0].HELD;
  SCENE->WEAPON = NULL;
  if (HELD == NULL || HELD->ITEM == NULL) {
    return;
  }
  ID = item_id(HELD->ITEM);
  NAME = ID->name;
  PATH = StrConcatChars(StrConcat(StrConcatChars(StrConcat(FOLDER, NAME), "/"), NAME), ".cmp");
  if ((u16)CacheGetFlagsOrDisc(StrChars(&PATH)) != 0x8000) {
    SCENE->WEAPON_FILES = CacheLoad(StrChars(&PATH));
    SCENE->WEAPON = GActorCreate();
    PATH = StrConcatChars(StrConcat(StrConcatChars(StrConcat(FOLDER, NAME), "/"), NAME), ".gs");
    SCENE->WEAPON->MODEL = ModelLoad(StrChars(&PATH));
    PATH = StrConcatChars(StrConcat(StrConcatChars(StrConcat(FOLDER, NAME), "/"), NAME), ".g");
    SCENE->WEAPON->SKELETON = (GInfo *)SkeletonLoad(StrChars(&PATH));
    PATH = StrConcatChars(StrConcat(StrConcatChars(StrConcat(FOLDER, NAME), "/"), NAME), ".tpl");
    SCENE->WEAPON->TEXTURES = TexturesLoad(StrChars(&PATH));
    ActorPrepare(SCENE->WEAPON);
    set_look(SCENE->WEAPON);
    WeaponSetForgeColor(SCENE->WEAPON, (sptr)HELD);
    make_shadow(SCENE->WEAPON_SHADOW, SCENE->WEAPON);
    BattleLightAddActor(SCENE->WEAPON);
  }
}
#pragma pop

// loads the sky, a model in zbg/. a room has none
void ClassChangeSceneLoadSky(ClassChangeScene *SCENE, const char *NAME) {
  if (NAME == NULL || SCENE->ROOM_FLAG != 0) {
    SCENE->SKY = NULL;
    return;
  }
  Obj8037554C *MAP;
  Str FILE(STR_NO_TEXT);
  Str PATH("zbg/");
  append(&PATH, NAME);
  append(&PATH, "/");
  append(&PATH, NAME);
  FILE = StrConcatChars(PATH, ".cmp");
  SCENE->SKY_FILES = CacheLoad(StrChars(&FILE));
  SCENE->SKY = GActorCreate();
  FILE = StrConcatChars(PATH, ".gs");
  SCENE->SKY->MODEL = ModelLoad(StrChars(&FILE));
  FILE = StrConcatChars(PATH, ".g");
  SCENE->SKY->SKELETON = (GInfo *)SkeletonLoad(StrChars(&FILE));
  FILE = StrConcatChars(PATH, ".tpl");
  SCENE->SKY->TEXTURES = TexturesLoad(StrChars(&FILE));
  FILE = StrConcatChars(PATH, ".ga");
  SCENE->SKY->ANIMATION = AnimLoad(StrChars(&FILE));
  ActorPrepare(SCENE->SKY);
  SCENE->SKY->flags |= NODE_BRIGHTER | NODE_NO_MIST;
  SCENE->SKY->SPEED = 0.01f;
  MAP = (Obj8037554C *)MapGetCurrent();
  MAP->BACKGROUND = SCENE->SKY;
}

// the value of a row as a text. the console's compiler leaves the value where it is until the function ends, a host's doesn't
#ifdef __MWERKS__
#define GET_VALUE_TEXT(TEXT, DB) TEXT = TexDbGetValue(DB).s
#else
#define GET_VALUE_TEXT(TEXT, DB) const CfgVal VALUE = TexDbGetValue(DB); TEXT = VALUE.s
#endif

#pragma push
#pragma opt_loop_invariants off
#pragma use_lmw_stmw on
#pragma opt_common_subs off
// looks up the names of the files of both actors
void ClassChangeSceneReadNames(ClassChangeScene *SCENE) {
  TTexDb *DB;
  s32 i;
  s32 COUNT;
  s32 FACTION;
  const char *TEXT;
  s32 j;
  Str *FILE;
  Battle8033AEACSide *SIDES[2];
  u32 SPLIT;

  BattleArchiveLoad((s32 *)&SCENE->ARCHIVE);

  // the job list has the model of each class. a row "PID=MODEL" under a class is kept for that person in the class
  Str LIST_PATH("zdbx/");
  append(&LIST_PATH, "jobList.dbx");
  DB = new TTexDb(LIST_PATH, Str("TEXT"));
  Str KEY(STR_NO_TEXT);
  Str MODEL(STR_NO_TEXT);
  TexDbSetFilter(DB, Str("class"), Name("JobList"));
  while ((u8)TexDbNextRow(DB)) {
    KEY = TexDbGetName(DB);
    MODEL = TexDbGetValue(DB).s;
    SPLIT = StrFindChars((const StrRaw *)&MODEL, "=", 0, strlen("="));
    if (SPLIT != -1) {
      append(&KEY, StrConcatToChars("+", StrSubstring(MODEL, 0, SPLIT)));
      MODEL = StrSubstring(MODEL, SPLIT + 1, 4);
    }
    SCENE->MODEL_NAMES[KEY] = MODEL;
  }
  TexDbDestroy(DB, 1);

  Str ROW(STR_NO_TEXT);
  Str FOLDER_NAME(STR_NO_TEXT);
  Str FOLDER("zu/");
  Str TEXTURE_KEY(STR_NO_TEXT);
  Str TEXTURE(STR_NO_TEXT);
  ArmyNames ARMIES = ARMY_TEXTURE_NAMES;
  SIDES[0] = &lbl_8033AEAC.sides[0];
  SIDES[1] = &lbl_8033AEAC.sides[1];
  for (i = 0; i < 2; i++) {
    TEXT = SIDES[i]->unit.PERSON->PID;
    SCENE->PERSONS[i] = TEXT;
    TEXT = SIDES[i]->unit.CLASS->JID;
    SCENE->CLASSES[i] = TEXT;
    SCENE->PERSON_MODELS[i] = UnitGetModelName(SIDES[i]);
    FACTION = SIDES[i]->unit.GROUP->FACTION;
    if (FACTION == FACTION_ABSENT) FACTION = FACTION_PLAYER;
    FOLDER_NAME = ClassChangeSceneFindModel(SCENE, i);

    // the model and the animation of standing around
    SCENE->ANIMATIONS[i] = "";
    SCENE->MODELS[i] = "";
    DB = new TTexDb(StrConcatChars(StrConcat(FOLDER, FOLDER_NAME), ".dbx"), Str("TEXT"));
    FILE = &SCENE->MODELS[i];
    while ((u8)TexDbNextRow(DB)) {
      ROW = TexDbGetName(DB);
      if (compare(ROW, "model") == 0) {
        GET_VALUE_TEXT(TEXT, DB);
        *FILE = TEXT;
      }
      if (compare(ROW, "no_\221\322\213@") == 0) {
        GET_VALUE_TEXT(TEXT, DB);
        SCENE->ANIMATIONS[i] = TEXT;
        break;
      }
    }
    TexDbDestroy(DB, 1);

    // its texture goes by the person's own model, the person or the army
    NameMap TEXTURES;
    DB = new TTexDb(StrConcatChars(StrConcat(FOLDER, FOLDER_NAME), "_prm.dbx"), Str("TEXT"));
    COUNT = TexDbFind(DB, Str("texnum")).i;
    for (j = 0; j < COUNT; j++) {
#ifdef __MWERKS__
      TexDbNextRow(DB);
#else
      if (!(u8)TexDbNextRow(DB)) break;
#endif
      TEXTURE_KEY = TexDbGetName(DB);
      TEXTURE = TexDbGetValue(DB).s;
      TEXTURES[TEXTURE_KEY] = TEXTURE;
    }
    TexDbDestroy(DB, 1);
    TEXTURE = TEXTURES[SCENE->PERSON_MODELS[i]];
    if (compare(TEXTURE, "") == 0) {
      TEXTURE = TEXTURES[SCENE->PERSONS[i]];
    }
    if (compare(TEXTURE, "") == 0) {
      TEXTURE = TEXTURES[Str(ARMIES.NAMES[FACTION & 3])];
    }
    if (compare(TEXTURE, "") == 0) {
      SCENE->TEXTURES[i] = FOLDER_NAME;
    } else {
      SCENE->TEXTURES[i] = TEXTURE;
    }
    TEXTURES.clear();
  }
}
#pragma pop

static inline f32 between_keys(CCCameraProc *CAMERA, s32 i, f32 TIME) {
  return SplineBetween(CAMERA->W.BEFORE->VALUES[i], CAMERA->W.FROM->VALUES[i], CAMERA->W.TO->VALUES[i], CAMERA->W.AFTER->VALUES[i], TIME);
}

#define TO_RADIANS 0.0174532924f

// the camera on its way from one key to the next
void CCCamMove(CCCameraProc *PROC) {
  Mtx TURN_Y;
  Mtx TURN_X;
  Vec AWAY;
  Cam80375590 *CAMERA;
  f32 TIME;
  f32 X;
  f32 Y;
  f32 Z;
  f32 ANGLE_X;
  f32 ANGLE_Y;
  f32 ANGLE_Z;
  f32 DISTANCE;

  CAMERA = CameraGet();
  TIME = 1.0f;
  if (PROC->W.DURATION != 0) {
    TIME = (f32)PROC->W.ELAPSED / (f32)PROC->W.DURATION;
  }
  X = between_keys(PROC, 0, TIME);
  Y = between_keys(PROC, 1, TIME);
  Z = between_keys(PROC, 2, TIME);
  ANGLE_X = between_keys(PROC, 3, TIME);
  ANGLE_Y = between_keys(PROC, 4, TIME);
  ANGLE_Z = between_keys(PROC, 5, TIME);
  DISTANCE = between_keys(PROC, 6, TIME);
  CAMERA->at.x = X;
  CAMERA->at.y = Y;
  CAMERA->at.z = Z;
  AWAY = CC_CAM_START;
  AWAY.z = -DISTANCE;
  PSMTXRotRad(TURN_X, 'X', TO_RADIANS * ANGLE_X);
  PSMTXRotRad(TURN_Y, 'Y', TO_RADIANS * ANGLE_Y);
  PSMTXMultVec(TURN_X, &AWAY, &AWAY);
  PSMTXMultVec(TURN_Y, &AWAY, &AWAY);
  PSVECAdd(&CAMERA->at, &AWAY, &CAMERA->pos);
  CameraLookAt(&CAMERA->pos, &CAMERA->up, &CAMERA->at);
  PROC->W.ELAPSED++;
  if (PROC->W.ELAPSED >= PROC->W.DURATION) {
    PROC->W.KEY_INDEX++;
    ProcWake(PROC_OF(PROC));
  }
}

void CCCamNextKey(CCCameraProc *PROC) {
  CCCamReadKey(PROC);
}

void CCCamKill(CCCameraProc *PROC) {
  __dl__FPv(PROC->W.BEFORE);
  __dl__FPv(PROC->W.FROM);
  __dl__FPv(PROC->W.TO);
  __dl__FPv(PROC->W.AFTER);
#ifdef __MWERKS__
  UiSub *RESOURCE = (UiSub *)PROC->W.RESOURCE;
  if (RESOURCE != NULL) {
    RESOURCE->v1(1);
  }
#else
  delete PROC->W.RESOURCE;
  PROC->W = {};
#endif
  MuEffectsEnd();
}

#ifdef __MWERKS__
#pragma push
#pragma opt_common_subs off
static inline void load_camera(CCCameraProc *PROC) {
  Layout *LAYOUT;

  // new Layout(0, "")
  PROC->W.RESOURCE = (ResIface *)((LAYOUT = (Layout *)__nw__FUl(sizeof(Layout))) ? (void)(LAYOUT = LayoutConstruct(LAYOUT, 0, Str(""))) : (void)0, LAYOUT);
  Str PATH("xcam/");
  append(&PATH, "class_chg.dbx");
  LayoutAddFile((Layout *)PROC->W.RESOURCE, PATH);
  PROC->W.ANIMATION = PROC->W.RESOURCE->v2("CameraAnime", "class_chg");
  PROC->W.KEY_COUNT = CameraAnimeKeyCount(PROC->W.ANIMATION);
  PROC->W.BEFORE = (CameraPlace *)__nw__FUl(sizeof(CameraPlace));
  PROC->W.FROM = (CameraPlace *)__nw__FUl(sizeof(CameraPlace));
  PROC->W.TO = (CameraPlace *)__nw__FUl(sizeof(CameraPlace));
  PROC->W.AFTER = (CameraPlace *)__nw__FUl(sizeof(CameraPlace));
}

// loads the camera's movement
void CCCamInit(CCCameraProc *PROC) {
  load_camera(PROC);
}
#pragma pop
#else
// loads the camera's movement
void CCCamInit(CCCameraProc *PROC) {
  CCCameraWork &WORK = PROC->W;
  WORK = {};
  const StrRaw EMPTY = {};
  WORK.RESOURCE = new Layout800E8D50(0, EMPTY);
  if (WORK.RESOURCE == NULL) return;

  char PATH_TEXT[] = "xcam/class_chg.dbx";
  const StrRaw PATH = {sizeof(PATH_TEXT) - 1, sizeof(PATH_TEXT) - 1, PATH_TEXT};
  WORK.RESOURCE->v12(&PATH);
  WORK.RESOURCE->v0();
  WORK.ANIMATION = static_cast<Widget801CE440 *>(WORK.RESOURCE->v2("CameraAnime", "class_chg"));
  if (WORK.ANIMATION == NULL) return;

  WORK.BEFORE = static_cast<CameraPlace *>(__nw__FUl(sizeof(CameraPlace)));
  WORK.FROM = static_cast<CameraPlace *>(__nw__FUl(sizeof(CameraPlace)));
  WORK.TO = static_cast<CameraPlace *>(__nw__FUl(sizeof(CameraPlace)));
  WORK.AFTER = static_cast<CameraPlace *>(__nw__FUl(sizeof(CameraPlace)));
  if (WORK.BEFORE == NULL || WORK.FROM == NULL || WORK.TO == NULL || WORK.AFTER == NULL) return;

  const s32 NUM = WORK.ANIMATION->NUM;
  const s32 SIZE = WORK.ANIMATION->KEYS.SIZE;
  const s32 COUNT = NUM < SIZE ? NUM : SIZE;
  if (COUNT > 0) WORK.KEY_COUNT = COUNT > 0xFFFF ? 0xFFFF : static_cast<u16>(COUNT);
}
#endif

static inline void copy_place(CameraPlace *DEST, const CameraPlace *SOURCE) {
  DEST->P.AT = SOURCE->P.AT;
  DEST->P.ROTATION = SOURCE->P.ROTATION;
  DEST->P.DISTANCE = SOURCE->P.DISTANCE;
}

static inline void read_key(CameraPlace *&PLACE, const Key801CE440 *KEY) {
  PLACE->P.AT.x = KEY->X;
  PLACE->P.AT.y = KEY->Y;
  PLACE->P.AT.z = KEY->Z;
  PLACE->P.ROTATION.x = KEY->ROTATION_X;
  PLACE->P.ROTATION.y = KEY->ROTATION_Y;
  PLACE->P.ROTATION.z = KEY->ROTATION_Z;
  PLACE->P.DISTANCE = KEY->DISTANCE;
}

// takes the next key. the first and the last one stand for the ones that aren't there before and after them
void CCCamReadKey(CCCameraProc *PROC) {
  Key801CE440 *KEY;
  s32 NEXT;

  if (PROC->W.KEY_INDEX >= PROC->W.KEY_COUNT) {
    ProcGoto(PROC_OF(PROC), 0);
    return;
  }
  KEY = (Key801CE440 *)CameraAnimeKey(PROC->W.ANIMATION, PROC->W.KEY_INDEX);
  if (PROC->W.KEY_INDEX == 0) {
    read_key(PROC->W.FROM, KEY);
    copy_place(PROC->W.BEFORE, PROC->W.FROM);
  } else {
    copy_place(PROC->W.BEFORE, PROC->W.FROM);
    copy_place(PROC->W.FROM, PROC->W.TO);
  }
  read_key(PROC->W.TO, KEY);
  PROC->W.DURATION = KEY->TICKS;
  NEXT = PROC->W.KEY_INDEX + 1;
  if (NEXT < PROC->W.KEY_COUNT) {
    KEY = (Key801CE440 *)CameraAnimeKey(PROC->W.ANIMATION, NEXT);
    read_key(PROC->W.AFTER, KEY);
  } else {
    copy_place(PROC->W.AFTER, PROC->W.TO);
  }
  PROC->W.ELAPSED = 0;
}

// one tick of a change of colour
void ColorChangeUpdate(ColorChangeProc *CHANGE) {
  s32 RED;
  s32 ALPHA;
  s32 BLUE;
  s32 GREEN;

  CHANGE->W.ELAPSED = CHANGE->W.ELAPSED + 1;
  if (CHANGE->W.ELAPSED >= CHANGE->W.DURATION) {
    ProcWake(PROC_OF(CHANGE));
  }
  RED = EaseStraight(CHANGE->W.FROM.r, CHANGE->W.TO.r, CHANGE->W.DURATION, CHANGE->W.ELAPSED);
  GREEN = EaseStraight(CHANGE->W.FROM.g, CHANGE->W.TO.g, CHANGE->W.DURATION, CHANGE->W.ELAPSED);
  BLUE = EaseStraight(CHANGE->W.FROM.b, CHANGE->W.TO.b, CHANGE->W.DURATION, CHANGE->W.ELAPSED);
  ALPHA = EaseStraight(CHANGE->W.FROM.a, CHANGE->W.TO.a, CHANGE->W.DURATION, CHANGE->W.ELAPSED);
  ActorSetColor(CHANGE->W.MODEL, RED & 0xFF, GREEN & 0xFF, BLUE & 0xFF);
  ActorSetAlpha(CHANGE->W.MODEL, ALPHA);
}

// waits until it begins
void ColorChangeWait(ColorChangeProc *CHANGE) {
  CHANGE->W.DELAY = CHANGE->W.DELAY - 1;
  if (CHANGE->W.DELAY < 0) {
    ProcWake(PROC_OF(CHANGE));
  }
}

// the menu of the weapons. its title
char *ClassChangeMenuTitle(void) {
  return MessageGet("MNT_CCADDN");
}

// b and y do nothing, the player has to pick one
s32 ClassChangeMenuCancel(void) {
  return 0;
}

s32 ClassChangeMenuHelp(void) {
  return 0;
}

// lays the weapons out, a row higher than the answers of a dialog
void ClassChangeMenuPlaceItems(ClassChangeChoices *MODEL, MenuProc *MENU) {
  s32 i;
  DialogCentredLinesLayOut(MODEL, MENU);
  for (i = 0; i < MENU->W.ITEM_COUNT; i++) {
    MenuItemProc *ITEM = MENU_ITEM_AT(MENU, i);
    ITEM->W.Y -= MODEL->v20();
  }
}

static inline f32 end_of(f32 SIZE) { return SIZE; }

// a line of the frame around the text
static inline void draw_line(f32 X, f32 Y, f32 WIDTH, f32 HEIGHT) {
  Gfx2DBeginDraw(4);
  Gfx2DSetRect(X, Y, WIDTH, HEIGHT);
  Gfx2DSetDrawAlpha(0x4D);
  Gfx2DEndDraw();
}

// the window: the question at the top, and what the weapon under the hand does in a black field at the bottom
void ClassChangeMenuDraw(ClassChangeChoices *MODEL, MenuProc *MENU) {
#ifdef __MWERKS__
  char TEXT[0x40];
#else
  char *TEXT;
#endif
  f32 X;
  f32 Y;
  f32 WIDTH;

  Gfx2DStateBegin();
  Gfx2DStateTransform(MODEL->v21(), MODEL->v22(), MODEL->v25(), 1.0f);
  Gfx2DStateEnd();
  TrialFrameDraw(0, 8, MODEL->v18(), (s32)MODEL->v19(), 0xB3, 0x10);
  Gfx2DStateBegin();
  Gfx2DStateTexture(NULL, 0x10);
  Gfx2DStateEnd();
  X = ((f32)MODEL->v18() - 320.0f) / 2;
  Y = MODEL->v17() + 19;
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(X, Y, 320.0f, 27.0f);
  Gfx2DSetColor(0, 0, 0, 0xFF);
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(-1.0f);
  Gfx2DStateEnd();
  draw_line(X, Y, 321.0f, 0.0f);
  draw_line(X, 1.0f + (Y + end_of(27.0f)), 321.0f, 0.0f);
  draw_line(X, Y - 1.0f, 0.0f, 29.0f);
  draw_line(1.0f + (X + end_of(320.0f)), Y, 0.0f, 27.0f);
  Gfx2DStateBegin();
  Gfx2DStateTexture(NULL, 0x13);
  Gfx2DStateMoveDepth(-2.0f);
  Gfx2DStateEnd();
  WIDTH = TextWidth(MODEL->v0(), -1, 1.0f);
  X = ((f32)MODEL->v18() - WIDTH) / 2;
  TextQueue(X, 24, TEXT_WHITE, MODEL->v0());
#ifndef __MWERKS__
  if (MENU->W.CURSOR < 0) return;
#endif
  MessageSetVariable(0, MessageGet((char *)WEAPON_KIND_NAMES[MENU_ITEM_AT(MENU, MENU->W.CURSOR)->W.SOURCE_INDEX]));
#ifdef __MWERKS__
  strcpy(TEXT, MessageGet("MNT_AWLH"));
#else
  TEXT = MessageGet("MNT_AWLH");
#endif
  X = (MODEL->v18() - TextWidth(TEXT, -1, 1.0f)) / 2;
  Y = MODEL->v17() + 20;
  TextQueue(X, Y, TEXT_CYAN, TEXT);
}

#pragma push
#pragma use_lmw_stmw on
// the glow on the weapon the hand is on
void ClassChangeMenuDrawCursor(ClassChangeChoices *MODEL, MenuProc *MENU) {
  s16 ROW;
  s16 X;
  s16 Y;
  s16 WIDTH;
  s16 HEIGHT;

#ifndef __MWERKS__
  if (MENU->W.CURSOR < 0) return;
#endif
  X = menu_cursor_item(MENU)->W.X - (MODEL->ANSWER_WIDTH >> 1) - 0x10;
  Y = menu_cursor_item(MENU)->W.Y;
  ROW = MODEL->v20();
  Y += (ROW - TextLineHeight(-1, 1.0f)) >> 1;
  if (MENU->W.CURSOR_Y < 0) {
    MENU->W.CURSOR_X = X;
    MENU->W.CURSOR_Y = Y;
  } else {
    MENU->W.CURSOR_X = (MENU->W.CURSOR_X + X) / 2;
    MENU->W.CURSOR_Y = (MENU->W.CURSOR_Y + Y) / 2;
  }
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(-2.0f);
  Gfx2DStateEnd();
  WIDTH = MODEL->ANSWER_WIDTH + 0x40;
  HEIGHT = TextLineHeight(-1, 1.0f);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(2.9000001f);
  Gfx2DStateEnd();
  DrawMenuGlow(MENU->W.CURSOR_X + (WIDTH >> 1) - 0x10, MENU->W.CURSOR_Y + (HEIGHT >> 1), WIDTH, 0x18, 0x19, 0x4B, 1);
}
#pragma pop

// a weapon of the menu. it only shows when the class can take it
s32 ClassChangeItemState(ClassChangeChoice *CHOICE, Item8028E4B4 *SELF, u8 KIND) {
  if ((u8)ClassMayPickWeaponKind(((Unit802BB9C4 *)CLASS_CHANGE_UNIT)->CLASS, KIND) == 0) {
    return MENU_ITEM_HIDDEN;
  }
  CHOICE->INDEX = KIND;
  return MENU_ITEM_NORMAL;
}

char *ClassChangeItemLabel(ClassChangeChoice *CHOICE) {
  return MessageGet((char *)WEAPON_KIND_LABELS[CHOICE->INDEX]);
}

// a on a weapon
s32 ClassChangeItemPick(ClassChangeChoice *CHOICE, MenuProc *MENU, MenuItemProc *ITEM) {
  lbl_802F99A8.VALUE = ITEM->W.SOURCE_INDEX;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}

#pragma push
#pragma opt_propagation off
void ClassChangeItemDraw(ClassChangeChoice *CHOICE, MenuProc *MENU, MenuItemProc *ITEM) {
  f32 X;
  s16 ROW;
  s16 Y;
  Menu8028E500 *MODEL;

  X = ITEM->W.X - (TextWidth(CHOICE->v1(), -1, 1.0f) >> 1);
  MODEL = MENU->W.MODEL;
  ROW = MODEL->v20();
  Y = ITEM->W.Y + ((ROW - TextLineHeight(-1, 1.0f)) >> 1);
  CHOICE->v17(MENU);
  Gfx2DBeginDraw(6);
  Gfx2DSetTextPosition(X, Y);
  CHOICE->v18(ITEM);
  Gfx2DSetText(CHOICE->v1());
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(1.0f);
  Gfx2DStateEnd();
}
#pragma pop

// the one the hand is on has another colour
void ClassChangeItemSetColor(ClassChangeChoice *CHOICE, MenuItemProc *ITEM) {
  if (ITEM->W.SELECTED) {
    Gfx2DSetGXColor(*TextColorGet(TEXT_CYAN));
  }
}

// empties a map of names
void NameMapClear(void *MAP) {
#ifdef __MWERKS__
  StrTree800D6218 *TREE = (StrTree800D6218 *)MAP;
  RbNode *ROOT = TREE->HEAD.l;

  if (ROOT != NULL) {
    StrTreeDeleteNodes(TREE, ROOT);
    TREE->SIZE = 0;
    TREE->HEAD.l = NULL;
    TREE->HEAD.pc = (uptr)&TREE->HEAD;
  }
#else
  port_str_tree_destroy(static_cast<StrTree800D6218 *>(MAP));
#endif
}

#ifdef __MWERKS__
// the class of the menu
PORT_SECTION(".data") void *CLASS_CHANGE_MENU_SLOTS[35] = {
  0, 0, (void *)ClassChangeMenuTitle, (void *)MenuOpensWithoutCursor,
  (void *)ClassChangeMenuDraw, (void *)CommandMenuOpened, (void *)DialogClosed, (void *)ClassChangeMenuPlaceItems,
  (void *)ClassChangeMenuCancel, (void *)ClassChangeMenuHelp, (void *)MenuPressZNop, (void *)MenuPressStartNop,
  (void *)ClassChangeMenuDrawCursor, (void *)DialogMoveCursor, (void *)MenuPassLeftRight, (void *)MenuShowCursorOnInput,
  (void *)MenuHandleButtons, (void *)MenuGetItem, (void *)DialogCentredLinesAnswersX, (void *)DialogCentredLinesAnswersY,
  (void *)DialogCentredLinesWidth, (void *)DialogHeight, (void *)LabelMenuRowHeight, (void *)DialogCentredLinesX,
  (void *)DialogCentredLinesY, (void *)LabelMenuOpenTicks, (void *)LabelMenuCloseTicks, (void *)DialogDepth,
  (void *)DialogOpenSound, (void *)DialogCloseSound, (void *)MenuCancelSoundDefault, (void *)MenuErrorSoundDefault,
  (void *)DialogSelectSound, (void *)MenuCursorSoundDefault, (void *)LabelMenuTransform
};

// the class of its entries
PORT_SECTION(".data") void *CLASS_CHANGE_ITEM_SLOTS[22] = {
  0, 0, (void *)MenuItemMessageDefault, (void *)ClassChangeItemLabel,
  (void *)MenuItemHelpDefault, (void *)MenuItemHelpMessage, (void *)MenuItemTextDefault, (void *)MenuItemIconDefault,
  (void *)MenuItemStateDefault, (void *)ClassChangeItemState, (void *)ClassChangeItemDraw, (void *)ClassChangeItemPick,
  (void *)MenuItemPressXNop, (void *)MenuItemPressZNop, (void *)MenuItemLeftRightNop, (void *)MenuItemIdleNop,
  (void *)MenuItemEnterNop, (void *)MenuItemLeaveNop, (void *)MenuItemSlotDefault, (void *)LabelMenuItemBegin,
  (void *)ClassChangeItemSetColor, 0
};

void ClassChangeItemConstruct(void **CHOICE);
void __construct_array(void *ARRAY, void (*CONSTRUCT)(void **OBJECT), void *DESTROY, u32 SIZE, u32 COUNT);

// the constructors of the menu and its entries. each class sets its table after the one below it
struct MenuObject {
  void *LIST;
  void *VTABLE;
};

#define MENU ((MenuObject *)&CLASS_CHANGE_MENU)

void ClassChangeMenuConstruct(void) {
  __construct_array(lbl_80343270, ClassChangeItemConstruct, 0, 8, 9);
  MENU->VTABLE = MENU_VTABLE8028E500(__vt__9V8028E500);
  MENU->VTABLE = lbl_802905FC;
  MENU->VTABLE = lbl_80290324;
  MENU->LIST = CLASS_CHANGE_MENU_ITEMS;
  MENU->VTABLE = VTABLE_ADDRESS_8028EBE0(lbl_80290688);
  MENU->VTABLE = lbl_80290128;
  MENU->VTABLE = CLASS_CHANGE_MENU_SLOTS;
}

// its .ctors entry belongs to this unit
PORT_CTOR_ENTRY static void *const ClassChangeMenuConstruct__ctor = (void *)ClassChangeMenuConstruct;

void ClassChangeItemConstruct(void **CHOICE) {
  *CHOICE = lbl_8028E4B4;
  *CHOICE = lbl_802905A8;
  *CHOICE = lbl_80290240;
  *CHOICE = CLASS_CHANGE_ITEM_SLOTS;
}
#else
void ClassChangeMenuConstruct(void) {
  CLASS_CHANGE_MENU.LIST = CLASS_CHANGE_ENTRIES;
}
#endif
}

#ifndef __MWERKS__
char *ClassChangeChoices::v0() { return ClassChangeMenuTitle(); }
void ClassChangeChoices::v2(MenuProc *MENU) { ClassChangeMenuDraw(this, MENU); }
void ClassChangeChoices::v5(MenuProc *MENU) { ClassChangeMenuPlaceItems(this, MENU); }
s32 ClassChangeChoices::v6(MenuProc *, MenuItemProc *) { return ClassChangeMenuCancel(); }
s32 ClassChangeChoices::v7(MenuProc *, MenuItemProc *) { return ClassChangeMenuHelp(); }
void ClassChangeChoices::v10(MenuProc *MENU) { ClassChangeMenuDrawCursor(this, MENU); }

char *ClassChangeChoice::v1() { return ClassChangeItemLabel(this); }
s32 ClassChangeChoice::v7(Item8028E4B4 *SELF, u8 KIND) { return ClassChangeItemState(this, SELF, KIND); }
void ClassChangeChoice::v8(MenuProc *MENU, MenuItemProc *ITEM) { ClassChangeItemDraw(this, MENU, ITEM); }
s32 ClassChangeChoice::v9(MenuProc *MENU, MenuItemProc *ITEM) { return ClassChangeItemPick(this, MENU, ITEM); }
void ClassChangeChoice::v18(MenuItemProc *ITEM) { ClassChangeItemSetColor(this, ITEM); }
#endif
#pragma force_active off
