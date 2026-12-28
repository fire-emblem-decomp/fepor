#include "m2c/m2c_prelude.h"
#include "game/proto/unit_motion.h"
#include "game/proto/popup.h"
#include "game/proto/item.h"
#include "game/proto/map_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/unit_get_mpow.h"
#include "game/proto/item_functions.h"
#include "game/proto/item_functions_apart.h"
#include "game/proto/system_functions.h"
#ifndef __MWERKS__
#include "game/proto/icon_sheet.h"
#endif
#pragma push
#pragma cplusplus on
extern "C" {
#include "game/map/kouho_owner.h"
}
#pragma pop
#include "game/proto/text_draw.h"
#include "game/item/item_slot_runtime.h"
#include "game/gfx/texture_palette.h"
#include "game/proto/command_targets.h"
#include "game/proto/person_get_name.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/player_phase.h"
#ifndef __MWERKS__
#include "game/proto/map_functions_apart.h"
#endif
#include "game/proto/kouho_selector.h"
#include "game/proto/menu_frames.h"
#include "game/proto/sound_manager.h"
#include "game/proto/text_color_get.h"
#include "game/proto/staff_effects.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/unit/unit_record.h"
#ifndef __MWERKS__
#include "game/map/kouho_owner.h"
#endif
#include "game/map/game_state.h"
#include "game/menu/menu_work.h"
#include "game/map/mind_record.h"
#include "game/system/pad_record.h"
#include "game/map/target_list.h"
#include "game/port_wide.h"
#include "game/port_os_clock.h"
#include "game/battle/battle_record.h"
#include "game/map/map_objects_list.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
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
  P[28] = "E_WarpDest";
  P[29] = "E_StoneDest";
  P[30] = "IID_FLUTTER";
  P[31] = "IID_ONAGER";
  P[32] = "SFX_SYS_SELECT4";
  P[33] = "SFX_SYS_CANCEL1";
  P[34] = "window/";
  P[35] = "btl_mae.cms";
  P[36] = "%3d";
  P[37] = "\201|\201|";
  P[38] = "%s";
  P[39] = "IID_RELIVE";
  P[40] = "IID_REST";
  P[41] = "SFX_SYS_SELECT1";
}

extern void * lbl_8028EF70[];
extern ProcWord lbl_8028EFE0[];
extern void * lbl_8028F02C[];
extern void * lbl_8028F060[];
extern void * lbl_8028F094[];
extern void * lbl_8028F0C8[];
extern void * lbl_8028F0FC[];
extern void * lbl_8028F130[];
extern void * lbl_8028F164[];
extern void * lbl_8028F198[];
extern void * lbl_8028F1CC[];
extern void * lbl_8028F200[];
extern void * lbl_8028F234[];
extern void * lbl_8028F268[];
extern void * lbl_8028F29C[];
extern void * lbl_8028F2D4[];
extern void * lbl_8028F30C[];
extern void * lbl_8028F344[];
extern void * lbl_8028F378[];
void WarpDestUpdate(void *arg0);
void TargetTileTake(void);

/* tu file SelectVortexTarget */
#pragma push
#include "game/map/kouho_owner_record.h"
PORT_C_BEGIN
extern s8 lbl_80375521;
PORT_C_END
#ifdef __MWERKS__
void CollectAttackTargets(Unit802BB9C4 *, void *);
void *KouhoSelectorOpen(void *arg0, uptr arg1);
#define start_kouho_selector KouhoSelectorOpen
#else
#include "game/proto/map_functions_apart.h"
static inline void start_kouho_selector(void *OWNER, uptr PARENT) {
  KouhoSelectorOpen((struct Obj8002F0B0 *)OWNER, PARENT);
}
static Obj8002F0B0 &vortex_selector();
static Obj8002F0B0 &shooter_tile_selector();
static Obj8002F0B0 &hammerne_selector();
static Obj8002F0B0 &status_staff_selector();
static Obj8002F0B0 &drop_selector();
static Obj8002F0B0 &smite_selector();
static Obj8002F0B0 &shove_selector();
static Obj8002F0B0 &unit_selector();
static Obj8002F0B0 &warp_selector();
static Obj8002F0B0 &mshield_selector();
template <int ID> static Obj8002F0B0 &place_selector();
static Obj8002F0B0 &steal_selector();
static Obj8002F0B0 &take_selector();
static Obj8002F0B0 &give_selector();
static HealKouhoSelector &heal_selector();
static Obj8002F0B0 &trade_selector();
static Obj8002F0B0 &rescue_selector();
#endif

#pragma force_active on
// the vortex command: picks an enemy in range of its wind (IID_FLUTTER)
PORT_C_ENTRY void SelectVortexTarget(sptr PARENT) {
  Unit802BB9C4 *UNIT = lbl_802F99A8.UNIT;
  CollectAttackTargets(UNIT, ItemGetByIID("IID_FLUTTER"));
#ifdef __MWERKS__
  if (!lbl_80375521) {
    lbl_802FA28C.VT = lbl_8028EF70;
    lbl_802FA28C.VT = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8028F30C));
    lbl_802FA28C.VT = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8028F2D4));
    lbl_80375521 = 1;
  }
  start_kouho_selector(&lbl_802FA28C, PARENT);
#else
  lbl_80375521 = 1;
  KouhoSelectorOpen(&vortex_selector(), PARENT);
#endif
}
#pragma pop

#if !defined(__MWERKS__) && PORT_CPP_VIEW
#include "game/map/kouho_owner.h"
PORT_C_BEGIN
void TargetSelectSlideIn(s32 *TICK, s32 *X, s32 *Y, s32 *ALPHA);
s32 TargetSelectCancel(void);
void TargetSelectUnusedNop(void);
void TargetSelectDrawCursor(void);
char *TargetSelectSound(void);
PORT_C_END
#else
PORT_C_BEGIN
PORT_C_ENTRY void TargetSelectSlideIn(s32 *arg0, s32 *arg1, s32 *arg2, s32 *arg3);
PORT_C_ENTRY s32 TargetSelectCancel(void);
PORT_C_ENTRY void TargetSelectUnusedNop(void);
PORT_C_ENTRY void TargetSelectDrawCursor(void);
PORT_C_ENTRY char *TargetSelectSound(void);
PORT_C_END
#endif
PORT_C_BEGIN
void TargetSelectOpen(void);
void TargetSelectChanged(void);
void TargetSelectDrawNop(void);
PORT_C_END
#pragma push
#pragma force_active on
// the tables of the owners (Obj8002F0B0), this one is the base of all and shows nothing
PORT_SECTION(".data") void * lbl_8028EF70[14] = {(void *)0x00000000, (void *)0x00000000, (void *)&TargetSelectSlideIn, (void *)&TargetSelectOpen, (void *)&TargetSelectClose, (void *)&TargetSelectTake, (void *)&TargetSelectCancel, (void *)&TargetSelectChanged, (void *)&TargetSelectUnusedNop, (void *)&TargetSelectMoveCursor, (void *)&TargetSelectDrawCursor, (void *)&TargetSelectDrawNop, (void *)&TargetSelectSound, (void *)0x00000000};
#pragma pop

/* tu file SelectShooterTarget */
#pragma push
PORT_C_BEGIN
#ifdef __MWERKS__
extern KouhoOwner802FA28C lbl_802FA280;
#endif
extern s8 lbl_80375520;
void MoveLimitViewOpen(void);
PORT_C_END

#ifdef __MWERKS__
void CollectShooterTargets(void *arg0, void *arg1);
#else
#endif

// the player picks the tile a warp staff sends its target to: once a tile is taken, the cursor's place becomes the target tile
// the first process table of this tu: the tu's .data starts here (its name string sits in the tu's pool)
ProcWord lbl_8028EFA8[14] = {
  0x2003, (ProcWord)"E_WarpDest", 0x1001, 0x100A, 0x200F, (ProcWord)&WarpDestUpdate, 0x200F,
  (ProcWord)&PlayerPhaseDrawCursor, 0x100C, 0x00631001, 0x200F, (ProcWord)&TargetTileTake, 0x1206, 0,
};

#pragma force_active on
// the command of a shooter on the map: picks an enemy, or a tile for an onager
PORT_C_ENTRY void SelectShooterTarget(sptr PARENT) {
  if (lbl_802F99A8.MODE == MIND_SHOOTER_TILE) {
    MoveLimitViewOpen();
    ProcStartBlocking(lbl_8028EFE0, (Proc802B0BB8 *)PARENT);
    return;
  }
  CollectShooterTargets(lbl_802F99A8.UNIT, 0);
#ifdef __MWERKS__
  if (lbl_80375520 == 0) {
    lbl_802FA280.VT = lbl_8028EF70;
    lbl_802FA280.VT = lbl_8028F30C;
    lbl_802FA280.VT = lbl_8028F29C;
    lbl_80375520 = 1;
  }
  start_kouho_selector(&lbl_802FA280, PARENT);
#else
  lbl_80375520 = 1;
  KouhoSelectorOpen(&shooter_tile_selector(), PARENT);
#endif
}
#pragma pop

/* tu file StoneDestDraw */
#pragma push
#include "game/map/map_grids.h"

PORT_C_BEGIN
s32 BattleGetStrikeCount(Battle8033AEAC *BATTLE, s32 SIDE);
void BattleArmWithItem(Battle8033AEAC *BATTLE, ItemSlot *ITEM);
void BattleSetUpUnits(Battle8033AEAC *BATTLE, Unit802BB9C4 *ATTACKER, Unit802BB9C4 *DEFENDER);
void BMSetCursorOnUnit(Glb8033A708 *STATE, const Unit802BB9C4 *UNIT);
void BattleForecast(void *arg0, void *arg1);
PORT_C_END

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID != 0) {
    return &lbl_802BB9C4[ID - 1];
  }
  return 0;
}

PORT_C_ENTRY void CombatWindowDraw(Unit802BB9C4 *UNIT, s32 X, s32 Y, s32 ALPHA);

#pragma force_active on
// the forecast for the hostile unit under the cursor while an onager is aimed
void StoneDestDraw(void) {
  ItemSlot ONAGER;
  Unit802BB9C4 *TARGET;

  if (lbl_802D49F8.REACH[(s8)lbl_8033A708.GRID_X + (s8)lbl_8033A708.GRID_Y * 64] != 0) {
    TARGET = unit_by_id(lbl_802D49F8.units[(s8)lbl_8033A708.GRID_X + (s8)lbl_8033A708.GRID_Y * 64]);
    if (TARGET != NULL && FactionGetRelation(TARGET->GROUP->FACTION, lbl_8033A708.PHASE) == RELATION_HOSTILE) {
      ItemSlotConstruct(&ONAGER);
      ItemSlotSetByIID(&ONAGER, "IID_ONAGER");
      BattleSetUpUnits(&lbl_8033AEAC, lbl_802F99A8.UNIT, TARGET);
      BattleArmWithItem(&lbl_8033AEAC, &ONAGER);
      BattleForecast((void *)&lbl_8033AEAC, (void *)MIND_ATTACK);
      // the simple window shows attack less defense, which makes this a damage of 1
      if (lbl_8033A708.OPT.F.COMBAT_WINDOW == COMBAT_WINDOW_SIMPLE) {
        lbl_8033AEAC.sides[1].defense = lbl_8033AEAC.sides[0].attack - 1;
      }
      CombatWindowDraw(TARGET, 0, 0, 0xFF);
      ItemSlotDestroy(&ONAGER, -1);
    }
  }
}
#pragma pop

/* tu file StoneDestOpen */
#pragma push
#pragma force_active on
// puts the cursor on the first enemy the onager can reach
void StoneDestOpen(void) {
  CollectShooterTargets(lbl_802F99A8.UNIT, 0);
  if (lbl_802F99C0.count != 0) {
    Pos802F99C0 *POSITION = KouhoListGet(&lbl_802F99C0, 0);
    BMSetCursorOnUnit(&lbl_8033A708, KouhoGetUnit(POSITION));
  }
}
#pragma pop

/* tu file StoneDestUpdate */
#pragma push
#include "game/menu/menu_result.h"

#pragma force_active on
// the player aims an onager: a takes the tile under the cursor when a shot can reach it, b goes back
void StoneDestUpdate(Proc802B0BB8 *PROC) {
  u32 PRESSED;

  PRESSED = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
  if ((PRESSED & PAD_KEY_A) && lbl_802D49F8.REACH[(s8)lbl_8033A708.GRID_X + (s8)lbl_8033A708.GRID_Y * 64] != 0) {
    SFXPlay("SFX_SYS_SELECT4", 0x64);
    lbl_803754DA = MENU_CLOSE | MENU_SOUND_SELECT;
    ProcGoto(PROC, 0x63);
    return;
  }
  if (PRESSED & PAD_KEY_B) {
    SFXPlay("SFX_SYS_CANCEL1", 0x64);
    lbl_803754DA = MENU_CLOSE | MENU_SOUND_CANCEL;
    ProcGoto(PROC, 0x63);
  }
}
#pragma pop

/* tu file SelectAttackTarget */
#pragma push
PORT_C_BEGIN
extern s8 lbl_80375515;
PORT_C_END
#ifdef __MWERKS__
extern KouhoOwner802FA28C lbl_802FA268;
#endif
PORT_C_BEGIN
ItemSlot *UnitGetWeapon(Unit802BB9C4 *arg0);
void CollectBreakTargets(Unit802BB9C4 *, void *);
PORT_C_END

#ifndef __MWERKS__
#if PORT_CPP_VIEW
#pragma cplusplus on
PORT_C_BEGIN
s32 AttackSelectTake(void *OWNER, void *CURSOR);
void AttackSelectOpen(void);
PORT_C_END

struct WeaponTargetSelector : Obj8002F0B0 {
  void v0(s32 *X, s32 *Y, s32 *ALPHA) override {
    TargetSelectSlideIn(&TICKS, X, Y, ALPHA);
  }
  void v1(void *) override { AttackSelectOpen(); }
  void v2(void *CURSOR) override { TargetSelectClose(this, static_cast<KouhoSelectorProc *>(CURSOR)); }
  u8 v3(void *CURSOR) override { return AttackSelectTake(this, CURSOR); }
  u8 v4(void *) override { return TargetSelectCancel(); }
  void v5(void *CONTEXT) override {
    KouhoSelectorProc *CURSOR = static_cast<KouhoSelectorProc *>(CONTEXT);
    Unit802BB9C4 *UNIT = lbl_802F99A8.UNIT;
    MuRotationToTile(UNIT, CURSOR->W.CUR_X, CURSOR->W.CUR_Y, 8, 0);
    if (CURSOR->W.CURRENT == NULL) return;
    Unit802BB9C4 *TARGET = KouhoGetUnit(CURSOR->W.CURRENT);
    if (TARGET != NULL) {
      MuRotationToUnit(TARGET, UNIT, 8, NULL);
      BattleSetUpUnits(&lbl_8033AEAC, UNIT, TARGET);
      BattleArmWithItem(&lbl_8033AEAC, v11());
      BattleForecast(&lbl_8033AEAC, (void *)(uptr)(lbl_802F99A8.MODE == MIND_GAMBLE ? MIND_GAMBLE : MIND_ATTACK));
    }
  }
  void v6() override { TargetSelectUnusedNop(); }
  void v7(void *CURSOR) override { TargetSelectMoveCursor(this, static_cast<KouhoSelectorProc *>(CURSOR)); }
  void v8(void *) override { TargetSelectDrawCursor(); }
  void v9(void *CONTEXT) override {
    KouhoSelectorProc *CURSOR = static_cast<KouhoSelectorProc *>(CONTEXT);
    if (CURSOR == NULL || CURSOR->W.CURRENT == NULL) return;
    Unit802BB9C4 *TARGET = KouhoGetUnit(CURSOR->W.CURRENT);
    if (TARGET == NULL) return;
    s32 X;
    s32 Y;
    s32 ALPHA;
    v0(&X, &Y, &ALPHA);
    CombatWindowDraw(TARGET, X, Y, ALPHA);
  }
  char *v10() override { return TargetSelectSound(); }
  virtual ItemSlot *v11() { return UnitGetWeapon(lbl_802F99A8.UNIT); }
};
static WeaponTargetSelector WEAPON_TARGET_SELECTOR;
#endif
#endif

#pragma force_active on
// the commands attack, gamble and break: picks an enemy, or an object, in range of the equipped weapon
PORT_C_ENTRY void SelectAttackTarget(void *PARENT) {
  if (lbl_802F99A8.MODE == MIND_BREAK) {
    CollectBreakTargets(lbl_802F99A8.UNIT, UnitGetWeapon(lbl_802F99A8.UNIT)->ITEM);
  } else {
    CollectAttackTargets(lbl_802F99A8.UNIT, UnitGetWeapon(lbl_802F99A8.UNIT)->ITEM);
  }
#if !defined(__MWERKS__) && PORT_CPP_VIEW
  KouhoSelectorOpen(&WEAPON_TARGET_SELECTOR, (uptr)PARENT);
#else
  if (!lbl_80375515) {
    lbl_802FA268.VT = lbl_8028EF70;
    lbl_802FA268.VT = lbl_8028F30C;
    lbl_80375515 = 1;
  }
  start_kouho_selector(&lbl_802FA268, (uptr)PARENT);
#endif
}
#pragma pop

/* tu file CombatWindowDraw */
#pragma push
// links only with its whole tu: pooled string literals, float literals and the pad below cse stays on. real string
// literals keep the per-call pool address, and the 1.0 scale and 0.0 offset are inline parameters so their arithmetic
// survives
#pragma pool_strings on
#pragma readonly_strings on
#ifdef PORT_GAME_SDK
char *strcpy(char *, const char *);
#endif
#include "game/gxcolor.h"
typedef struct { s16 u0, v0, u1, v1; } UV;
typedef struct { UV a[2]; } UV2;

#include "game/proto/text_functions_apart.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/file_cache.h"

#ifdef PORT_GAME_SDK
s64 OSGetTime(void);
f64 cos(f64);
#endif
PORT_C_BEGIN
f32 Ease(s32, f32, f32, f32, f32);
PORT_C_END
#ifdef PORT_GAME_SDK
f64 sin(f64);
#endif
// where the marks x2 and x4 are in the picture of the window, the first .rodata object of the tu
const u16 lbl_80272388[8] = {0x0001, 0x0001, 0x0025, 0x0019, 0x0027, 0x0001, 0x004C, 0x0019};
#ifdef __MWERKS__
#include "game/gfx/icon_sheet_class.h"
void IconSheetPulse(IconSheet8005A498Native *ICON, s32 X, s32 Y, s32 INDEX, u8 ACTIVE);
#endif
PORT_C_BEGIN
extern f32 lbl_80375510;
extern u8 lbl_80375514;
PORT_C_END

static inline char *item_name(ItemSlot *SLOT) { return ItemSlotGetName(SLOT); }

#define AT_LEAST_0(x) ((x) < 0 ? 0 : (x))
static inline void quad_from(f32 X, f32 Y, f32 U, f32 V, f32 O) { Gfx2DSetCorner1(X, Y - O, U, V); }
static inline void quad_to(f32 X, f32 Y, f32 U, f32 V, f32 O) { Gfx2DSetCorner2(X, Y + O, U, V); }
static inline void quad_color(s32 INDEX) { Gfx2DSetGXColor(*TextColorGet(INDEX)); }

// draws a picture at a part of its size, measured from its lower edge
static inline void grow_up(f32 X, f32 TOP, f32 W, f32 H, f32 SCALE) {
  Gfx2DSetCorner1(X, (TOP + H) - H * SCALE, 0.0f, 0.0f);
  Gfx2DSetCorner2(X + W * SCALE, TOP + H, W, H);
}

static inline void draw_arrow_up(ResFixHdr *WINDOW, s32 LEFT, f32 SHIFT, f32 SCALE, f32 TOP) {
  f32 X;
  f32 W;
  f32 H;
  ResFixA *IMAGE;
  X = LEFT;
  IMAGE = PORT_PTR(ResFixA, TexturesGet(WINDOW, 3)->a);
  W = (f32) IMAGE->width;
  H = (f32) IMAGE->height;
  Gfx2DStateBegin();
  Gfx2DStatePicture(WINDOW, 3, 0x11U);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1U);
  grow_up(X, TOP - SHIFT, W, H, SCALE);
  quad_color(1);
  Gfx2DEndDraw();
}

static inline void draw_arrow_down(ResFixHdr *WINDOW, s32 LEFT, f32 SHIFT, f32 SCALE, f32 TOP) {
  f32 X;
  f32 Y;
  f32 W;
  f32 H;
  ResFixA *IMAGE;
  X = LEFT;
  Y = TOP + SHIFT;
  IMAGE = PORT_PTR(ResFixA, TexturesGet(WINDOW, 4)->a);
  W = (f32) IMAGE->width;
  H = (f32) IMAGE->height;
  Gfx2DStateBegin();
  Gfx2DStatePicture(WINDOW, 4, 0x11U);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1U);
  Gfx2DSetCorner1(X, Y, 0.0f, 0.0f);
  Gfx2DSetCorner2((W * SCALE) + X, (H * SCALE) + Y, W, H);
  quad_color(1);
  Gfx2DEndDraw();
}

/* earlier strings of the real tu: only reproduces the pool offsets */
#pragma push
#pragma force_active off
void CombatWindowDraw_pad(void) {
  strcpy(0, "-");
  strcpy(0, "C");
  strcpy(0, "B");
  strcpy(0, "A");
  strcpy(0, "\202\310\202\265");
  strcpy(0, "\203v\203\214\203C\203\204\201[");
  strcpy(0, "\202b\202o");
  strcpy(0, "Terminate");
  strcpy(0, "Skip");
  strcpy(0, "Opened");
  strcpy(0, "Mine");
  strcpy(0, "Fragile");
  strcpy(0, "Unused");
  strcpy(0, "Torch");
  strcpy(0, "Shooter");
  strcpy(0, "Unused2");
  strcpy(0, "Pit");
  strcpy(0, "Rock");
  strcpy(0, "Tmp");
  strcpy(0, "DoorOpened");
  strcpy(0, "RoofOpened");
  strcpy(0, "TBoxOpened");
  strcpy(0, "VillageVisited");
  strcpy(0, "VillageDestroyed");
  strcpy(0, "FalledPit");
  strcpy(0, "FalledRock");
  strcpy(0, "Animated");
  strcpy(0, "Hide");
  strcpy(0, "E_WarpDest");
  strcpy(0, "E_StoneDest");
  strcpy(0, "IID_FLUTTER");
  strcpy(0, "IID_ONAGER");
  strcpy(0, "SFX_SYS_SELECT4");
  strcpy(0, "SFX_SYS_CANCEL1");
}
#pragma pop

#pragma use_lmw_stmw on
#pragma push
#pragma force_active on
// the combat window: the forecast in lbl_8033AEAC, the attacker's numbers on the right and the target's on the left. TARGET
// only says that there is one
void CombatWindowDraw(Unit802BB9C4 *TARGET, s32 X, s32 Y, s32 ALPHA) {
  Battle8033AEAC *BATTLE;
  Glb8033A708 *STATE;
  char PATH[0x40];
  UV2 MARK_UV;
  GXColor COLOR;
  ResFixHdr *WINDOW;
  // a 2 at the end is the same for the detailed window
  f32 ARROW_SHIFT;
  f32 MARK_X;
  f32 ANGLE;
  f32 ATTACKER_WIDTH;
  f32 TARGET_WIDTH;
  f32 ATTACKER_WIDTH2;
  f32 TARGET_WIDTH2;
  f32 COSINE;
  f32 MARK_Y;
  f32 SWING;
  u8 ATTACKER_EFFECTIVE;
  u8 TARGET_EFFECTIVE;
  s32 ATTACKER_MARK;
  s32 TARGET_MARK;
  u8 ATTACKER_EFFECTIVE2;
  u8 TARGET_EFFECTIVE2;
  u32 MILLISECONDS;
  char *TARGET_WEAPON;
  char *ATTACKER_WEAPON;
  char *TARGET_WEAPON2;
  char *ATTACKER_WEAPON2;
  u8 ATTACKER_ICON;
  u8 TARGET_ICON;
  u8 ATTACKER_ICON2;
  u8 TARGET_ICON2;
  GXColor *MARK_COLOR;

  COLOR = *TextColorGet(1);
  BATTLE = &lbl_8033AEAC;
  STATE = &lbl_8033A708;
  LanguagePath(PATH, "window/", "btl_mae.cms");
  if ((TARGET != 0) && (STATE->OPT.F.COMBAT_WINDOW != COMBAT_WINDOW_OFF)) {
    CachePreload(PATH);
    if (CacheIsReady(PATH) != 0) {
      TexturesLoadSlot(&WINDOW, PATH);
      // the arrows of the weapon triangle swing by 5 pixels, twice a second
      MILLISECONDS = (u32)(OSGetTime() / (GAME_OS_BUS_CLOCK / 4 / 1000)) % 500;
      if (MILLISECONDS <= 0xC8U) {
        SWING = Ease(4, 0.0f, 5.0f, (f32) MILLISECONDS, 200.0f);
      } else {
        SWING = Ease(4, 5.0f, 0.0f, (f32) (MILLISECONDS - 0xC8), 300.0f);
      }
      ARROW_SHIFT = SWING - 2.0f;
      Gfx2DStateBegin();
      Gfx2DStateTransform(PORT_HUD_LEFT((f32) (X + 0x20)), (f32) (Y + 0x4C), 100.0f, 1.0f);
      Gfx2DStateAlpha((u8)ALPHA);
      Gfx2DStateEnd();
      // the simple window: hp, damage, hit and critical
      if (STATE->OPT.F.COMBAT_WINDOW == COMBAT_WINDOW_SIMPLE) {
        Gfx2DStateBegin();
        Gfx2DStatePicture(WINDOW, 1, 0x11U);
        Gfx2DStateEnd();
        Gfx2DBeginDraw(1U);
        Gfx2DSetCorner1(0.0f, 0.0f, 0.0f, 0.0f);
        Gfx2DSetCorner2(168.0f, 272.0f, 168.0f, 272.0f);
        Gfx2DSetCornerColors(COLOR, COLOR, COLOR, COLOR);
        Gfx2DSetOtherCorners();
        Gfx2DEndDraw();
        Gfx2DStateBegin();
        Gfx2DStateMoveDepth(-1.0f);
        Gfx2DStateTexture(NULL, 0x15);
        Gfx2DStateEnd();
        TextQueueStyled(0x76, 0x4B, 1, 1U, 0U, "%3d", 1.0f, 0.0f, BATTLE->sides[0].unit.HP);
        TextQueueStyled(0x76, 0x69, 1, 1U, 0U, "%3d", 1.0f, 0.0f, AT_LEAST_0(BATTLE->sides[0].attack - BATTLE->sides[1].defense));
        TextQueueStyled(0x76, 0x87, 1, 1U, 0U, "%3d", 1.0f, 0.0f, BATTLE->sides[0].hit);
        TextQueueStyled(0x76, 0xA5, 1, 1U, 0U, "%3d", 1.0f, 0.0f, BATTLE->sides[0].CRITICAL_RATE);
        TextQueueStyled(0xC, 0x4B, 1, 0U, 0U, "%3d", 1.0f, 0.0f, BATTLE->sides[1].unit.HP);
        // dashes for a target that can't strike back
        if (BattleGetStrikeCount(&lbl_8033AEAC, 1) != 0) {
          TextQueueStyled(0xC, 0x69, 1, 1U, 0U, "%3d", 1.0f, 0.0f, AT_LEAST_0(BATTLE->sides[1].attack - BATTLE->sides[0].defense));
          TextQueueStyled(0xC, 0x87, 1, 1U, 0U, "%3d", 1.0f, 0.0f, BATTLE->sides[1].hit);
          TextQueueStyled(0xC, 0xA5, 1, 1U, 0U, "%3d", 1.0f, 0.0f, BATTLE->sides[1].CRITICAL_RATE);
        } else {
          TextQueueStyled(0xC, 0x69, 1, 1U, 0U, "\201|\201|", 1.0f, 0.0f);
          TextQueueStyled(0xC, 0x87, 1, 1U, 0U, "\201|\201|", 1.0f, 0.0f);
          TextQueueStyled(0xC, 0xA5, 1, 1U, 0U, "\201|\201|", 1.0f, 0.0f);
        }
        ATTACKER_WIDTH = (f32) TextWidth((char *)PersonGetName(BATTLE->sides[0].unit.PERSON), -1, 1.0f);
        TextQueueStyled((s16) 84.0f - 0.5f * ATTACKER_WIDTH, 0xA, 1, 1U, 0U, (const char *)PersonGetName(BATTLE->sides[0].unit.PERSON), 1.0f, 0.0f);
        TARGET_WIDTH = (f32) TextWidth((char *)PersonGetName(BATTLE->sides[1].unit.PERSON), -1, 1.0f);
        TextQueueStyled((s16) 84.0f - 0.5f * TARGET_WIDTH, 0xCE, 1, 1U, 0U, (const char *)PersonGetName(BATTLE->sides[1].unit.PERSON), 1.0f, 0.0f);
        ATTACKER_WEAPON = ItemSlotGetName(&BATTLE->sides[0].HELD);
        TARGET_WEAPON = ItemSlotGetName(&BATTLE->sides[1].HELD);
        if ((void *) BATTLE->sides[0].HELD.ITEM != NULL) {
          TextQueueStyled(0x22, 0x24, 1, 1U, 0U, "%s", 1.0f, 0.0f, ATTACKER_WEAPON);
        }
        if ((void *) BATTLE->sides[1].HELD.ITEM != NULL) {
          TextQueueStyled(0x22, 0xE8, 1, 1U, 0U, "%s", 1.0f, 0.0f, TARGET_WEAPON);
        }
        // an arrow behind a weapon that wins or loses by the triangle
        if (BATTLE->sides[0].TRIANGLE_HIT > 0) {
          draw_arrow_up(WINDOW, TextWidth(ATTACKER_WEAPON, -1, 1.0f) + 0x28, ARROW_SHIFT, 1.0f, 40.0f);
        }
        if (BATTLE->sides[0].TRIANGLE_HIT < 0) {
          draw_arrow_down(WINDOW, TextWidth(ATTACKER_WEAPON, -1, 1.0f) + 0x28, ARROW_SHIFT, 1.0f, 40.0f);
        }
        if (BATTLE->sides[1].TRIANGLE_HIT > 0) {
          draw_arrow_up(WINDOW, TextWidth(TARGET_WEAPON, -1, 1.0f) + 0x28, ARROW_SHIFT, 1.0f, 236.0f);
        }
        if (BATTLE->sides[1].TRIANGLE_HIT < 0) {
          draw_arrow_down(WINDOW, TextWidth(TARGET_WEAPON, -1, 1.0f) + 0x28, ARROW_SHIFT, 1.0f, 236.0f);
        }
        if ((void *) BATTLE->sides[0].HELD.ITEM != NULL) {
          // the icon of a weapon lights up when it is effective against the other side
          ATTACKER_EFFECTIVE = 0;
          if (((u8) BATTLE->sides[0].EFFECTIVE != 0) && (BattleGetStrikeCount(&lbl_8033AEAC, 0) >= 1)) {
            ATTACKER_EFFECTIVE = 1;
          }
          if ((void *) BATTLE->sides[0].HELD.ITEM != NULL) {
            ATTACKER_ICON = BATTLE->sides[0].HELD.ITEM->ICON;
          } else {
            ATTACKER_ICON = 0;
          }
          IconSheetPulse(lbl_802FA7E8, 0xA, 0x26, ATTACKER_ICON + 0x61, ATTACKER_EFFECTIVE);
        }
        if ((void *) BATTLE->sides[1].HELD.ITEM != NULL) {
          TARGET_EFFECTIVE = 0;
          if (((u8) BATTLE->sides[1].EFFECTIVE != 0) && (BattleGetStrikeCount(&lbl_8033AEAC, 1) >= 1)) {
            TARGET_EFFECTIVE = 1;
          }
          if ((void *) BATTLE->sides[1].HELD.ITEM != NULL) {
            TARGET_ICON = BATTLE->sides[1].HELD.ITEM->ICON;
          } else {
            TARGET_ICON = 0;
          }
          IconSheetPulse(lbl_802FA7E8, 0xA, 0xEB, TARGET_ICON + 0x61, TARGET_EFFECTIVE);
        }
        if ((s8) lbl_80375514 == 0) {
          lbl_80375514 = 1;
          lbl_80375510 = 0.0f;
        }
        // who strikes twice or four times gets a x2 or x4 that goes round in a circle
        MARK_UV = *(UV2 *)lbl_80272388;
        MARK_COLOR = TextColorGet(1);
        ANGLE = lbl_80375510;
        ANGLE += 0.075f;
        COLOR.r = MARK_COLOR->r;
        COLOR.g = MARK_COLOR->g;
        COLOR.b = MARK_COLOR->b;
        COLOR.a = MARK_COLOR->a;
        lbl_80375510 = ANGLE;
        if (ANGLE >= 6.283184f) {
          lbl_80375510 = ANGLE - 6.283184f;
        }
        COSINE = (f32) cos(lbl_80375510);
        MARK_X = -10.0f * COSINE;
        MARK_Y = -10.0f * (f32) sin(lbl_80375510);
        Gfx2DStateBegin();
        Gfx2DStateMoveDepth(-1.0f);
        Gfx2DStatePicture(WINDOW, 2, 0x11U);
        Gfx2DStateEnd();
        ATTACKER_MARK = -1;
        if (BattleGetStrikeCount(&lbl_8033AEAC, 0) == 2) {
          ATTACKER_MARK = 0;
        }
        if (BattleGetStrikeCount(&lbl_8033AEAC, 0) == 4) {
          ATTACKER_MARK = 1;
        }
        if ((ATTACKER_MARK == 0) || (ATTACKER_MARK == 1)) {
          Gfx2DBeginDraw(1U);
          quad_from(149.0f + MARK_X, 108.0f + MARK_Y, (f32) MARK_UV.a[ATTACKER_MARK].u0, (f32) MARK_UV.a[ATTACKER_MARK].v0, 0.0f);
          quad_to(186.0f + MARK_X, 133.0f + MARK_Y, (f32) MARK_UV.a[ATTACKER_MARK].u1, (f32) MARK_UV.a[ATTACKER_MARK].v1, 0.0f);
          Gfx2DSetCornerColors(COLOR, COLOR, COLOR, COLOR);
          Gfx2DSetOtherCorners();
          Gfx2DEndDraw();
        }
        TARGET_MARK = -1;
        if (BattleGetStrikeCount(&lbl_8033AEAC, 1) == 2) {
          TARGET_MARK = 0;
        }
        if (BattleGetStrikeCount(&lbl_8033AEAC, 1) == 4) {
          TARGET_MARK = 1;
        }
        if ((TARGET_MARK == 0) || (TARGET_MARK == 1)) {
          Gfx2DBeginDraw(1U);
          quad_from(44.0f + MARK_X, 108.0f + MARK_Y, (f32) MARK_UV.a[TARGET_MARK].u0, (f32) MARK_UV.a[TARGET_MARK].v0, 0.0f);
          quad_to(81.0f + MARK_X, 133.0f + MARK_Y, (f32) MARK_UV.a[TARGET_MARK].u1, (f32) MARK_UV.a[TARGET_MARK].v1, 0.0f);
          Gfx2DSetCornerColors(COLOR, COLOR, COLOR, COLOR);
          Gfx2DSetOtherCorners();
          Gfx2DEndDraw();
        }
      } else {
        Gfx2DStateBegin();
        // the detailed window: hp, attack, defense, hit, critical and attack speed as they are
        Gfx2DStatePicture(WINDOW, 0, 0x11U);
        Gfx2DStateEnd();
        Gfx2DBeginDraw(3U);
        Gfx2DSetCorner1(0.0f, 0.0f, 0.0f, 0.0f);
        Gfx2DSetCorner2(168.0f, 328.0f, 168.0f, 328.0f);
        Gfx2DSetCornerColors(COLOR, COLOR, COLOR, COLOR);
        Gfx2DSetOtherCorners();
        Gfx2DEndDraw();
        Gfx2DStateBegin();
        Gfx2DStateMoveDepth(-1.0f);
        Gfx2DStateTexture(NULL, 0x15);
        Gfx2DStateEnd();
        TextQueueStyled(0x76, 0x4B, 1, 1U, 0U, "%3d", 1.0f, 0.0f, BATTLE->sides[0].unit.HP);
        TextQueueStyled(0x76, 0x69, 1, 1U, 0U, "%3d", 1.0f, 0.0f, BATTLE->sides[0].attack);
        TextQueueStyled(0x76, 0x87, 1, 1U, 0U, "%3d", 1.0f, 0.0f, BATTLE->sides[0].defense);
        TextQueueStyled(0x76, 0xA5, 1, 1U, 0U, "%3d", 1.0f, 0.0f, BATTLE->sides[0].hit);
        TextQueueStyled(0x76, 0xC3, 1, 1U, 0U, "%3d", 1.0f, 0.0f, BATTLE->sides[0].CRITICAL_RATE);
        TextQueueStyled(0x76, 0xE1, 1, 1U, 0U, "%3d", 1.0f, 0.0f, BATTLE->sides[0].speed);
        TextQueueStyled(0xC, 0x4B, 1, 1U, 0U, "%3d", 1.0f, 0.0f, BATTLE->sides[1].unit.HP);
        TextQueueStyled(0xC, 0x87, 1, 1U, 0U, "%3d", 1.0f, 0.0f, BATTLE->sides[1].defense);
        TextQueueStyled(0xC, 0xE1, 1, 1U, 0U, "%3d", 1.0f, 0.0f, BATTLE->sides[1].speed);
        if (BattleGetStrikeCount(&lbl_8033AEAC, 1) != 0) {
          TextQueueStyled(0xC, 0x69, 1, 1U, 0U, "%3d", 1.0f, 0.0f, BATTLE->sides[1].attack);
          TextQueueStyled(0xC, 0xA5, 1, 1U, 0U, "%3d", 1.0f, 0.0f, BATTLE->sides[1].hit);
          TextQueueStyled(0xC, 0xC3, 1, 1U, 0U, "%3d", 1.0f, 0.0f, BATTLE->sides[1].CRITICAL_RATE);
        } else {
          TextQueueStyled(0xC, 0x69, 1, 1U, 0U, "\201|\201|", 1.0f, 0.0f);
          TextQueueStyled(0xC, 0xA5, 1, 1U, 0U, "\201|\201|", 1.0f, 0.0f);
          TextQueueStyled(0xC, 0xC3, 1, 1U, 0U, "\201|\201|", 1.0f, 0.0f);
        }
        ATTACKER_WIDTH2 = (f32) TextWidth((char *)PersonGetName(BATTLE->sides[0].unit.PERSON), -1, 1.0f);
        TextQueueStyled((s16) 84.0f - 0.5f * ATTACKER_WIDTH2, 0xA, 1, 1U, 0U, (const char *)PersonGetName(BATTLE->sides[0].unit.PERSON), 1.0f, 0.0f);
        TARGET_WIDTH2 = (f32) TextWidth((char *)PersonGetName(BATTLE->sides[1].unit.PERSON), -1, 1.0f);
        TextQueueStyled((s16) 84.0f - 0.5f * TARGET_WIDTH2, 0x106, 1, 1U, 0U, (const char *)PersonGetName(BATTLE->sides[1].unit.PERSON), 1.0f, 0.0f);
        ATTACKER_WEAPON2 = item_name(&BATTLE->sides[0].HELD);
        TARGET_WEAPON2 = ItemSlotGetName(&BATTLE->sides[1].HELD);
        if ((void *) BATTLE->sides[0].HELD.ITEM != NULL) {
          TextQueueStyled(0x22, 0x24, 1, 1U, 0U, "%s", 1.0f, 0.0f, ATTACKER_WEAPON2);
        }
        if ((void *) BATTLE->sides[1].HELD.ITEM != NULL) {
          TextQueueStyled(0x22, 0x120, 1, 1U, 0U, "%s", 1.0f, 0.0f, TARGET_WEAPON2);
        }
        if (BATTLE->sides[0].TRIANGLE_HIT > 0) {
          draw_arrow_up(WINDOW, TextWidth(ATTACKER_WEAPON2, -1, 1.0f) + 0x28, ARROW_SHIFT, 1.0f, 40.0f);
        }
        if (BATTLE->sides[0].TRIANGLE_HIT < 0) {
          draw_arrow_down(WINDOW, TextWidth(ATTACKER_WEAPON2, -1, 1.0f) + 0x28, ARROW_SHIFT, 1.0f, 40.0f);
        }
        if (BATTLE->sides[1].TRIANGLE_HIT > 0) {
          draw_arrow_up(WINDOW, TextWidth(TARGET_WEAPON2, -1, 1.0f) + 0x28, ARROW_SHIFT, 1.0f, 292.0f);
        }
        if (BATTLE->sides[1].TRIANGLE_HIT < 0) {
          draw_arrow_down(WINDOW, TextWidth(TARGET_WEAPON2, -1, 1.0f) + 0x28, ARROW_SHIFT, 1.0f, 292.0f);
        }
        if ((void *) BATTLE->sides[0].HELD.ITEM != NULL) {
          ATTACKER_EFFECTIVE2 = 0;
          if (((u8) BATTLE->sides[0].EFFECTIVE != 0) && (BattleGetStrikeCount(&lbl_8033AEAC, 0) >= 1)) {
            ATTACKER_EFFECTIVE2 = 1;
          }
          if ((void *) BATTLE->sides[0].HELD.ITEM != NULL) {
            ATTACKER_ICON2 = BATTLE->sides[0].HELD.ITEM->ICON;
          } else {
            ATTACKER_ICON2 = 0;
          }
          IconSheetPulse(lbl_802FA7E8, 0xA, 0x26, ATTACKER_ICON2 + 0x61, ATTACKER_EFFECTIVE2);
        }
        if ((void *) BATTLE->sides[1].HELD.ITEM != NULL) {
          TARGET_EFFECTIVE2 = 0;
          if (((u8) BATTLE->sides[1].EFFECTIVE != 0) && (BattleGetStrikeCount(&lbl_8033AEAC, 1) >= 1)) {
            TARGET_EFFECTIVE2 = 1;
          }
          if ((void *) BATTLE->sides[1].HELD.ITEM != NULL) {
            TARGET_ICON2 = BATTLE->sides[1].HELD.ITEM->ICON;
          } else {
            TARGET_ICON2 = 0;
          }
          IconSheetPulse(lbl_802FA7E8, 0xA, 0x123, TARGET_ICON2 + 0x61, TARGET_EFFECTIVE2);
        }
      }
      Gfx2DStateBegin();
      Gfx2DStateAlpha(0xFF);
      Gfx2DStateEnd();
      TexturesReleaseSlot(&WINDOW);
    }
  }
}
#pragma pop

/* strings after this function's in the pool that no linked function uses (their user was stripped) */
#pragma force_active off
void CombatWindowDraw_pad2(void) {
  strcpy(0, "IID_RELIVE");
  strcpy(0, "IID_REST");
}
#pragma pop

/* tu file SelectChantTarget */
#pragma push
#ifdef __MWERKS__
extern KouhoOwner802FA28C lbl_802FA198;
#endif
PORT_C_BEGIN
void CollectChantTargets(Unit802BB9C4 *);
PORT_C_END

#pragma force_active on
// the command chant: picks a neighbour who has had its turn
PORT_C_ENTRY void SelectChantTarget(void *PARENT) {
  CollectChantTargets(lbl_802F99A8.UNIT);
#ifdef __MWERKS__
  start_kouho_selector(&lbl_802FA198, (uptr)PARENT);
#else
  KouhoSelectorOpen(&unit_selector(), (uptr)PARENT);
#endif
}
#pragma pop

/* tu file SelectRoarTarget */
#pragma push
PORT_C_BEGIN
void CollectRoarTargets(void *);
PORT_C_END

#pragma force_active on
// the command roar: picks a neighbour to paralyse
PORT_C_ENTRY void SelectRoarTarget(void *PARENT) {
  CollectRoarTargets(lbl_802F99A8.UNIT);
#ifdef __MWERKS__
  start_kouho_selector(&lbl_802FA198, (uptr)PARENT);
#else
  KouhoSelectorOpen(&unit_selector(), (uptr)PARENT);
#endif
}
#pragma pop

/* tu file SelectWarpTile */
#pragma push
#pragma force_active on
// a warp staff, after its target is picked: marks where it can go and lets the player pick a tile
PORT_C_ENTRY void SelectWarpTile(sptr PARENT) {
  MapMarkFreeTilesAround((void *)lbl_802F99A8.TARGET, (s32)UnitGetMagicRange((void *)lbl_802F99A8.UNIT));
  MoveLimitViewOpen();
  ProcStartBlocking(lbl_8028EFA8, (Proc802B0BB8 *)PARENT);
}
#pragma pop

/* tu file TargetTileTake */
#pragma push
PORT_C_BEGIN
void MoveLimitViewClose(void);
PORT_C_END

#pragma force_active on
// takes the tile under the cursor as the target tile. the cursor goes back to the unit
void TargetTileTake(void) {
  lbl_802F99A8.TARGET_X = lbl_8033A708.GRID_X;
  lbl_802F99A8.TARGET_Y = lbl_8033A708.GRID_Y;
  MoveLimitViewClose();
  BMSetCursorOnUnit(&lbl_8033A708, lbl_802F99A8.UNIT);
}
#pragma pop

/* tu file WarpDestUpdate */
#pragma push
#pragma force_active on
// the player picks the tile to warp to: a takes it when the target can stand there, b goes back
void WarpDestUpdate(void *PROC) {
  u32 HELD = PLAYER_PAD->held;
  u32 PRESSED = HELD & (PLAYER_PAD->prev ^ HELD);

  if (PRESSED & PAD_KEY_A) {
    if (lbl_802D49F8.MOVE_STEPS[(s8)lbl_8033A708.GRID_X + ((s8)lbl_8033A708.GRID_Y << 6)] >= 0) {
      SFXPlay("SFX_SYS_SELECT4", 0x64);
      lbl_803754DA = MENU_CLOSE | MENU_SOUND_SELECT;
      ProcGoto((Proc802B0BB8 *)PROC, 0x63);
      return;
    }
  }
  if (PRESSED & PAD_KEY_B) {
    lbl_803754DA = MENU_CLOSE | MENU_SOUND_CANCEL;
    ProcGoto((Proc802B0BB8 *)PROC, 0x63);
  }
}
#pragma pop

/* tu file SelectHammerneTarget */
#pragma push
#ifdef __MWERKS__
extern KouhoOwner802FA28C lbl_802FA25C;
#endif
PORT_C_BEGIN
extern s8 lbl_8037550E;
PORT_C_END
#include "game/proto/unit_action.h"
#ifdef __MWERKS__
void CollectHammerneTargets(void *, void *);
#endif

#pragma force_active on
// a hammerne staff: picks a neighbour with something to repair
PORT_C_ENTRY void SelectHammerneTarget(sptr PARENT) {
#ifdef __MWERKS__
  CollectHammerneTargets(lbl_802F99A8.UNIT, MindGetItemSlot(&lbl_802F99A8)->ITEM);
#else
  CollectHammerneTargets(lbl_802F99A8.UNIT);
#endif
#ifdef __MWERKS__
  if (lbl_8037550E == 0) {
    lbl_802FA25C.VT = lbl_8028EF70;
    lbl_802FA25C.VT = lbl_8028F268;
    lbl_8037550E = 1;
  }
  start_kouho_selector(&lbl_802FA25C, PARENT);
#else
  lbl_8037550E = 1;
  KouhoSelectorOpen(&hammerne_selector(), PARENT);
#endif
}
#pragma pop

/* tu file SelectRescueStaffTarget */
#pragma push
PORT_C_BEGIN
void CollectRescueStaffTargets(void *arg0, void *arg1);
PORT_C_END

#pragma force_active on
// a rescue staff: picks a friend
PORT_C_ENTRY void SelectRescueStaffTarget(sptr PARENT) {
  CollectRescueStaffTargets(lbl_802F99A8.UNIT, (void *)(MindGetItemSlot(&lbl_802F99A8)->ITEM));
#ifdef __MWERKS__
  start_kouho_selector(&lbl_802FA198, PARENT);
#else
  KouhoSelectorOpen(&unit_selector(), PARENT);
#endif
}
#pragma pop

/* tu file SelectMShieldTarget */
#pragma push
PORT_C_BEGIN
extern s8 lbl_8037550D;
PORT_C_END
#ifdef __MWERKS__
extern KouhoOwner802FA28C lbl_802FA250;
#endif
PORT_C_BEGIN
void CollectAdjacentFriends(void *);
PORT_C_END
#pragma force_active on
// a ward staff (IID_MSHIELD): picks a friend next to the unit
PORT_C_ENTRY void SelectMShieldTarget(sptr PARENT) {
  CollectAdjacentFriends(lbl_802F99A8.UNIT);
#ifdef __MWERKS__
  if (!lbl_8037550D) {
    lbl_802FA250.VT = lbl_8028EF70;
    lbl_802FA250.VT = lbl_8028F234;
    lbl_8037550D = 1;
  }
  start_kouho_selector(&lbl_802FA250, PARENT);
#else
  lbl_8037550D = 1;
  KouhoSelectorOpen(&mshield_selector(), PARENT);
#endif
}
#pragma pop

/* tu file SelectWarpTarget */
#pragma push
#ifdef __MWERKS__
extern KouhoOwner802FA28C lbl_802FA1A4;
#endif

#pragma force_active on
// a warp staff: picks the friend to send away
PORT_C_ENTRY void SelectWarpTarget(void *PARENT) {
  CollectAdjacentFriends(lbl_802F99A8.UNIT);
#ifdef __MWERKS__
  start_kouho_selector(&lbl_802FA1A4, (uptr)PARENT);
#else
  KouhoSelectorOpen(&warp_selector(), (uptr)PARENT);
#endif
}
#pragma pop

/* tu file SelectDoor */
#pragma push
PORT_C_BEGIN
extern s8 lbl_8037550C;
PORT_C_END
#ifdef __MWERKS__
extern KouhoOwner802FA28C lbl_802FA244;
#endif
PORT_C_BEGIN
void CollectDoors(Unit802BB9C4 *arg0);
PORT_C_END
#pragma force_active on
// the command for doors
PORT_C_ENTRY void SelectDoor(sptr PARENT) {
  CollectDoors(lbl_802F99A8.UNIT);
#ifdef __MWERKS__
  if (!lbl_8037550C) {
    lbl_802FA244.VT = lbl_8028EF70;
    lbl_802FA244.VT = lbl_8028F200;
    lbl_8037550C = 1;
  }
  start_kouho_selector(&lbl_802FA244, PARENT);
#else
  lbl_8037550C = 1;
  KouhoSelectorOpen(&place_selector<0>(), PARENT);
#endif
}
#pragma pop

/* tu file SelectChest */
#pragma push
PORT_C_BEGIN
extern s8 lbl_8037550B;
PORT_C_END
#ifdef __MWERKS__
extern KouhoOwner802FA28C lbl_802FA238;
#endif
PORT_C_BEGIN
void CollectChests(Unit802BB9C4 *arg0);
PORT_C_END
#pragma force_active on
// the command for chests
PORT_C_ENTRY void SelectChest(sptr PARENT) {
  CollectChests(lbl_802F99A8.UNIT);
#ifdef __MWERKS__
  if (!lbl_8037550B) {
    lbl_802FA238.VT = lbl_8028EF70;
    lbl_802FA238.VT = lbl_8028F200;
    lbl_8037550B = 1;
  }
  start_kouho_selector(&lbl_802FA238, PARENT);
#else
  lbl_8037550B = 1;
  KouhoSelectorOpen(&place_selector<1>(), PARENT);
#endif
}
#pragma pop

/* tu file SelectLockForKey */
#pragma push
PORT_C_BEGIN
extern s8 lbl_8037550A;
PORT_C_END
#ifdef __MWERKS__
extern KouhoOwner802FA28C lbl_802FA22C;
void CollectLocksForKey(void *, u8 *);
#else
PORT_C_ENTRY void CollectLocksForKey(Unit802BB9C4 *, u8);
#endif
#pragma force_active on
// an unlock staff or a key used from the bag: picks one of the doors and chests that OPENS allows
void SelectLockForKey(sptr PARENT) {
  u8 OPENS;

  OPENS = lbl_802F99A8.OPENS;
#ifdef __MWERKS__
  CollectLocksForKey(lbl_802F99A8.UNIT, &OPENS);
#else
  CollectLocksForKey(lbl_802F99A8.UNIT, OPENS);
#endif
#ifdef __MWERKS__
  if (!lbl_8037550A) {
    lbl_802FA22C.VT = lbl_8028EF70;
    lbl_802FA22C.VT = lbl_8028F200;
    lbl_8037550A = 1;
  }
  start_kouho_selector(&lbl_802FA22C, PARENT);
#else
  lbl_8037550A = 1;
  KouhoSelectorOpen(&place_selector<2>(), PARENT);
#endif
}
#pragma pop

/* tu file SelectStealTarget */
#pragma push
PORT_C_BEGIN
extern s8 lbl_80375509;
PORT_C_END
#ifdef __MWERKS__
extern KouhoOwner802FA28C lbl_802FA220;
#endif
PORT_C_BEGIN
void CollectStealTargets(Unit802BB9C4 *);
PORT_C_END
#pragma force_active on
// the command steal
PORT_C_ENTRY void SelectStealTarget(sptr PARENT) {
  CollectStealTargets(lbl_802F99A8.UNIT);
#ifdef __MWERKS__
  if (!lbl_80375509) {
    lbl_802FA220.VT = lbl_8028EF70;
    lbl_802FA220.VT = lbl_8028F1CC;
    lbl_80375509 = 1;
  }
  start_kouho_selector(&lbl_802FA220, PARENT);
#else
  lbl_80375509 = 1;
  KouhoSelectorOpen(&steal_selector(), PARENT);
#endif
}
#pragma pop

/* tu file SelectStatusStaffTarget */
#pragma push
#ifdef __MWERKS__
extern KouhoOwner802FA28C lbl_802FA214;
#endif
PORT_C_BEGIN
extern s8 lbl_80375508;
void CollectStatusStaffTargets(void *, void *);
PORT_C_END

#pragma force_active on
// the staves sleep, silence and berserk: picks an enemy
PORT_C_ENTRY void SelectStatusStaffTarget(sptr PARENT) {
  CollectStatusStaffTargets(lbl_802F99A8.UNIT, MindGetItemSlot(&lbl_802F99A8)->ITEM);
#ifdef __MWERKS__
  if (lbl_80375508 == 0) {
    lbl_802FA214.VT = lbl_8028EF70;
    lbl_802FA214.VT = lbl_8028F198;
    lbl_80375508 = 1;
  }
  start_kouho_selector(&lbl_802FA214, PARENT);
#else
  lbl_80375508 = 1;
  KouhoSelectorOpen(&status_staff_selector(), PARENT);
#endif
}
#pragma pop

/* tu file SelectRestTarget */
#pragma push
PORT_C_BEGIN
void CollectRestTargets(void *arg0, void *arg1);
PORT_C_END

#pragma force_active on
// a restore staff (IID_REST): picks a friend in any state
PORT_C_ENTRY void SelectRestTarget(sptr PARENT) {
  CollectRestTargets(lbl_802F99A8.UNIT, (void *)(MindGetItemSlot(&lbl_802F99A8)->ITEM));
#ifdef __MWERKS__
  start_kouho_selector(&lbl_802FA198, PARENT);
#else
  KouhoSelectorOpen(&unit_selector(), PARENT);
#endif
}
#pragma pop

/* tu file SelectTalkTarget */
#pragma push
PORT_C_BEGIN
void CollectTalkTargets(void *);
PORT_C_END

#pragma force_active on
// the command talk
PORT_C_ENTRY void SelectTalkTarget(void *PARENT) {
  CollectTalkTargets(lbl_802F99A8.UNIT);
#ifdef __MWERKS__
  start_kouho_selector(&lbl_802FA198, (uptr)PARENT);
#else
  KouhoSelectorOpen(&unit_selector(), (uptr)PARENT);
#endif
}
#pragma pop

/* tu file SelectTakeTarget */
#pragma push
PORT_C_BEGIN
extern s8 lbl_80375507;
PORT_C_END
#ifdef __MWERKS__
extern KouhoOwner802FA28C lbl_802FA208;
#endif
PORT_C_BEGIN
void CollectTakeTargets(Unit802BB9C4 *);
PORT_C_END
#pragma force_active on
// the command take: picks the unit whose passenger changes over
PORT_C_ENTRY void SelectTakeTarget(sptr PARENT) {
  CollectTakeTargets(lbl_802F99A8.UNIT);
#ifdef __MWERKS__
  if (!lbl_80375507) {
    lbl_802FA208.VT = lbl_8028EF70;
    lbl_802FA208.VT = lbl_8028F164;
    lbl_802FA208.VT = lbl_8028F130;
    lbl_80375507 = 1;
  }
  start_kouho_selector(&lbl_802FA208, PARENT);
#else
  lbl_80375507 = 1;
  KouhoSelectorOpen(&take_selector(), PARENT);
#endif
}
#pragma pop

/* tu file SelectGiveTarget */
#pragma push
PORT_C_BEGIN
extern s8 lbl_80375506;
PORT_C_END
#ifdef __MWERKS__
extern KouhoOwner802FA28C lbl_802FA1FC;
#endif
PORT_C_BEGIN
void CollectGiveTargets(void *);
PORT_C_END
#pragma force_active on
// the command give: picks the unit that takes over the passenger
PORT_C_ENTRY void SelectGiveTarget(sptr PARENT) {
  CollectGiveTargets(lbl_802F99A8.UNIT);
#ifdef __MWERKS__
  if (!lbl_80375506) {
    lbl_802FA1FC.VT = lbl_8028EF70;
    lbl_802FA1FC.VT = lbl_8028F164;
    lbl_802FA1FC.VT = lbl_8028F0FC;
    lbl_80375506 = 1;
  }
  start_kouho_selector(&lbl_802FA1FC, PARENT);
#else
  lbl_80375506 = 1;
  KouhoSelectorOpen(&give_selector(), PARENT);
#endif
}
#pragma pop

/* tu file SelectHealTarget */
#pragma push
// the native object of a healing staff's selector, the owner with the hp behind it (HealKouhoSelector)
typedef struct {
  KouhoOwner802FA28C OWNER;
  s32 HEAL;
} HealOwner802FA1EC;
#ifdef __MWERKS__
extern HealOwner802FA1EC lbl_802FA1EC;
#endif
PORT_C_BEGIN
extern s8 lbl_80375505;
void CollectHealTargets(void *arg0, void *arg1);
PORT_C_END

#pragma force_active on
// the healing staves for one target: picks a hurt friend. the window shows what the staff and the magic of its user give
// back
PORT_C_ENTRY void SelectHealTarget(uptr PARENT) {
#ifdef __MWERKS__
  CollectHealTargets(lbl_802F99A8.UNIT, MindGetItemSlot(&lbl_802F99A8)->ITEM);
  if (lbl_80375505 == 0) {
    lbl_802FA1EC.OWNER.VT = lbl_8028EF70;
    lbl_802FA1EC.OWNER.VT = lbl_8028F0C8;
    lbl_80375505 = 1;
  }
  lbl_802FA1EC.HEAL = StaffGetHealing((uptr)MindGetItemSlot(&lbl_802F99A8)->ITEM);
  lbl_802FA1EC.HEAL += UnitGetMpow(lbl_802F99A8.UNIT);
  start_kouho_selector(&lbl_802FA1EC, PARENT);
#else
  HealKouhoSelector &SELECTOR = heal_selector();
  CollectHealTargets(lbl_802F99A8.UNIT, MindGetItemSlot(&lbl_802F99A8)->ITEM);
  lbl_80375505 = 1;
  SELECTOR.HEAL = StaffGetHealing((uptr)(MindGetItemSlot(&lbl_802F99A8)->ITEM));
  SELECTOR.HEAL += UnitGetMpow(lbl_802F99A8.UNIT);
  KouhoSelectorOpen(&SELECTOR, PARENT);
#endif
}
#pragma pop

/* tu file SelectTradeTarget */
#pragma push
PORT_C_BEGIN
extern s8 lbl_80375504;
PORT_C_END
#ifdef __MWERKS__
extern KouhoOwner802FA28C lbl_802FA1E0;
#endif
PORT_C_BEGIN
PORT_C_ENTRY void CollectTradeTargets(Unit802BB9C4 *UNIT, s32 MODE);
PORT_C_END
#pragma force_active on
// the command trade
PORT_C_ENTRY void SelectTradeTarget(sptr PARENT) {
  CollectTradeTargets(PORT_CAST(Unit802BB9C4 *, lbl_802F99A8.UNIT), lbl_802F99A8.SLOT);
#ifdef __MWERKS__
  if (!lbl_80375504) {
    lbl_802FA1E0.VT = lbl_8028EF70;
    lbl_802FA1E0.VT = lbl_8028F094;
    lbl_80375504 = 1;
  }
  start_kouho_selector(&lbl_802FA1E0, PARENT);
#else
  lbl_80375504 = 1;
  KouhoSelectorOpen(&trade_selector(), PARENT);
#endif
}
#pragma pop

/* tu file SelectDropTile */
#pragma push
PORT_C_BEGIN
void CollectDropTiles(Unit802BB9C4 *);
PORT_C_END
#ifdef __MWERKS__
extern KouhoOwner802FA28C lbl_802FA1D4;
#endif
PORT_C_BEGIN
extern s8 lbl_80375503;
PORT_C_END

#pragma force_active on
// the command drop: picks the tile to set the passenger down on
PORT_C_ENTRY void SelectDropTile(void *PARENT) {
  CollectDropTiles(lbl_802F99A8.UNIT);
#ifdef __MWERKS__
  if (lbl_80375503 == 0) {
    lbl_802FA1D4.VT = lbl_8028EF70;
    lbl_80375503 = 1;
  }
  start_kouho_selector(&lbl_802FA1D4, (uptr)PARENT);
#else
  lbl_80375503 = 1;
  KouhoSelectorOpen(&drop_selector(), (uptr)PARENT);
#endif
}
#pragma pop

/* tu file SelectRescueTarget */
#pragma push
PORT_C_BEGIN
extern s8 lbl_80375502;
PORT_C_END
#ifdef __MWERKS__
extern KouhoOwner802FA28C lbl_802FA1C8;
#endif
PORT_C_BEGIN
void CollectRescueTargets(void *);
PORT_C_END
#pragma force_active on
// the command rescue
PORT_C_ENTRY void SelectRescueTarget(sptr PARENT) {
  CollectRescueTargets(lbl_802F99A8.UNIT);
#ifdef __MWERKS__
  if (!lbl_80375502) {
    lbl_802FA1C8.VT = lbl_8028EF70;
    lbl_802FA1C8.VT = lbl_8028F164;
    lbl_802FA1C8.VT = lbl_8028F060;
    lbl_80375502 = 1;
  }
  start_kouho_selector(&lbl_802FA1C8, PARENT);
#else
  lbl_80375502 = 1;
  KouhoSelectorOpen(&rescue_selector(), PARENT);
#endif
}
#pragma pop

/* tu file SelectSmiteTarget */
#pragma push
#ifdef __MWERKS__
extern KouhoOwner802FA28C lbl_802FA1BC;
#endif
PORT_C_BEGIN
extern s8 lbl_80375501;
void CollectShoveTargets(Unit802BB9C4 *, s32);
PORT_C_END

#pragma force_active on
// the command smite: a shove by two tiles
PORT_C_ENTRY void SelectSmiteTarget(sptr PARENT) {
  CollectShoveTargets(lbl_802F99A8.UNIT, 2);
#ifdef __MWERKS__
  if (lbl_80375501 == 0) {
    lbl_802FA1BC.VT = lbl_8028EF70;
    lbl_802FA1BC.VT = lbl_8028F164;
    lbl_802FA1BC.VT = lbl_8028F02C;
    lbl_80375501 = 1;
  }
  start_kouho_selector(&lbl_802FA1BC, PARENT);
#else
  lbl_80375501 = 1;
  KouhoSelectorOpen(&smite_selector(), PARENT);
#endif
}
#pragma pop

/* tu file SelectShoveTarget */
#pragma push
#ifdef __MWERKS__
extern KouhoOwner802FA28C lbl_802FA1B0;
#endif
PORT_C_BEGIN
extern s8 lbl_80375500;
PORT_C_END

#pragma force_active on
// the command shove
PORT_C_ENTRY void SelectShoveTarget(sptr PARENT) {
  CollectShoveTargets(lbl_802F99A8.UNIT, 1);
#ifdef __MWERKS__
  if (lbl_80375500 == 0) {
    lbl_802FA1B0.VT = lbl_8028EF70;
    lbl_802FA1B0.VT = lbl_8028F164;
    lbl_802FA1B0.VT = lbl_8028F02C;
    lbl_80375500 = 1;
  }
  start_kouho_selector(&lbl_802FA1B0, PARENT);
#else
  lbl_80375500 = 1;
  KouhoSelectorOpen(&shove_selector(), PARENT);
#endif
}
#pragma pop

/* tu file ShoveWindowDraw */
#pragma push
#pragma cplusplus on
#include "game/map/kouho_owner.h"

#pragma force_active on
// shove and smite: hp, weight and states of the target below, the same of the unit above, and an arrow down
extern "C" void ShoveWindowDraw(Obj8002F0B0 *OWNER, KouhoSelectorProc *SELECTOR) {
    s32 ALPHA;
    s32 Y;
    s32 X;
    s32 ARROW_ALPHA;
    s32 ARROW_Y;
    s32 ARROW_X;

    if (SELECTOR->W.CURRENT == NULL) {
        return;
    }
    if (SELECTOR->W.CURRENT != NULL) {
        OWNER->v0(&X, &Y, &ALPHA);
        Gfx2DStateBegin();
        Gfx2DStateTransform(PORT_HUD_LEFT(X + 0x20), Y + 0xB0, (100.0f), (1.0f));
        Gfx2DStateAlpha(ALPHA);
        Gfx2DStateEnd();
        TargetWindowDrawUnit(KouhoGetUnit(SELECTOR->W.CURRENT));
        Gfx2DStateBegin();
        Gfx2DStateTransform(PORT_HUD_LEFT(X + 0x20), Y + 0x30, (100.0f), (1.0f));
        Gfx2DStateEnd();
        TargetWindowDrawUnit(lbl_802F99A8.UNIT);
        Gfx2DStateBegin();
        Gfx2DStateAlpha(0xFF);
        Gfx2DStateEnd();
    }
    OWNER->v0(&ARROW_X, &ARROW_Y, &ARROW_ALPHA);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth((-1.0f));
    Gfx2DStateAlpha(ARROW_ALPHA);
    Gfx2DStateEnd();
    DrawArrow(0x64, 0x6A, 0);
    Gfx2DStateBegin();
    Gfx2DStateAlpha(0xFF);
    Gfx2DStateEnd();
}
#pragma pop

/* tu file RescueWindowDraw */
#pragma push
#pragma cplusplus on

#pragma force_active on
// rescue: as for a shove, with the arrow up
extern "C" void RescueWindowDraw(Obj8002F0B0 *OWNER, KouhoSelectorProc *SELECTOR) {
    s32 ALPHA;
    s32 Y;
    s32 X;
    s32 ARROW_ALPHA;
    s32 ARROW_Y;
    s32 ARROW_X;

    if (SELECTOR->W.CURRENT == NULL) {
        return;
    }
    if (SELECTOR->W.CURRENT != NULL) {
        OWNER->v0(&X, &Y, &ALPHA);
        Gfx2DStateBegin();
        Gfx2DStateTransform(PORT_HUD_LEFT(X + 0x20), Y + 0xB0, (100.0f), (1.0f));
        Gfx2DStateAlpha(ALPHA);
        Gfx2DStateEnd();
        TargetWindowDrawUnit(KouhoGetUnit(SELECTOR->W.CURRENT));
        Gfx2DStateBegin();
        Gfx2DStateTransform(PORT_HUD_LEFT(X + 0x20), Y + 0x30, (100.0f), (1.0f));
        Gfx2DStateEnd();
        TargetWindowDrawUnit(lbl_802F99A8.UNIT);
        Gfx2DStateBegin();
        Gfx2DStateAlpha(0xFF);
        Gfx2DStateEnd();
    }
    OWNER->v0(&ARROW_X, &ARROW_Y, &ARROW_ALPHA);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth((-1.0f));
    Gfx2DStateAlpha(ARROW_ALPHA);
    Gfx2DStateEnd();
    DrawArrow(0x64, 0x6A, 1);
    Gfx2DStateBegin();
    Gfx2DStateAlpha(0xFF);
    Gfx2DStateEnd();
}
#pragma pop

/* tu file TradeWindowDraw */
#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
// trade: the bag of the target
void TradeWindowDraw(Obj8002F0B0 *OWNER, KouhoSelectorProc *SELECTOR) {
  s32 X;
  s32 Y;
  s32 ALPHA;

  if (SELECTOR->W.CURRENT != NULL) {
    OWNER->v0(&X, &Y, &ALPHA);
    Gfx2DStateBegin();
    Gfx2DStateTransform(PORT_HUD_LEFT(X + 0x20), Y + 0x30, (100.0f), (1.0f));
    Gfx2DStateAlpha(ALPHA);
    Gfx2DStateEnd();
    TargetWindowDrawItems(KouhoGetUnit(SELECTOR->W.CURRENT));
    Gfx2DStateBegin();
    Gfx2DStateAlpha(0xff);
    Gfx2DStateEnd();
  }
}
#pragma pop
}
#pragma pop

/* tu file HealWindowDraw */
#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
// a healing staff: the hp of the target before and after
void HealWindowDraw(HealKouhoSelector *OWNER, KouhoSelectorProc *SELECTOR) {
  s32 X;
  s32 Y;
  s32 ALPHA;

  if (SELECTOR->W.CURRENT != NULL) {
    OWNER->v0(&X, &Y, &ALPHA);
    Gfx2DStateBegin();
    Gfx2DStateTransform(PORT_HUD_LEFT((f32)(X + 0x20)), (f32)(Y + 0x30), (100.0f), (1.0f));
    Gfx2DStateAlpha(ALPHA);
    Gfx2DStateEnd();
    TargetWindowDrawHeal(KouhoGetUnit(SELECTOR->W.CURRENT), OWNER->HEAL);
    Gfx2DStateBegin();
    Gfx2DStateAlpha(0xff);
    Gfx2DStateEnd();
  }
}
#pragma pop
}
#pragma pop

/* tu file GiveWindowDraw */
#pragma push
#pragma cplusplus on

#pragma force_active on
// give: the unit with its passenger above, the target below, and an arrow down
extern "C" void GiveWindowDraw(Obj8002F0B0 *OWNER, KouhoSelectorProc *SELECTOR) {
  s32 X;
  s32 Y;
  s32 ALPHA;

  if (SELECTOR->W.CURRENT != NULL) {
    OWNER->v0(&X, &Y, &ALPHA);
    Gfx2DStateBegin();
    Gfx2DStateTransform(PORT_HUD_LEFT(X + 0x20), Y + 0x118, (100.0f), (1.0f));
    Gfx2DStateAlpha(ALPHA);
    Gfx2DStateEnd();
    TargetWindowDrawUnit(KouhoGetUnit(SELECTOR->W.CURRENT));
    Gfx2DStateBegin();
    Gfx2DStateTransform(PORT_HUD_LEFT(X + 0x20), Y + 0x30, (100.0f), (1.0f));
    Gfx2DStateEnd();
    TargetWindowDrawPair(lbl_802F99A8.UNIT);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth((-1.0f));
    Gfx2DStateEnd();
    DrawArrow(0x64, 0xD2, 0);
    Gfx2DStateBegin();
    Gfx2DStateAlpha(0xFF);
    Gfx2DStateEnd();
  }
}
#pragma pop

/* tu file TakeWindowDraw */
#pragma push
#pragma cplusplus on
extern "C" {
#pragma push
#pragma force_active on
// take: the target with its passenger below, the unit above, and an arrow up
void TakeWindowDraw(Obj8002F0B0 *OWNER, KouhoSelectorProc *SELECTOR) {
  s32 X;
  s32 Y;
  s32 ALPHA;
  s32 ARROW_ALPHA;
  s32 ARROW_Y;
  s32 ARROW_X;

  if (SELECTOR->W.CURRENT != NULL) {
    OWNER->v0(&X, &Y, &ALPHA);
    Gfx2DStateBegin();
    Gfx2DStateTransform(PORT_HUD_LEFT(X + 0x20), Y + 0xB0, (100.0f), (1.0f));
    Gfx2DStateAlpha(ALPHA);
    Gfx2DStateEnd();
    TargetWindowDrawPair(KouhoGetUnit(SELECTOR->W.CURRENT));
    Gfx2DStateBegin();
    Gfx2DStateTransform(PORT_HUD_LEFT(X + 0x20), Y + 0x30, (100.0f), (1.0f));
    Gfx2DStateEnd();
    TargetWindowDrawUnit(lbl_802F99A8.UNIT);
    Gfx2DStateBegin();
    Gfx2DStateAlpha(0xFF);
    Gfx2DStateEnd();
    OWNER->v0(&ARROW_X, &ARROW_Y, &ARROW_ALPHA);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth((-1.0f));
    Gfx2DStateAlpha(ARROW_ALPHA);
    Gfx2DStateEnd();
    DrawArrow(0x64, 0x6A, 1);
    Gfx2DStateBegin();
    Gfx2DStateAlpha(0xFF);
    Gfx2DStateEnd();
  }
}
#pragma pop
}
#pragma pop

/* tu file UnitPairWindowDraw */
#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
// the target below and the unit above without an arrow. every selector that shows two units starts from this one, none
// keeps it
void UnitPairWindowDraw(Obj8002F0B0 *OWNER, KouhoSelectorProc *SELECTOR) {
  s32 X;
  s32 Y;
  s32 ALPHA;

  if (SELECTOR->W.CURRENT != NULL) {
    OWNER->v0(&X, &Y, &ALPHA);
    Gfx2DStateBegin();
    Gfx2DStateTransform(PORT_HUD_LEFT(X + 0x20), Y + 0xB0, (100.0f), (1.0f));
    Gfx2DStateAlpha(ALPHA);
    Gfx2DStateEnd();
    TargetWindowDrawUnit(KouhoGetUnit(SELECTOR->W.CURRENT));
    Gfx2DStateBegin();
    Gfx2DStateTransform(PORT_HUD_LEFT(X + 0x20), Y + 0x30, (100.0f), (1.0f));
    Gfx2DStateEnd();
    TargetWindowDrawUnit(lbl_802F99A8.UNIT);
    Gfx2DStateBegin();
    Gfx2DStateAlpha(0xff);
    Gfx2DStateEnd();
  }
}
#pragma pop
}
#pragma pop

/* tu file StatusStaffWindowDraw */
#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
// a status staff: resistance of the target and the hit rate
void StatusStaffWindowDraw(Obj8002F0B0 *OWNER, KouhoSelectorProc *SELECTOR) {
  s32 X;
  s32 Y;
  s32 ALPHA;
  void *UNIT;
  s32 HIT_RATE;

  if (SELECTOR->W.CURRENT != NULL) {
    OWNER->v0(&X, &Y, &ALPHA);
    Gfx2DStateBegin();
    Gfx2DStateTransform(PORT_HUD_LEFT(X + 0x20), Y + 0x30, (100.0f), (1.0f));
    Gfx2DStateAlpha(ALPHA);
    Gfx2DStateEnd();
    UNIT = lbl_802F99A8.UNIT;
    HIT_RATE = UnitGetStaffHitRate(UNIT, KouhoGetUnit(SELECTOR->W.CURRENT));
    TargetWindowDrawHitRate(KouhoGetUnit(SELECTOR->W.CURRENT), HIT_RATE);
    Gfx2DStateBegin();
    Gfx2DStateAlpha(0xFF);
    Gfx2DStateEnd();
  }
}
#pragma pop
}
#pragma pop

/* tu file StealWindowDraw */
#pragma push
#pragma cplusplus on

#pragma force_active on
// steal: the bag of the target, with what this unit can take
extern "C" void StealWindowDraw(Obj8002F0B0 *OWNER, KouhoSelectorProc *SELECTOR) {
  s32 X;
  s32 Y;
  s32 ALPHA;
  Unit802BB9C4 *THIEF;

  if (SELECTOR->W.CURRENT != NULL) {
    OWNER->v0(&X, &Y, &ALPHA);
    Gfx2DStateBegin();
    Gfx2DStateTransform(PORT_HUD_LEFT((f32) (X + 0x20)), (f32) (Y + 0x30), (100.0f), (1.0f));
    Gfx2DStateAlpha(ALPHA);
    Gfx2DStateEnd();
    THIEF = lbl_802F99A8.UNIT;
    TargetWindowDrawStealable(KouhoGetUnit(SELECTOR->W.CURRENT), THIEF);
    Gfx2DStateBegin();
    Gfx2DStateAlpha(0xff);
    Gfx2DStateEnd();
  }
}
#pragma pop

/* tu file StealSelectSound */
#pragma push
#pragma force_active on
// the sound of a for steal
char *StealSelectSound(void) {
  return "SFX_SYS_SELECT1";
}
#pragma pop

/* tu file LockSelectTake */
#pragma push
#pragma force_active on
// a for doors and chests: takes the tile alone, the target unit stays as it was
s32 LockSelectTake(void *OWNER, void *SELECTOR) {
  Pos802F99C0 *PLACE = ((KouhoSelectorProc *)SELECTOR)->W.CURRENT;
  u8 X, Y;
  if (PLACE == NULL) {
    return MENU_SOUND_MISS;
  }
  X = PLACE->x;
  Y = PLACE->y;
  lbl_802F99A8.TARGET_X = X;
  lbl_802F99A8.TARGET_Y = Y;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file MShieldWindowDraw */
#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
// a ward staff: the resistance of the target before and after. the staff sets its bonus back to 7
void MShieldWindowDraw(Obj8002F0B0 *OWNER, KouhoSelectorProc *SELECTOR) {
  s32 X;
  s32 Y;
  s32 ALPHA;
  Unit802BB9C4 *TARGET;

  if (SELECTOR->W.CURRENT != NULL) {
    OWNER->v0(&X, &Y, &ALPHA);
    Gfx2DStateBegin();
    Gfx2DStateTransform(PORT_HUD_LEFT(X + 0x20), Y + 0x30, (100.0f), (1.0f));
    Gfx2DStateAlpha(ALPHA);
    Gfx2DStateEnd();
    TARGET = KouhoGetUnit(SELECTOR->W.CURRENT);
    TargetWindowDrawStat(KouhoGetUnit(SELECTOR->W.CURRENT), 7, 7 - TARGET->ST.MSHIELD);
    Gfx2DStateBegin();
    Gfx2DStateAlpha(0xFF);
    Gfx2DStateEnd();
  }
}
#pragma pop
}
#pragma pop

/* tu file HammerneWindowDraw */
#pragma push
#pragma cplusplus on

extern "C" {
void TargetWindowDrawWeapons(Unit802BB9C4 *);

#pragma push
#pragma force_active on
// a hammerne staff: the weapons and staves of the target
void HammerneWindowDraw(Obj8002F0B0 *OWNER, KouhoSelectorProc *SELECTOR) {
  s32 X;
  s32 Y;
  s32 ALPHA;

  if (SELECTOR->W.CURRENT != NULL) {
    OWNER->v0(&X, &Y, &ALPHA);
    Gfx2DStateBegin();
    Gfx2DStateTransform(PORT_HUD_LEFT(X + 0x20), Y + 0x30, (100.0f), (1.0f));
    Gfx2DStateAlpha(ALPHA);
    Gfx2DStateEnd();
    TargetWindowDrawWeapons(KouhoGetUnit(SELECTOR->W.CURRENT));
    Gfx2DStateBegin();
    Gfx2DStateAlpha(0xff);
    Gfx2DStateEnd();
  }
}
#pragma pop
}
#pragma pop

/* tu file HammerneSelectSound */
#pragma push
#pragma force_active on
// the sound of a for a hammerne staff
char *HammerneSelectSound(void) {
  return "SFX_SYS_SELECT1";
}
#pragma pop

/* tu file ShooterTargetWeapon */
#pragma push
PORT_C_BEGIN
#ifdef __MWERKS__
extern ItemSlot lbl_80375518;
#else
ItemSlot lbl_80375518;
#endif
PORT_C_END
#ifdef __MWERKS__
// the native call passes the coordinates as unextended words
EvEntry80335B58 *MapObjectFind(void *LIST, s32 X, s32 Y, s32 TYPE);
#else
PORT_C_ENTRY EvEntry80335B58 *MapObjectFind(void *LIST, s8 X, s8 Y, u8 TYPE);
#endif

#pragma force_active on
// the weapon of a shooter command: the shooter on the unit's tile
ItemSlot *ShooterTargetWeapon(void) {
  sptr SHOOTER;

  SHOOTER = (sptr)ItemGetByIndex(MapObjectFind(&MAP_OBJECTS, lbl_802F99A8.UX, lbl_802F99A8.UY, MAP_EVENT_SHOOTER)->ITEM);
  ItemSlotSetItem(&lbl_80375518, (void *)SHOOTER);
  return &lbl_80375518;
}
#pragma pop

/* tu file AttackWindowDraw */
#pragma push
#pragma cplusplus on

#pragma force_active on
// an attack: the forecast
extern "C" void AttackWindowDraw(Obj8002F0B0 *OWNER, KouhoSelectorProc *SELECTOR) {
  extern void CombatWindowDraw(Unit802BB9C4 *arg0, s32 arg1, s32 arg2, s32 arg3);
  s32 X;
  s32 Y;
  s32 ALPHA;

  if (SELECTOR != NULL && SELECTOR->W.CURRENT != NULL && KouhoGetUnit(SELECTOR->W.CURRENT) != NULL) {
    OWNER->v0(&X, &Y, &ALPHA);
    CombatWindowDraw(KouhoGetUnit(SELECTOR->W.CURRENT), X, Y, ALPHA);
  }
}
#pragma pop

/* tu file AttackTargetChanged */
#pragma push
#pragma cplusplus on
extern "C" {
#pragma push
#pragma force_active on
// an attack, the cursor came to another tile: the unit turns that way, the target turns to it, and the forecast is worked
// out
void AttackTargetChanged(AttackKouhoSelector *OWNER, KouhoSelectorProc *SELECTOR) {
    void *PLACE;
    void *UNIT;
    void *ATTACKER;

    MuRotationToTile(lbl_802F99A8.UNIT, SELECTOR->W.CUR_X, SELECTOR->W.CUR_Y, 8, 0);
    PLACE = SELECTOR->W.CURRENT;
    if (PLACE != NULL && KouhoGetUnit(PLACE) != NULL) {
        UNIT = lbl_802F99A8.UNIT;
        MuRotationToUnit(KouhoGetUnit(PLACE), UNIT, 8, 0);
        ATTACKER = lbl_802F99A8.UNIT;
        BattleSetUpUnits(&lbl_8033AEAC, (Unit802BB9C4 *)ATTACKER, KouhoGetUnit(PLACE));
        BattleArmWithItem(&lbl_8033AEAC, OWNER->v11());
        (*(void (*)(void *OWNER, u8 SELECTOR))&(*(void (*)(void *, u8))&BattleForecast))(&lbl_8033AEAC, lbl_802F99A8.MODE == MIND_GAMBLE ? MIND_GAMBLE : MIND_ATTACK);
    }
}
#pragma pop
}
#pragma pop

/* tu file AttackTargetWeapon */
#pragma push
#pragma force_active on
// the weapon of an attack: the equipped one. the call leaves it in the return register
void AttackTargetWeapon(void) {
  UnitGetWeapon(lbl_802F99A8.UNIT);
}
#pragma pop

/* tu file AttackSelectTake */
#pragma push
static inline void set_target_tile(G802F99A8 *ACTION, u8 X, u8 Y) {
  ACTION->TARGET_X = X;
  ACTION->TARGET_Y = Y;
  ACTION->TARGET = NULL;
}

#pragma force_active on
// a for an attack: takes the unit there, or the breakable object on a tile without one
s32 AttackSelectTake(void *OWNER, void *SELECTOR) {
  Pos802F99C0 *POSITION = ((KouhoSelectorProc *)SELECTOR)->W.CURRENT;
  if (POSITION == NULL) {
    return MENU_SOUND_MISS;
  }
  if (KouhoGetUnit(POSITION) != NULL) {
    return TargetSelectTake(OWNER, SELECTOR);
  }
  if ((u8)POSITION->VALUE != 0) {
    set_target_tile(&lbl_802F99A8, POSITION->x, POSITION->y);
    return MENU_CLOSE | MENU_SOUND_SELECT;
  }
  return 0;
}
#pragma pop

/* tu file AttackSelectOpen */
#pragma push
#pragma force_active on
// an attack opens: shows the range of the weapon, which the command menu has marked
void AttackSelectOpen(void) {
    MoveLimitViewOpen();
}
#pragma pop

/* tu file VortexTargetWeapon */
#pragma push
#pragma force_active on
// the weapon of the vortex command
ItemSlot *VortexTargetWeapon(void) {
  ItemSlotSetItem(&lbl_80375518, ItemGetByIID("IID_FLUTTER"));
  return &lbl_80375518;
}
#pragma pop

#ifndef __MWERKS__
PORT_C_BEGIN
void TargetWindowDraw(Obj8002F0B0 *arg0, KouhoSelectorProc *arg1);
char *WarpSelectSound(void);
PORT_C_END
namespace {
template <class BASE>
class KouhoSelectorOf : public BASE {
public:
  void v0(s32 *X, s32 *Y, s32 *ALPHA) override { TargetSelectSlideIn(&this->TICKS, X, Y, ALPHA); }
  void v1(void *) override { TargetSelectOpen(); }
  void v2(void *CURSOR) override { TargetSelectClose(this, static_cast<KouhoSelectorProc *>(CURSOR)); }
  u8 v3(void *CURSOR) override { return TargetSelectTake(this, CURSOR); }
  u8 v4(void *) override { return TargetSelectCancel(); }
  void v5(void *) override { TargetSelectChanged(); }
  void v6() override { TargetSelectUnusedNop(); }
  void v7(void *CURSOR) override { TargetSelectMoveCursor(this, static_cast<KouhoSelectorProc *>(CURSOR)); }
  void v8(void *) override { TargetSelectDrawCursor(); }
  void v9(void *) override { TargetSelectDrawNop(); }
  char *v10() override { return TargetSelectSound(); }
};
typedef KouhoSelectorOf<Obj8002F0B0> TargetSelector;

template <void (*DRAW)(Obj8002F0B0 *, KouhoSelectorProc *),
          char *(*SOUND)() = TargetSelectSound>
class WindowTargetSelector : public TargetSelector {
public:
  void v9(void *CURSOR) override { DRAW(this, static_cast<KouhoSelectorProc *>(CURSOR)); }
  char *v10() override { return SOUND(); }
};

// doors and chests (lbl_8028F200): shows nothing
class PlaceSelector : public TargetSelector {
public:
  u8 v3(void *CURSOR) override { return LockSelectTake(this, CURSOR); }
};

// a healing staff (lbl_8028F0C8)
class HealTargetSelector : public KouhoSelectorOf<HealKouhoSelector> {
public:
  void v9(void *CURSOR) override { HealWindowDraw(this, static_cast<KouhoSelectorProc *>(CURSOR)); }
};

template <ItemSlot *(*ITEM)()>
class ItemTargetSelector : public WeaponTargetSelector {
public:
  ItemSlot *v11() override { return ITEM(); }
};
}

static Obj8002F0B0 &vortex_selector() {
  static ItemTargetSelector<VortexTargetWeapon> SELECTOR;
  return SELECTOR;
}

static Obj8002F0B0 &shooter_tile_selector() {
  static ItemTargetSelector<ShooterTargetWeapon> SELECTOR;
  return SELECTOR;
}

static Obj8002F0B0 &hammerne_selector() {
  static WindowTargetSelector<HammerneWindowDraw, HammerneSelectSound> SELECTOR;
  return SELECTOR;
}

static Obj8002F0B0 &status_staff_selector() {
  static WindowTargetSelector<StatusStaffWindowDraw> SELECTOR;
  return SELECTOR;
}

static Obj8002F0B0 &drop_selector() {
  static TargetSelector SELECTOR;
  return SELECTOR;
}

static Obj8002F0B0 &smite_selector() {
  static WindowTargetSelector<ShoveWindowDraw> SELECTOR;
  return SELECTOR;
}
static Obj8002F0B0 &shove_selector() {
  static WindowTargetSelector<ShoveWindowDraw> SELECTOR;
  return SELECTOR;
}

// the objects TargetSelectStaticInit constructs at lbl_802FA198 and lbl_802FA1A4
static Obj8002F0B0 &unit_selector() {
  static WindowTargetSelector<TargetWindowDraw> SELECTOR;
  return SELECTOR;
}

static Obj8002F0B0 &warp_selector() {
  static WindowTargetSelector<TargetWindowDraw, WarpSelectSound> SELECTOR;
  return SELECTOR;
}

static Obj8002F0B0 &mshield_selector() {
  static WindowTargetSelector<MShieldWindowDraw> SELECTOR;
  return SELECTOR;
}

// one object per entry, as the native statics at lbl_802FA244, lbl_802FA238 and lbl_802FA22C
template <int ID>
static Obj8002F0B0 &place_selector() {
  static PlaceSelector SELECTOR;
  return SELECTOR;
}

static Obj8002F0B0 &steal_selector() {
  static WindowTargetSelector<StealWindowDraw, StealSelectSound> SELECTOR;
  return SELECTOR;
}

static Obj8002F0B0 &take_selector() {
  static WindowTargetSelector<TakeWindowDraw> SELECTOR;
  return SELECTOR;
}

static Obj8002F0B0 &give_selector() {
  static WindowTargetSelector<GiveWindowDraw> SELECTOR;
  return SELECTOR;
}

static HealKouhoSelector &heal_selector() {
  static HealTargetSelector SELECTOR;
  return SELECTOR;
}

static Obj8002F0B0 &trade_selector() {
  static WindowTargetSelector<TradeWindowDraw> SELECTOR;
  return SELECTOR;
}

static Obj8002F0B0 &rescue_selector() {
  static WindowTargetSelector<RescueWindowDraw> SELECTOR;
  return SELECTOR;
}

#endif

/* tu file TargetSelectStaticInit */
#pragma push
#ifdef __MWERKS__
void __register_global_object(void *, void *, void *);
#endif

// the static objects of this tu in .bss order. the host builds the selectors as classes and keeps only the byte arrays it still reads
#ifdef __MWERKS__
static KouhoOwner802FA28C lbl_802FA198;
static KouhoOwner802FA28C lbl_802FA1A4;
static KouhoOwner802FA28C lbl_802FA1B0;
static KouhoOwner802FA28C lbl_802FA1BC;
static KouhoOwner802FA28C lbl_802FA1C8;
static KouhoOwner802FA28C lbl_802FA1D4;
static KouhoOwner802FA28C lbl_802FA1E0;
static HealOwner802FA1EC lbl_802FA1EC;
static KouhoOwner802FA28C lbl_802FA1FC;
static KouhoOwner802FA28C lbl_802FA208;
static KouhoOwner802FA28C lbl_802FA214;
static KouhoOwner802FA28C lbl_802FA220;
static KouhoOwner802FA28C lbl_802FA22C;
static KouhoOwner802FA28C lbl_802FA238;
static KouhoOwner802FA28C lbl_802FA244;
static KouhoOwner802FA28C lbl_802FA250;
static KouhoOwner802FA28C lbl_802FA25C;
static KouhoOwner802FA28C lbl_802FA268;
static u8 lbl_802FA274[0xC];

#pragma push
#pragma force_active off
void pad_80033220(void) {
  ((u8 *)&lbl_802FA198)[0] = 0;
  ((u8 *)&lbl_802FA1A4)[0] = 0;
  ((u8 *)&lbl_802FA1B0)[0] = 0;
  ((u8 *)&lbl_802FA1BC)[0] = 0;
  ((u8 *)&lbl_802FA1C8)[0] = 0;
  ((u8 *)&lbl_802FA1D4)[0] = 0;
  ((u8 *)&lbl_802FA1E0)[0] = 0;
  ((u8 *)&lbl_802FA1EC)[0] = 0;
  ((u8 *)&lbl_802FA1FC)[0] = 0;
  ((u8 *)&lbl_802FA208)[0] = 0;
  ((u8 *)&lbl_802FA214)[0] = 0;
  ((u8 *)&lbl_802FA220)[0] = 0;
  ((u8 *)&lbl_802FA22C)[0] = 0;
  ((u8 *)&lbl_802FA238)[0] = 0;
  ((u8 *)&lbl_802FA244)[0] = 0;
  ((u8 *)&lbl_802FA250)[0] = 0;
  ((u8 *)&lbl_802FA25C)[0] = 0;
  ((u8 *)&lbl_802FA268)[0] = 0;
  lbl_802FA274[0] = 0;
}
#pragma pop

static inline void build_base(KouhoOwner802FA28C *p) { p->VT = lbl_8028EF70; }
static inline void build_unit(KouhoOwner802FA28C *p) { build_base(p); p->VT = lbl_8028F378; }
static inline void build_warp(KouhoOwner802FA28C *p) { build_unit(p); p->VT = lbl_8028F344; }
#endif

#pragma force_active on
// builds the static objects of this file
PORT_C_ENTRY void TargetSelectStaticInit(void) {
#ifdef __MWERKS__
  build_unit(&lbl_802FA198);
  build_warp(&lbl_802FA1A4);
  __register_global_object(ItemSlotConstruct(&lbl_80375518), ItemSlotDestroy, lbl_802FA274);
#else
  port_construct_item_slot(&lbl_80375518);
  port_rt_register_global_object(&lbl_80375518, port_destroy_item_slot);
#endif
}
#pragma pop

/* tu file WarpSelectSound */
#pragma push
#pragma force_active on
// the sound of a for a warp staff
char *WarpSelectSound(void) {
  return "SFX_SYS_SELECT1";
}
#pragma pop

/* tu file TargetWindowDraw */
#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
// chant, roar, talk and the staves without a window of their own: hp, weight and states of the target
void TargetWindowDraw(Obj8002F0B0 *OWNER, KouhoSelectorProc *SELECTOR) {
  s32 X;
  s32 Y;
  s32 ALPHA;

  if (SELECTOR->W.CURRENT != NULL) {
    OWNER->v0(&X, &Y, &ALPHA);
    Gfx2DStateBegin();
    Gfx2DStateTransform(PORT_HUD_LEFT(X + 0x20), Y + 0x30, (100.0f), (1.0f));
    Gfx2DStateAlpha(ALPHA);
    Gfx2DStateEnd();
    TargetWindowDrawUnit(KouhoGetUnit(SELECTOR->W.CURRENT));
    Gfx2DStateBegin();
    Gfx2DStateAlpha(0xff);
    Gfx2DStateEnd();
  }
}
#pragma pop
}
#pragma pop

#pragma push
#pragma force_active on
PORT_CTOR_ENTRY static void *const TargetSelectStaticInit__ctor = (void *)TargetSelectStaticInit;
#pragma pop
#pragma push
#pragma force_active on
// the player aims an onager. it starts on the first enemy in reach
PORT_SECTION(".data") ProcWord lbl_8028EFE0[19] = {0x00002003, (ProcWord)"E_StoneDest", 0x0000200F, (ProcWord)&StoneDestOpen, 0x00001206, 0x00001001, 0x0000100A, 0x0000200F, (ProcWord)&StoneDestUpdate, 0x0000200F, (ProcWord)&PlayerPhaseDrawCursor, 0x0000200F, (ProcWord)&StoneDestDraw, 0x0000100C, 0x00631001, 0x0000200F, (ProcWord)&TargetTileTake, 0x00001206, 0x00000000};
#pragma pop

#pragma push
#pragma force_active on
// shove and smite
PORT_SECTION(".data") void * lbl_8028F02C[13] = {(void *)0x00000000, (void *)0x00000000, (void *)&TargetSelectSlideIn, (void *)&TargetSelectOpen, (void *)&TargetSelectClose, (void *)&TargetSelectTake, (void *)&TargetSelectCancel, (void *)&TargetSelectChanged, (void *)&TargetSelectUnusedNop, (void *)&TargetSelectMoveCursor, (void *)&TargetSelectDrawCursor, (void *)&ShoveWindowDraw, (void *)&TargetSelectSound};
#pragma pop

#pragma push
#pragma force_active on
// rescue
PORT_SECTION(".data") void * lbl_8028F060[13] = {(void *)0x00000000, (void *)0x00000000, (void *)&TargetSelectSlideIn, (void *)&TargetSelectOpen, (void *)&TargetSelectClose, (void *)&TargetSelectTake, (void *)&TargetSelectCancel, (void *)&TargetSelectChanged, (void *)&TargetSelectUnusedNop, (void *)&TargetSelectMoveCursor, (void *)&TargetSelectDrawCursor, (void *)&RescueWindowDraw, (void *)&TargetSelectSound};
#pragma pop

#pragma push
#pragma force_active on
// trade
PORT_SECTION(".data") void * lbl_8028F094[13] = {(void *)0x00000000, (void *)0x00000000, (void *)&TargetSelectSlideIn, (void *)&TargetSelectOpen, (void *)&TargetSelectClose, (void *)&TargetSelectTake, (void *)&TargetSelectCancel, (void *)&TargetSelectChanged, (void *)&TargetSelectUnusedNop, (void *)&TargetSelectMoveCursor, (void *)&TargetSelectDrawCursor, (void *)&TradeWindowDraw, (void *)&TargetSelectSound};
#pragma pop

#pragma push
#pragma force_active on
// a healing staff
PORT_SECTION(".data") void * lbl_8028F0C8[13] = {(void *)0x00000000, (void *)0x00000000, (void *)&TargetSelectSlideIn, (void *)&TargetSelectOpen, (void *)&TargetSelectClose, (void *)&TargetSelectTake, (void *)&TargetSelectCancel, (void *)&TargetSelectChanged, (void *)&TargetSelectUnusedNop, (void *)&TargetSelectMoveCursor, (void *)&TargetSelectDrawCursor, (void *)&HealWindowDraw, (void *)&TargetSelectSound};
#pragma pop

#pragma push
#pragma force_active on
// give
PORT_SECTION(".data") void * lbl_8028F0FC[13] = {(void *)0x00000000, (void *)0x00000000, (void *)&TargetSelectSlideIn, (void *)&TargetSelectOpen, (void *)&TargetSelectClose, (void *)&TargetSelectTake, (void *)&TargetSelectCancel, (void *)&TargetSelectChanged, (void *)&TargetSelectUnusedNop, (void *)&TargetSelectMoveCursor, (void *)&TargetSelectDrawCursor, (void *)&GiveWindowDraw, (void *)&TargetSelectSound};
#pragma pop

#pragma push
#pragma force_active on
// take
PORT_SECTION(".data") void * lbl_8028F130[13] = {(void *)0x00000000, (void *)0x00000000, (void *)&TargetSelectSlideIn, (void *)&TargetSelectOpen, (void *)&TargetSelectClose, (void *)&TargetSelectTake, (void *)&TargetSelectCancel, (void *)&TargetSelectChanged, (void *)&TargetSelectUnusedNop, (void *)&TargetSelectMoveCursor, (void *)&TargetSelectDrawCursor, (void *)&TakeWindowDraw, (void *)&TargetSelectSound};
#pragma pop

#pragma push
#pragma force_active on
// two units, the base of the four around it
PORT_SECTION(".data") void * lbl_8028F164[13] = {(void *)0x00000000, (void *)0x00000000, (void *)&TargetSelectSlideIn, (void *)&TargetSelectOpen, (void *)&TargetSelectClose, (void *)&TargetSelectTake, (void *)&TargetSelectCancel, (void *)&TargetSelectChanged, (void *)&TargetSelectUnusedNop, (void *)&TargetSelectMoveCursor, (void *)&TargetSelectDrawCursor, (void *)&UnitPairWindowDraw, (void *)&TargetSelectSound};
#pragma pop

#pragma push
#pragma force_active on
// a status staff
PORT_SECTION(".data") void * lbl_8028F198[13] = {(void *)0x00000000, (void *)0x00000000, (void *)&TargetSelectSlideIn, (void *)&TargetSelectOpen, (void *)&TargetSelectClose, (void *)&TargetSelectTake, (void *)&TargetSelectCancel, (void *)&TargetSelectChanged, (void *)&TargetSelectUnusedNop, (void *)&TargetSelectMoveCursor, (void *)&TargetSelectDrawCursor, (void *)&StatusStaffWindowDraw, (void *)&TargetSelectSound};
#pragma pop

#pragma push
#pragma force_active on
// steal
PORT_SECTION(".data") void * lbl_8028F1CC[13] = {(void *)0x00000000, (void *)0x00000000, (void *)&TargetSelectSlideIn, (void *)&TargetSelectOpen, (void *)&TargetSelectClose, (void *)&TargetSelectTake, (void *)&TargetSelectCancel, (void *)&TargetSelectChanged, (void *)&TargetSelectUnusedNop, (void *)&TargetSelectMoveCursor, (void *)&TargetSelectDrawCursor, (void *)&StealWindowDraw, (void *)&StealSelectSound};
#pragma pop

#pragma push
#pragma force_active on
// doors and chests
PORT_SECTION(".data") void * lbl_8028F200[13] = {(void *)0x00000000, (void *)0x00000000, (void *)&TargetSelectSlideIn, (void *)&TargetSelectOpen, (void *)&TargetSelectClose, (void *)&LockSelectTake, (void *)&TargetSelectCancel, (void *)&TargetSelectChanged, (void *)&TargetSelectUnusedNop, (void *)&TargetSelectMoveCursor, (void *)&TargetSelectDrawCursor, (void *)&TargetSelectDrawNop, (void *)&TargetSelectSound};
#pragma pop

#pragma push
#pragma force_active on
// a ward staff
PORT_SECTION(".data") void * lbl_8028F234[13] = {(void *)0x00000000, (void *)0x00000000, (void *)&TargetSelectSlideIn, (void *)&TargetSelectOpen, (void *)&TargetSelectClose, (void *)&TargetSelectTake, (void *)&TargetSelectCancel, (void *)&TargetSelectChanged, (void *)&TargetSelectUnusedNop, (void *)&TargetSelectMoveCursor, (void *)&TargetSelectDrawCursor, (void *)&MShieldWindowDraw, (void *)&TargetSelectSound};
#pragma pop

#pragma push
#pragma force_active on
// a hammerne staff
PORT_SECTION(".data") void * lbl_8028F268[13] = {(void *)0x00000000, (void *)0x00000000, (void *)&TargetSelectSlideIn, (void *)&TargetSelectOpen, (void *)&TargetSelectClose, (void *)&TargetSelectTake, (void *)&TargetSelectCancel, (void *)&TargetSelectChanged, (void *)&TargetSelectUnusedNop, (void *)&TargetSelectMoveCursor, (void *)&TargetSelectDrawCursor, (void *)&HammerneWindowDraw, (void *)&HammerneSelectSound};
#pragma pop

#pragma push
#pragma force_active on
// a shooter on the map
PORT_SECTION(".data") void * lbl_8028F29C[14] = {(void *)0x00000000, (void *)0x00000000, (void *)&TargetSelectSlideIn, (void *)&AttackSelectOpen, (void *)&TargetSelectClose, (void *)&AttackSelectTake, (void *)&TargetSelectCancel, (void *)&AttackTargetChanged, (void *)&TargetSelectUnusedNop, (void *)&TargetSelectMoveCursor, (void *)&TargetSelectDrawCursor, (void *)&AttackWindowDraw, (void *)&TargetSelectSound, (void *)&ShooterTargetWeapon};
#pragma pop

#pragma push
#pragma force_active on
// vortex
PORT_SECTION(".data") void * lbl_8028F2D4[14] = {(void *)0x00000000, (void *)0x00000000, (void *)&TargetSelectSlideIn, (void *)&AttackSelectOpen, (void *)&TargetSelectClose, (void *)&AttackSelectTake, (void *)&TargetSelectCancel, (void *)&AttackTargetChanged, (void *)&TargetSelectUnusedNop, (void *)&TargetSelectMoveCursor, (void *)&TargetSelectDrawCursor, (void *)&AttackWindowDraw, (void *)&TargetSelectSound, (void *)&VortexTargetWeapon};
#pragma pop

#pragma push
#pragma force_active on
// an attack
PORT_SECTION(".data") void * lbl_8028F30C[14] = {(void *)0x00000000, (void *)0x00000000, (void *)&TargetSelectSlideIn, (void *)&AttackSelectOpen, (void *)&TargetSelectClose, (void *)&AttackSelectTake, (void *)&TargetSelectCancel, (void *)&AttackTargetChanged, (void *)&TargetSelectUnusedNop, (void *)&TargetSelectMoveCursor, (void *)&TargetSelectDrawCursor, (void *)&AttackWindowDraw, (void *)&TargetSelectSound, (void *)&AttackTargetWeapon};
#pragma pop

#pragma push
#pragma force_active on
// a warp staff
PORT_SECTION(".data") void * lbl_8028F344[13] = {(void *)0x00000000, (void *)0x00000000, (void *)&TargetSelectSlideIn, (void *)&TargetSelectOpen, (void *)&TargetSelectClose, (void *)&TargetSelectTake, (void *)&TargetSelectCancel, (void *)&TargetSelectChanged, (void *)&TargetSelectUnusedNop, (void *)&TargetSelectMoveCursor, (void *)&TargetSelectDrawCursor, (void *)&TargetWindowDraw, (void *)&WarpSelectSound};
#pragma pop

#pragma push
#pragma force_active on
// one unit
PORT_SECTION(".data") void * lbl_8028F378[14] = {(void *)0x00000000, (void *)0x00000000, (void *)&TargetSelectSlideIn, (void *)&TargetSelectOpen, (void *)&TargetSelectClose, (void *)&TargetSelectTake, (void *)&TargetSelectCancel, (void *)&TargetSelectChanged, (void *)&TargetSelectUnusedNop, (void *)&TargetSelectMoveCursor, (void *)&TargetSelectDrawCursor, (void *)&TargetWindowDraw, (void *)&TargetSelectSound, (void *)0x00000000};
#pragma pop
