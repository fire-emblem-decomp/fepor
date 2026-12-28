#include "m2c/m2c_prelude.h"
#include "game/system/game_settings.h"
#pragma push
#pragma cplusplus on
#include "game/debug/sound_test_items.h"
#pragma pop
#include "game/proto/menu.h"
#include "game/debug/debug_settings.h"
#include "game/native_vtbl.h"
#include "game/proto/debug_functions.h"
#include "game/proto/menu_base_slots.h"
#include "game/system/proc_record.h"
#include "game/menu/menu_item_work.h"
#include "game/menu/menu_vtables.h"
#include "game/debug/menu_holder_work.h"
#include "game/event/rect_record.h"
#include "game/sound/sound_entry.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/sound_test.h"
#include "game/proto/rect.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/ident_base.h"
#include "game/proto/arena.h"
#include "game/proto/sound_manager.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/debug/debug_show_flags.h"
#include "game/system/pad_record.h"
#include "game/text/text_colors.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
// the numbers of this file, each named by its value
static const u32 lbl_80378B50__raw = 0x00000000;
#define K_0 (*(const f32 *)&lbl_80378B50__raw)
static const u32 lbl_80378B54__raw = 0x3F800000;
#define K_1 (*(const f32 *)&lbl_80378B54__raw)
static const u32 lbl_80378B58__raw = 0x40000000;
#define K_2 (*(const f32 *)&lbl_80378B58__raw)
static const u32 lbl_80378B5C__raw = 0x3F400000;
#define K_0_75 (*(const f32 *)&lbl_80378B5C__raw)
static void tu_pool_strings(const char **P) {
  P[0] = "E_MenuHolder";
  P[1] = "RID_\220i\214R";
  P[2] = "RID_\203S\203\213\203h\203A\202\314\227\263\227\330\221\260";
  P[3] = "#P038#OMove Cursor\201@\201@#P027Confirm&Play\201@\201@#P02BDetail Settings";
  P[4] = "sound/gcfesnd.bin";
  P[5] = "DefaultMenu";
  P[6] = "SFX_SYS_CANCEL1";
  P[7] = "SFX_SYS_MISS1";
  P[8] = "SFX_SYS_SELECT1";
  P[9] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
  P[10] = "End";
  P[11] = "N/A";
  P[12] = "DefaultMenuItem";
  P[13] = "\203w\203\213\203v\203f\203t\203H\203\213\203g\217\356\225\361";
  P[14] = "Stop All";
  P[15] = "Ambient Sounds";
  P[16] = "Sound Effects";
  P[17] = "BGM";
  P[18] = "\201\251 %2d/%2d\203y\201[\203W \201\250";
  P[19] = "Distance";
  P[20] = "%+6d\012";
  P[21] = "Pitch";
  P[22] = "Delay";
  P[23] = "Reverb";
  P[24] = "Pan";
  P[25] = "Volume";
}
extern ProcWord lbl_8029C910[];
extern void * lbl_8029C97C[];
extern void * lbl_8029CA04[];
extern void * lbl_8029CA50[];
extern void * lbl_8029CA9C[];
extern void * lbl_8029CAE8[];
extern void * lbl_8029CB34[];
extern void * lbl_8029CB80[];
extern void * lbl_8029CC08[];
extern void * lbl_8029CC54[];
extern void * lbl_8029CCEC[];
extern void * lbl_8029CD4C[];
extern void * lbl_8029CDAC[];
extern void * lbl_8029CE0C[];
extern void * lbl_8029CE6C[];
extern void * lbl_8029CECC[];
extern void * lbl_8029CF8C[];
static void tu_pool_lbl_80280600(const char **P) {
  P[0] = "E_MenuHolder";
  P[1] = "RID_\220i\214R";
  P[2] = "RID_\203S\203\213\203h\203A\202\314\227\263\227\330\221\260";
  P[3] = "#P038#OMove Cursor\201@\201@#P027Confirm&Play\201@\201@#P02BDetail Settings";
  P[4] = "sound/gcfesnd.bin";
  P[5] = "DefaultMenu";
  P[6] = "SFX_SYS_CANCEL1";
  P[7] = "SFX_SYS_MISS1";
  P[8] = "SFX_SYS_SELECT1";
  P[9] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
  P[10] = "End";
  P[11] = "N/A";
  P[12] = "DefaultMenuItem";
  P[13] = "\203w\203\213\203v\203f\203t\203H\203\213\203g\217\356\225\361";
  P[14] = "Stop All";
  P[15] = "Ambient Sounds";
  P[16] = "Sound Effects";
  P[17] = "BGM";
  P[18] = "\201\251 %2d/%2d\203y\201[\203W \201\250";
  P[19] = "Distance";
  P[20] = "%+6d\012";
  P[21] = "Pitch";
  P[22] = "Delay";
  P[23] = "Reverb";
  P[24] = "Pan";
  P[25] = "Volume";
}

// how many names one page of the list has
#define SOUNDS_PER_PAGE 24
#define SOUNDS_MOST 0x600

/* tu file SoundTestOpen */
#pragma push
PORT_C_BEGIN
// where each list was left, the page and the row: the music first, then the effects
extern u8 lbl_80375DB9;
extern u8 lbl_80375DBA;
extern u8 lbl_80375DBB;
extern u8 lbl_80375DBC;
PORT_C_END

#pragma force_active on
// opens the sound test
void SoundTestOpen(void *PARENT) {
  lbl_80375DBA = 0;
  lbl_80375DB9 = 0;
  lbl_80375DBC = 0;
  lbl_80375DBB = 0;
  SoundStopAll(0);
  ProcStartBlocking(lbl_8029C910, (Proc802B0BB8 *)PARENT);
}
#pragma pop

/* tu file SoundTestClose */
#pragma push
PORT_C_BEGIN
// the names in the list
extern u32 *lbl_80375DB0;
PORT_C_END

#pragma force_active on
// closes it
void SoundTestClose(sptr PROCESS) {
    RectKill(0);
    ProcSetOnTick((Proc802B0BB8 *)PROCESS, 0);
    ArenaFreeTagged((void *)lbl_80375DB0);
    lbl_80375DB0 = 0;
    SoundMapMusicOn();
}
#pragma pop

/* tu file SoundTestShow */
#pragma push
#ifdef __MWERKS__
PORT_C_BEGIN
extern u8 lbl_80375E10[8];
PORT_C_END

void MapViewHold(void);
#else
PORT_C_BEGIN
void MapViewHold(sptr ARG0);
PORT_C_END
#endif

static inline void hide(T_80109490 *RECT) {
  RECT->W.ALPHA = 0;
}

#pragma force_active on
// puts up its two backgrounds, the second one still invisible, and opens the menu
void SoundTestShow(MenuHolderProc *PROCESS) {
  RectOpen((sptr)("RID_\220i\214R"), PROCESS);
  hide((T_80109490 *)RectOpen((sptr)("RID_\203S\203\213\203h\203A\202\314\227\263\227\330\221\260"), PROCESS));
#ifdef __MWERKS__
  MapViewHold();
#else
  MapViewHold(0);
#endif
  DEBUG_SHOW_SOUNDS = 1;
  DEBUG_SHOW_PROCESSES = 0;
  DEBUG_SHOW_TIMES = 0;
  MenuOpen(&lbl_80375E10, PROC_OF(PROCESS), 0);
  SoundMapMusicOff();
  PROCESS->W.TICKS = 0;
}
#pragma pop

/* tu file SoundTestDraw */
/* tu file SoundTestInit */
/* tu file SoundTestMenuCancel */
/* tu file SoundTestMenuX */
/* tu file SoundTestMenuY */
/* tu file SoundTestEndLabel */
/* tu file SoundTestStopAllLabel */
/* tu file SoundTestStopAll */
/* tu file SoundTestAmbientLabel */
/* tu file SoundTestAmbientState */
/* tu file SoundTestAmbientPick */
/* tu file SoundTestEffectsLabel */
/* tu file SoundTestListEffects */
/* tu file SoundTestMusicLabel */
/* tu file SoundTestListMusic */
/* tu file SoundTestListX */
/* tu file SoundTestListY */
/* tu file SoundTestListWidth */
/* tu file SoundTestListCancel */
/* tu file SoundTestListNoHelp */
/* tu file SoundTestSoundLabel */
/* tu file SoundTestSoundPick */
/* tu file SoundTestSoundOpenSettings */
/* tu file SoundTestSoundDraw */
/* tu file SoundTestPageAdjust */
/* tu file SoundTestSoundState */
/* tu file SoundTestPageLabel */
/* tu file SoundTestPagePick */
/* tu file SoundTestDistanceStep */
/* tu file SoundTestDistanceMin */
/* tu file SoundTestDistanceMax */
/* tu file SoundTestDistanceLabel */
/* tu file SoundTestGetDistance */
/* tu file SoundTestSetDistance */
/* tu file SoundTestSettingState */
/* tu file SoundTestSettingPick */
/* tu file SoundTestSettingDraw */
#pragma push
/* tu file SoundTestDraw */
#pragma push
PORT_C_BEGIN
void TextQueue(s16 X, s16 Y, s32 COLOR, const char *FORMAT, ...);
PORT_C_END

#pragma force_active on
// draws the line about the buttons. the backgrounds change over every 3,600 ticks
void SoundTestDraw(MenuHolderProc *PROCESS) {
  Gfx2DStateBegin();
  Gfx2DStateTransform(K_0, K_0, K_0, K_1);
  Gfx2DStateTexture(0, 0x13);
  Gfx2DStateEnd();
  TextQueue(0x20, 0x1A4, TEXT_WHITE, "#P038#OMove Cursor\201@\201@#P027Confirm&Play\201@\201@#P02BDetail Settings");
  PROCESS->W.TICKS++;
  if (PROCESS->W.TICKS == 60 * 60) {
    RectFadeOut((u8 *)RectFind("RID_\220i\214R"), 0xFF);
    RectFadeIn((u8 *)RectFind("RID_\203S\203\213\203h\203A\202\314\227\263\227\330\221\260"), 0xFF);
  }
  if (PROCESS->W.TICKS == 120 * 60) {
    RectFadeIn((u8 *)RectFind("RID_\220i\214R"), 0xFF);
    RectFadeOut((u8 *)RectFind("RID_\203S\203\213\203h\203A\202\314\227\263\227\330\221\260"), 0xFF);
    PROCESS->W.TICKS = 0;
  }
}
#pragma pop

/* tu file SoundTestInit */
#pragma push
#pragma use_lmw_stmw on

#include "game/debug/sound_test_menus.h"

#ifdef __MWERKS__
PORT_C_BEGIN
extern void *lbl_80375DC8;
extern void *lbl_80375DCC;
extern void *lbl_80375DD0;
extern void *lbl_80375DD4;
extern void *lbl_80375DD8;
extern void *lbl_80375DDC;
extern void *lbl_80375DE0;
extern void *lbl_80375DEC;
extern void *lbl_80375DF0;
extern void *lbl_80375DFC;
extern void *lbl_80375E00;
extern void *lbl_80375E04;
extern void *lbl_80375E08;
extern void *lbl_80375E0C;
PORT_C_END

// the settings of one sound: its name, volume, pan, reverb, delay, pitch and distance
static void *lbl_8029C870[8] = {
  &lbl_80375DC8, &lbl_80375DCC, &lbl_80375DD0, &lbl_80375DD4,
  &lbl_80375DD8, &lbl_80375DDC, &lbl_80375DE0, 0,
};
// a page of the list with the row that changes the page
static void *lbl_8029C890[26] = {
  &lbl_80375DF0, &lbl_80375DF0, &lbl_80375DF0, &lbl_80375DF0, &lbl_80375DF0, &lbl_80375DF0, &lbl_80375DF0, &lbl_80375DF0, &lbl_80375DF0, &lbl_80375DF0, &lbl_80375DF0, &lbl_80375DF0, &lbl_80375DF0, &lbl_80375DF0, &lbl_80375DF0, &lbl_80375DF0, &lbl_80375DF0, &lbl_80375DF0, &lbl_80375DF0, &lbl_80375DF0, &lbl_80375DF0, &lbl_80375DF0, &lbl_80375DF0, &lbl_80375DF0,
  &lbl_80375DEC, 0,
};
// music, effects, ambient sounds, stop all and end
static void *lbl_8029C8F8[6] = {
  &lbl_80375DFC, &lbl_80375E00, &lbl_80375E04, &lbl_80375E08, &lbl_80375E0C, 0,
};

static inline void make_base(Obj80375DE4 *MENU) { MENU->x4 = MENU_VTABLE8028E500(__vt__9V8028E500); }
static inline void make_menu(Obj80375DE4 *MENU, void *ITEMS) { make_base(MENU); MENU->x0 = ITEMS; }
#endif

#pragma force_active on
// makes the three menus and their items
PORT_C_ENTRY void SoundTestInit(void) {
#ifdef __MWERKS__
  lbl_80375DC8 = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029CF8C));
  lbl_80375DCC = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029CECC));
  lbl_80375DD0 = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029CE6C));
  lbl_80375DD4 = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029CE0C));
  lbl_80375DD8 = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029CDAC));
  lbl_80375DDC = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029CD4C));
  lbl_80375DE0 = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029CCEC));
  make_menu(&lbl_80375DE4, lbl_8029C870);
  lbl_80375DEC = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029CC54));
  lbl_80375DF0 = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029CC08));
  make_menu(&lbl_80375DF4, lbl_8029C890);
  lbl_80375DF4.x4 = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029CB80));
  lbl_80375DFC = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029CB34));
  lbl_80375E00 = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029CAE8));
  lbl_80375E04 = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029CA9C));
  lbl_80375E08 = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029CA50));
  lbl_80375E0C = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029CA04));
  make_menu(&(*(Obj80375DE4 (*))&lbl_80375E10), lbl_8029C8F8);
  (*(Obj80375DE4 (*))&lbl_80375E10).x4 = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029C97C));
#else
  port_init_sound_menus();
#endif
}
#pragma pop

/* tu file SoundTestMenuCancel */
#pragma push
#pragma force_active on
// b does not close the first menu, only its last row does
s32 SoundTestMenuCancel(void) {
    return MENU_SOUND_MISS;
}
#pragma pop

/* tu file SoundTestMenuX */
#pragma push
#pragma force_active on
// where the first menu stands
s32 SoundTestMenuX(void) {
    return 0x10;
}
#pragma pop

/* tu file SoundTestMenuY */
#pragma push
#pragma force_active on
s32 SoundTestMenuY(void) {
    return 0x10;
}
#pragma pop

/* tu file SoundTestEndLabel */
#pragma push
#pragma force_active on
u8 *SoundTestEndLabel(void) {
  return (u8 *)"End";
}
#pragma pop

/* tu file SoundTestStopAllLabel */
#pragma push
#pragma force_active on
u8 *SoundTestStopAllLabel(void) {
  return (u8 *)"Stop All";
}
#pragma pop

/* tu file SoundTestStopAll */
#pragma push
#pragma cplusplus on

#include "game/sound/sound_slots.h"

static inline bool plays(Slot80339F08 *CHANNEL) {
    bool PLAYS = false;
    if ((CHANNEL->FLAGS & 1) && CHANNEL->is_active()) {
        PLAYS = true;
    }
    return PLAYS;
}

static inline Slot80339F08 *music_channel(u8 INDEX) { return &BGM_SLOTS[INDEX]; }
static inline Slot80339F08 *effect_channel(u8 INDEX) { return &SFX_SLOTS[INDEX]; }
#pragma force_active on
// stops everything that plays
extern "C" s32 SoundTestStopAll(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (plays(music_channel(i))) {
            music_channel(i)->stop();
        }
    }
    for (i = 0; i < 28; i++) {
        if (plays(effect_channel(i))) {
            effect_channel(i)->stop();
        }
    }
    return 0;
}
#pragma pop

/* tu file SoundTestAmbientLabel */
#pragma push
#pragma force_active on
u8 *SoundTestAmbientLabel(void) {
  return (u8 *)"Ambient Sounds";
}
#pragma pop

/* tu file SoundTestAmbientState */
#pragma push
#pragma force_active on
// the ambient sounds can't be picked
s32 SoundTestAmbientState(void) {
    return MENU_ITEM_GREY;
}
#pragma pop

/* tu file SoundTestAmbientPick */
#pragma push
#pragma force_active on
s32 SoundTestAmbientPick(void) {
    return 0;
}
#pragma pop

/* tu file SoundTestEffectsLabel */
#pragma push
#pragma force_active on
u8 *SoundTestEffectsLabel(void) {
  return (u8 *)"Sound Effects";
}
#pragma pop

/* tu file SoundTestListEffects */
#pragma push
PORT_C_BEGIN
extern s32 lbl_80375DB4;  // how many names there are
extern s8 lbl_80375DB8;   // 0 for music, 1 for effects
extern s8 lbl_80375DBD;   // the page
extern s8 lbl_80375DBE;   // how many pages
PORT_C_END

static inline SoundHead *next(SoundHead *SOUND) {
  if (SOUND->SIZE == 0) return NULL;
  return (SoundHead *)((u8 *)SOUND + SOUND->SIZE);
}

#pragma force_active on
// opens the list of the effects
s32 SoundTestListEffects(struct Item8029CAE8 *ITEM, Proc802B0BB8 *MENU) {
  int i;
  SoundHead *SOUND;
  u8 PAGE;

  lbl_80375DB8 = 1;
  ArenaFreeTagged(lbl_80375DB0);
  lbl_80375DB0 = NULL;
  lbl_80375DB0 = (u32 *)ArenaAllocPlain(SOUNDS_MOST * sizeof(u32));
  for (i = 0; i < SOUNDS_MOST; i++) {
    lbl_80375DB0[i] = 0;
  }
  lbl_80375DB4 = 0;
  SOUND = (SoundHead *)ModuleLoad("sound/gcfesnd.bin");
  while (next(SOUND) != NULL) {
    if (lbl_80375DB8 == 0) {
      if (SOUND->FLAGS & SOUND_IS_MUSIC) goto add;
    } else if (!(SOUND->FLAGS & SOUND_IS_MUSIC)) {
    add:
      lbl_80375DB0[lbl_80375DB4++] = (u32)(uptr)PORT_BWORD(SOUND->NAME);
    }
    SOUND = next(SOUND);
  }
  PAGE = lbl_80375DBA;
  if (lbl_80375DB8 == 0) {
    PAGE = lbl_80375DB9;
  }
  lbl_80375DBD = PAGE;
  lbl_80375DBE = (lbl_80375DB4 + SOUNDS_PER_PAGE - 1) / SOUNDS_PER_PAGE;
  MenuOpen(&lbl_80375DF4, MENU, 0);
  return 0;
}
#pragma pop

/* tu file SoundTestMusicLabel */
#pragma push
#pragma force_active on
u8 *SoundTestMusicLabel(void) {
  return (u8 *)"BGM";
}
#pragma pop

/* tu file SoundTestListMusic */
#pragma push
#pragma force_active on
// opens the list of the music, the sounds that are streamed from the disc
s32 SoundTestListMusic(struct Item8029CB34 *ITEM, Proc802B0BB8 *MENU) {
  int i;
  SoundHead *SOUND;
  u8 PAGE;

  lbl_80375DB8 = 0;
  ArenaFreeTagged(lbl_80375DB0);
  lbl_80375DB0 = NULL;
  lbl_80375DB0 = (u32 *)ArenaAllocPlain(SOUNDS_MOST * sizeof(u32));
  for (i = 0; i < SOUNDS_MOST; i++) {
    lbl_80375DB0[i] = 0;
  }
  lbl_80375DB4 = 0;
  SOUND = (SoundHead *)ModuleLoad("sound/gcfesnd.bin");
  while (next(SOUND) != NULL) {
    if (lbl_80375DB8 == 0) {
      if (SOUND->FLAGS & SOUND_IS_MUSIC) goto add;
    } else if (!(SOUND->FLAGS & SOUND_IS_MUSIC)) {
    add:
      lbl_80375DB0[lbl_80375DB4++] = (u32)(uptr)PORT_BWORD(SOUND->NAME);
    }
    SOUND = next(SOUND);
  }
  PAGE = lbl_80375DBA;
  if (lbl_80375DB8 == 0) {
    PAGE = lbl_80375DB9;
  }
  lbl_80375DBD = PAGE;
  lbl_80375DBE = (lbl_80375DB4 + SOUNDS_PER_PAGE - 1) / SOUNDS_PER_PAGE;
  MenuOpen(&lbl_80375DF4, MENU, 0);
  return 0;
}
#pragma pop

/* tu file SoundTestListX */
#pragma push
#pragma force_active on
// where the list stands and how wide it is
s32 SoundTestListX(void) {
    return 0x40;
}
#pragma pop

/* tu file SoundTestListY */
#pragma push
#pragma force_active on
s32 SoundTestListY(void) {
    return 0x10;
}
#pragma pop

/* tu file SoundTestListWidth */
#pragma push
#pragma force_active on
s32 SoundTestListWidth(void) {
    return 0x130;
}
#pragma pop

/* tu file SoundTestListCancel */
#pragma push
#pragma force_active on
// b closes the list, which opens at the same place the next time
s32 SoundTestListCancel(struct Menu8029CB80 *LIST, void *MENU, MenuItemProc *ITEM) {
    if ((s8) lbl_80375DB8 == 0) {
        lbl_80375DB9 = lbl_80375DBD;
        lbl_80375DBB = ITEM->W.SOURCE_INDEX;
    } else {
        lbl_80375DBA = lbl_80375DBD;
        lbl_80375DBC = ITEM->W.SOURCE_INDEX;
    }
    return MENU_CLOSE | MENU_SOUND_CANCEL;
}
#pragma pop

/* tu file SoundTestListNoHelp */
#pragma push
#pragma force_active on
s32 SoundTestListNoHelp(void) {
    return 0;
}
#pragma pop

/* tu file SoundTestSoundLabel */
#pragma push
#pragma force_active on
// a row shows the name of its sound
uptr SoundTestSoundLabel(struct Item8029CC08 *ROW, MenuItemProc *ITEM) {
  return PORT_GWORD(lbl_80375DB0[ITEM->W.SOURCE_INDEX + lbl_80375DBD * SOUNDS_PER_PAGE]);
}
#pragma pop

/* tu file SoundTestSoundPick */
#pragma push
#pragma force_active on
// a plays the sound. music that plays already goes on
s32 SoundTestSoundPick(struct Item8029CC08 *ROW, void *MENU, MenuItemProc *ITEM) {
  s32 INDEX = ITEM->W.SOURCE_INDEX + lbl_80375DBD * SOUNDS_PER_PAGE;
  void *NAME;
  if (INDEX >= lbl_80375DB4) return 0;
  NAME = PORT_GADDR(char *, lbl_80375DB0[INDEX]);
  if (!(((SndOpt80375DC4 *)IdentFind2((const char *)NAME))->FLAGS & SOUND_IS_MUSIC) || SFXFind((char *)NAME) < 0) {
    SFXPlay((char *)NAME, 100);
  }
  return 0;
}
#pragma pop

/* tu file SoundTestSoundOpenSettings */
#pragma push
#pragma cplusplus on

extern "C" {
extern s32 lbl_80375DC0;
}
#include "game/sound/sound_entry.h"

#pragma force_active on
extern "C" {
// x plays it and opens its settings
s32 SoundTestSoundOpenSettings(Item8028E4B4 *ROW, MenuProc *MENU, MenuItemProc *ITEM) {
  s32 INDEX = ITEM->W.SOURCE_INDEX + ((s8)lbl_80375DBD) * SOUNDS_PER_PAGE;
  lbl_80375DC0 = INDEX;
  if (INDEX >= ((s32)lbl_80375DB4)) {
    return 0;
  }
  lbl_80375DC4 = (SndOpt80375DC4 *)IdentFind2(PORT_GADDR(char *, lbl_80375DB0[INDEX]));
  ROW->v9(MENU, ITEM);
  MenuOpen(&lbl_80375DE4, PROC_OF(MENU), 0);
  return 0;
}
#pragma force_active off
}
#pragma pop

/* tu file SoundTestSoundDraw */
#pragma push
#pragma cplusplus on

#pragma force_active on
extern "C" {
// draws a row, the selected one with yellow in it. a sound with flag 8 is grey
void SoundTestSoundDraw(struct Item8029CC08 *ROW, MenuProc *MENU, MenuItemProc *ITEM) {
    s32 INDEX = ITEM->W.SOURCE_INDEX;
    INDEX += ((s8)lbl_80375DBD) * SOUNDS_PER_PAGE;

    if (INDEX < ((s32)lbl_80375DB4)) {
        if (((SndOpt80375DC4 *)IdentFind2(PORT_GADDR(char *, lbl_80375DB0[INDEX])))->FLAGS & 8) {
            ITEM->W.STATE = MENU_ITEM_GREY;
        } else {
            ITEM->W.STATE = MENU_ITEM_NORMAL;
        }
    }
    Gfx2DStateBegin();
    Gfx2DStateTransform(MENU->W.X, MENU->W.Y, ((Menu8028E500 *)MENU->W.MENU)->v25() - K_2, (*(const f32 (*))&(*(const f32 (*))&K_1)));
    Gfx2DStateTexture((Gfx2DWords8 *)NULL, 0x13);
    Gfx2DStateEnd();
    Gfx2DBeginDraw(5);
    Gfx2DSetTextPosition(ITEM->W.X, ITEM->W.Y);
    Gfx2DSetText(((Item8028E4B4 *)ITEM->W.HANDLER)->v4(ITEM));
    Gfx2DSetScale(K_0_75);
    if (ITEM->W.SELECTED) {
        Gfx2DSetTopColor(0xFF, 0xFF, 0, 0xFF);
    }
    if (ITEM->W.STATE == MENU_ITEM_GREY) {
        Gfx2DSetTopColor(0, 0, 0, 0xFF);
    }
    Gfx2DEndDraw();
}
#pragma force_active off
}
#pragma pop

/* tu file SoundTestPageAdjust */
#pragma push
#pragma force_active on
// left and right turn the page
s32 SoundTestPageAdjust(void) {
  if (PLAYER_PAD->rep & PAD_ANY_LEFT) {
    lbl_80375DBD = (lbl_80375DBD + lbl_80375DBE - 1) % lbl_80375DBE;
  }
  if (PLAYER_PAD->rep & PAD_ANY_RIGHT) {
    lbl_80375DBD = (lbl_80375DBD + 1) % lbl_80375DBE;
  }
  return 0;
}
#pragma pop

/* tu file SoundTestSoundState */
#pragma push
#pragma force_active on
// the cursor starts on the row the list was left on
s32 SoundTestSoundState(struct Item8028E4B4 *ROW, void *SELF, u8 INDEX) {
  if (lbl_80375DB8 == 0) {
    if (INDEX == ((s8)lbl_80375DBB)) {
      return MENU_ITEM_FIRST;
    }
  } else if (INDEX == ((s8)lbl_80375DBC)) {
    return MENU_ITEM_FIRST;
  }
  return MENU_ITEM_NORMAL;
}
#pragma pop

/* tu file SoundTestPageLabel */
#pragma push
PORT_C_BEGIN
extern char lbl_8033A6E8[];
PORT_C_END
#ifdef PORT_GAME_SDK
int sprintf(char *, const char *, ...);
#endif

#pragma force_active on
// the row for the pages: the number of this one and of the last
char *SoundTestPageLabel(void) {
  sprintf(lbl_8033A6E8, "\201\251 %2d/%2d\203y\201[\203W \201\250", lbl_80375DBD + 1, lbl_80375DBE);
  return lbl_8033A6E8;
}
#pragma pop

/* tu file SoundTestPagePick */
#pragma push
#pragma force_active on
s32 SoundTestPagePick(void) {
    return 0;
}
#pragma pop

/* tu file SoundTestDistanceStep */
#pragma push
#pragma force_active on
// the distance goes from 0 to 65535 in steps of 512
s32 SoundTestDistanceStep(void) {
    return 0x200;
}
#pragma pop

/* tu file SoundTestDistanceMin */
#pragma push
#pragma force_active on
s32 SoundTestDistanceMin(void) {
    return 0;
}
#pragma pop

/* tu file SoundTestDistanceMax */
#pragma push
#pragma force_active on
s32 SoundTestDistanceMax(void) {
    return 0xFFFF;
}
#pragma pop

/* tu file SoundTestDistanceLabel */
#pragma push
#pragma force_active on
u8 *SoundTestDistanceLabel(void) {
  return (u8 *)"Distance";
}
#pragma pop

/* tu file SoundTestGetDistance */
#pragma push
#pragma force_active on
u16 SoundTestGetDistance(void) {
    return PORT_RD16(u16, lbl_80375DC4->DISTANCE);
}
#pragma pop

/* tu file SoundTestSetDistance */
#pragma push
#pragma force_active on
void SoundTestSetDistance(struct Item8029CCEC *SETTING, s16 VALUE) {
  PORT_WR16(u16, lbl_80375DC4->DISTANCE, (u16)VALUE);
}
#pragma pop

/* tu file SoundTestSettingState */
#pragma push
#pragma force_active on
// music has no more settings than volume and pan
s32 SoundTestSettingState(void) {
    if (lbl_80375DC4->FLAGS & SOUND_IS_MUSIC) {
        return MENU_ITEM_HIDDEN;
    }
    return MENU_ITEM_FIRST;
}
#pragma pop

/* tu file SoundTestSettingPick */
#pragma push
#pragma force_active on
// a on a setting plays the sound with it
s32 SoundTestSettingPick(void) {
    sptr NAME = (sptr)PORT_BPTR(char, lbl_80375DC4->NAME);
    if (!(((SndOpt80375DC4 *)IdentFind2((const char *)NAME))->FLAGS & SOUND_IS_MUSIC) || (SFXFind((char *)NAME) < 0)) {
        SFXPlay((char *)NAME, 0x64);
    }
    return 0;
}
#pragma pop

/* tu file SoundTestSettingDraw */
#pragma push
#pragma cplusplus on
extern "C" {
#include "game/menu/item_menu_functions.h"
}

#pragma force_active on
extern "C" {
// draws a setting with its value beside it
void SoundTestSettingDraw(Item8029CCEC *SETTING, MenuProc *MENU, MenuItemProc *ITEM) {
  char TEXT[8];

  Gfx2DStateBegin();
  Gfx2DStateTransform(MENU->W.X, MENU->W.Y, ((Menu8028E500 *)MENU->W.MENU)->v25() - K_2, (*(const f32 (*))&(*(const f32 (*))&K_1)));
  Gfx2DStateTexture((Gfx2DWords8 *)NULL, 0x13);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(5);
  Gfx2DSetTextPosition(ITEM->W.X, ITEM->W.Y);
  Gfx2DSetText(((Item8028E4B4 *)ITEM->W.HANDLER)->v4(ITEM));
  Gfx2DSetScale(K_0_75);
  if (ITEM->W.SELECTED) {
    Gfx2DSetTopColor(0xFF, 0xFF, 0, 0xFF);
  }
  if (ITEM->W.STATE == MENU_ITEM_GREY) {
    Gfx2DSetTopColor(0, 0, 0, 0xFF);
  }
  Gfx2DEndDraw();
  sprintf(TEXT, "%+6d\012", SETTING->get());
  Gfx2DBeginDraw(5);
  Gfx2DSetTextPosition(ITEM->W.X + 0x60, ITEM->W.Y);
  Gfx2DSetText(TEXT);
  Gfx2DSetScale(K_0_75);
  if (ITEM->W.SELECTED) {
    Gfx2DSetTopColor(0xFF, 0xFF, 0, 0xFF);
  }
  if (ITEM->W.STATE == MENU_ITEM_GREY) {
    Gfx2DSetTopColor(0, 0, 0, 0xFF);
  }
  Gfx2DEndDraw();
}
#pragma force_active off
}
#pragma pop

#pragma force_active on
PORT_CTOR_ENTRY static void *const SoundTestInit__ctor = (void *)SoundTestInit;
#pragma pop

/* tu file SoundTestSettingAdjust */
#pragma push
#pragma cplusplus on
extern "C" {
#pragma push
#pragma force_active on
// left and right change a setting. music that plays takes the new volume and pan at once
s32 SoundTestSettingAdjust(Item8029CCEC *SETTING) {
  s32 VALUE;
  s8 CHANNEL_INDEX;
  Slot80339F08 *CHANNEL;

  VALUE = SETTING->get();
  if (PLAYER_PAD->rep & PAD_ANY_LEFT) {
    VALUE -= SETTING->step();
  }
  if (PLAYER_PAD->rep & PAD_ANY_RIGHT) {
    VALUE += SETTING->step();
  }
  if (VALUE < SETTING->min()) {
    VALUE = SETTING->min();
  }
  if (VALUE > SETTING->max()) {
    VALUE = SETTING->max();
  }
  SETTING->set(VALUE);
  if (lbl_80375DC4->FLAGS & SOUND_IS_MUSIC) {
    CHANNEL_INDEX = SFXFind(PORT_BPTR(char, lbl_80375DC4->NAME));
    if (CHANNEL_INDEX >= 0) {
      CHANNEL = &SFX_SLOTS[(u8)CHANNEL_INDEX];
      CHANNEL->set_volume(lbl_80375DC4->VOLUME);
      CHANNEL->set_pan(lbl_80375DC4->PAN);
    }
  }
  return 0;
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file SoundTestSettingMax */
#pragma push
#pragma force_active on
// the highest volume, pan and reverb
s32 SoundTestSettingMax(void) {
    return 0x7F;
}
#pragma pop

/* tu file SoundTestSettingMin */
#pragma push
#pragma force_active on
// the lowest volume, pan, reverb and delay
s32 SoundTestSettingMin(void) {
    return 0;
}
#pragma pop

/* tu file SoundTestSettingStep */
#pragma push
#pragma force_active on
// the step of these and of the delay
s32 SoundTestSettingStep(void) {
    return 3;
}
#pragma pop

/* tu file SoundTestPitchStep */
#pragma push
#pragma force_active on
// the pitch goes from -8192 to 8191 in steps of 512
s32 SoundTestPitchStep(void) {
    return 0x200;
}
#pragma pop

/* tu file SoundTestPitchMin */
#pragma push
#pragma force_active on
s32 SoundTestPitchMin(void) {
    return -0x2000;
}
#pragma pop

/* tu file SoundTestPitchMax */
#pragma push
#pragma force_active on
s32 SoundTestPitchMax(void) {
    return 0x1FFF;
}
#pragma pop

/* tu file SoundTestPitchLabel */
#pragma push
#pragma force_active on
u8 *SoundTestPitchLabel(void) {
  return (u8 *)"Pitch";
}
#pragma pop

/* tu file SoundTestGetPitch */
#pragma push
#pragma force_active on
s16 SoundTestGetPitch(void) {
    return PORT_RD16(s16, lbl_80375DC4->PITCH);
}
#pragma pop

/* tu file SoundTestSetPitch */
#pragma push
#pragma force_active on
void SoundTestSetPitch(struct Item8029CD4C *SETTING, s16 VALUE) {
  PORT_WR16(s16, lbl_80375DC4->PITCH, VALUE);
}
#pragma pop

/* tu file SoundTestDelayMax */
#pragma push
#pragma force_active on
// the longest delay
s32 SoundTestDelayMax(void) {
    return 0xFF;
}
#pragma pop

/* tu file SoundTestDelayLabel */
#pragma push
#pragma force_active on
char *SoundTestDelayLabel(void) {
  return "Delay";
}
#pragma pop

/* tu file SoundTestGetDelay */
#pragma push
#pragma force_active on
u8 SoundTestGetDelay(void) {
    return lbl_80375DC4->DELAY;
}
#pragma pop

/* tu file SoundTestSetDelay */
#pragma push
#pragma force_active on
void SoundTestSetDelay(struct Item8029CDAC *SETTING, u8 VALUE) {
  lbl_80375DC4->DELAY = VALUE;
}
#pragma pop

/* tu file SoundTestReverbLabel */
#pragma push
#pragma force_active on
char *SoundTestReverbLabel(void) {
  return "Reverb";
}
#pragma pop

/* tu file SoundTestGetReverb */
#pragma push
#pragma force_active on
u8 SoundTestGetReverb(void) {
    return lbl_80375DC4->REVERB;
}
#pragma pop

/* tu file SoundTestSetReverb */
#pragma push
#pragma force_active on
void SoundTestSetReverb(struct Item8029CE0C *SETTING, u8 VALUE) {
  lbl_80375DC4->REVERB = VALUE;
}
#pragma pop

/* tu file SoundTestPanLabel */
#pragma push
#pragma force_active on
char *SoundTestPanLabel(void) {
  return "Pan";
}
#pragma pop

/* tu file SoundTestGetPan */
#pragma push
#pragma force_active on
u8 SoundTestGetPan(void) {
    return lbl_80375DC4->PAN;
}
#pragma pop

/* tu file SoundTestSetPan */
#pragma push
#pragma force_active on
void SoundTestSetPan(struct Item8029CE6C *SETTING, u8 VALUE) {
  lbl_80375DC4->PAN = VALUE;
}
#pragma pop

/* tu file SoundTestPanState */
#pragma push
#pragma force_active on
// the pan is there for music too
s32 SoundTestPanState(void) {
    return 0;
}
#pragma pop

/* tu file SoundTestVolumeLabel */
#pragma push
#pragma force_active on
char *SoundTestVolumeLabel(void) {
  return "Volume";
}
#pragma pop
PORT_C_BEGIN
extern char MapViewRelease[];
PORT_C_END
#pragma push
#pragma force_active on
PORT_SECTION(".data") ProcWord lbl_8029C910[27] = {0x00002003, (ProcWord)"E_MenuHolder", 0x00032102, 0x0000010A, 0x00001104, 0x00002005, (ProcWord)&SoundTestDraw, 0x0000200F, (ProcWord)&MapViewHold, 0x00022102, 0x0000010A, 0x0000200F, (ProcWord)&SoundTestShow, 0x0000100A, 0x00032102, 0x0000010A, 0x00001104, 0x0000200F, (ProcWord)&MapViewRelease, 0x0000200F, (ProcWord)&MapViewRelease, 0x0000200F, (ProcWord)&SoundTestClose, 0x00022102, 0x0000010A, 0x00001104, 0x00000000};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029C97C[34] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuTitleDefault, (void *)&MenuOpensWithoutCursor, (void *)&MenuDrawDefault, (void *)&MenuOpenedNop, (void *)&MenuClosedNop, (void *)&MenuPlaceItemsNop, (void *)&SoundTestMenuCancel, (void *)&MenuToggleHelp, (void *)&MenuPressZNop, (void *)&MenuPressStartNop, (void *)&MenuDrawCursorDefault, (void *)&MenuMoveCursor, (void *)&MenuPassLeftRight, (void *)&MenuShowCursorOnInput, (void *)&MenuHandleButtons, (void *)&MenuGetItem, (void *)&MenuItemsXDefault, (void *)&MenuItemsYDefault, (void *)&MenuWidthDefault, (void *)&MenuHeightDefault, (void *)&MenuRowHeightDefault, (void *)&SoundTestMenuX, (void *)&SoundTestMenuY, (void *)&MenuOpenTicksDefault, (void *)&MenuCloseTicksDefault, (void *)&MenuDepthDefault, (void *)&MenuOpenSoundDefault, (void *)&MenuCloseSoundDefault, (void *)&MenuCancelSoundDefault, (void *)&MenuErrorSoundDefault, (void *)&MenuSelectSoundDefault, (void *)&MenuCursorSoundDefault};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029CA04[19] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&SoundTestEndLabel, (void *)&MenuItemHelpDefault, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&MenuItemStateDefault, (void *)&MenuItemStateAt, (void *)&MenuItemDrawDefault, (void *)&MenuItemPickDefault, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029CA50[19] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&SoundTestStopAllLabel, (void *)&MenuItemHelpDefault, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&MenuItemStateDefault, (void *)&MenuItemStateAt, (void *)&MenuItemDrawDefault, (void *)&SoundTestStopAll, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029CA9C[19] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&SoundTestAmbientLabel, (void *)&MenuItemHelpDefault, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&SoundTestAmbientState, (void *)&MenuItemStateAt, (void *)&MenuItemDrawDefault, (void *)&SoundTestAmbientPick, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029CAE8[19] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&SoundTestEffectsLabel, (void *)&MenuItemHelpDefault, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&MenuItemStateDefault, (void *)&MenuItemStateAt, (void *)&MenuItemDrawDefault, (void *)&SoundTestListEffects, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029CB34[19] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&SoundTestMusicLabel, (void *)&MenuItemHelpDefault, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&MenuItemStateDefault, (void *)&MenuItemStateAt, (void *)&MenuItemDrawDefault, (void *)&SoundTestListMusic, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029CB80[34] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuTitleDefault, (void *)&MenuOpensWithoutCursor, (void *)&MenuDrawDefault, (void *)&MenuOpenedNop, (void *)&MenuClosedNop, (void *)&MenuPlaceItemsNop, (void *)&SoundTestListCancel, (void *)&SoundTestListNoHelp, (void *)&MenuPressZNop, (void *)&MenuPressStartNop, (void *)&MenuDrawCursorDefault, (void *)&MenuMoveCursor, (void *)&MenuPassLeftRight, (void *)&MenuShowCursorOnInput, (void *)&MenuHandleButtons, (void *)&MenuGetItem, (void *)&MenuItemsXDefault, (void *)&MenuItemsYDefault, (void *)&SoundTestListWidth, (void *)&MenuHeightDefault, (void *)&MenuRowHeightDefault, (void *)&SoundTestListX, (void *)&SoundTestListY, (void *)&MenuOpenTicksDefault, (void *)&MenuCloseTicksDefault, (void *)&MenuDepthDefault, (void *)&MenuOpenSoundDefault, (void *)&MenuCloseSoundDefault, (void *)&MenuCancelSoundDefault, (void *)&MenuErrorSoundDefault, (void *)&MenuSelectSoundDefault, (void *)&MenuCursorSoundDefault};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029CC08[19] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&MenuItemLabelDefault, (void *)&MenuItemHelpDefault, (void *)&MenuItemHelpMessage, (void *)&SoundTestSoundLabel, (void *)&MenuItemIconDefault, (void *)&MenuItemStateDefault, (void *)&SoundTestSoundState, (void *)&SoundTestSoundDraw, (void *)&SoundTestSoundPick, (void *)&SoundTestSoundOpenSettings, (void *)&MenuItemPressZNop, (void *)&SoundTestPageAdjust, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029CC54[38] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&SoundTestPageLabel, (void *)&MenuItemHelpDefault, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&MenuItemStateDefault, (void *)&SoundTestSoundState, (void *)&MenuItemDrawDefault, (void *)&SoundTestPagePick, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&SoundTestPageAdjust, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&MenuItemLabelDefault, (void *)&MenuItemHelpDefault, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&MenuItemStateDefault, (void *)&SoundTestSoundState, (void *)&MenuItemDrawDefault, (void *)&MenuItemPickDefault, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&SoundTestPageAdjust, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029CCEC[24] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&SoundTestDistanceLabel, (void *)&MenuItemHelpDefault, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&SoundTestSettingState, (void *)&MenuItemStateAt, (void *)&SoundTestSettingDraw, (void *)&SoundTestSettingPick, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&SoundTestSettingAdjust, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)&SoundTestDistanceStep, (void *)&SoundTestDistanceMin, (void *)&SoundTestDistanceMax, (void *)&SoundTestGetDistance, (void *)&SoundTestSetDistance};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029CD4C[24] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&SoundTestPitchLabel, (void *)&MenuItemHelpDefault, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&SoundTestSettingState, (void *)&MenuItemStateAt, (void *)&SoundTestSettingDraw, (void *)&SoundTestSettingPick, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&SoundTestSettingAdjust, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)&SoundTestPitchStep, (void *)&SoundTestPitchMin, (void *)&SoundTestPitchMax, (void *)&SoundTestGetPitch, (void *)&SoundTestSetPitch};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029CDAC[24] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&SoundTestDelayLabel, (void *)&MenuItemHelpDefault, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&SoundTestSettingState, (void *)&MenuItemStateAt, (void *)&SoundTestSettingDraw, (void *)&SoundTestSettingPick, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&SoundTestSettingAdjust, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)&SoundTestSettingStep, (void *)&SoundTestSettingMin, (void *)&SoundTestDelayMax, (void *)&SoundTestGetDelay, (void *)&SoundTestSetDelay};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029CE0C[24] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&SoundTestReverbLabel, (void *)&MenuItemHelpDefault, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&SoundTestSettingState, (void *)&MenuItemStateAt, (void *)&SoundTestSettingDraw, (void *)&SoundTestSettingPick, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&SoundTestSettingAdjust, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)&SoundTestSettingStep, (void *)&SoundTestSettingMin, (void *)&SoundTestSettingMax, (void *)&SoundTestGetReverb, (void *)&SoundTestSetReverb};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029CE6C[24] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&SoundTestPanLabel, (void *)&MenuItemHelpDefault, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&SoundTestPanState, (void *)&MenuItemStateAt, (void *)&SoundTestSettingDraw, (void *)&SoundTestSettingPick, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&SoundTestSettingAdjust, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)&SoundTestSettingStep, (void *)&SoundTestSettingMin, (void *)&SoundTestSettingMax, (void *)&SoundTestGetPan, (void *)&SoundTestSetPan};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029CECC[48] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&SoundTestVolumeLabel, (void *)&MenuItemHelpDefault, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&SoundTestVolumeState, (void *)&MenuItemStateAt, (void *)&SoundTestSettingDraw, (void *)&SoundTestSettingPick, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&SoundTestSettingAdjust, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)&SoundTestSettingStep, (void *)&SoundTestSettingMin, (void *)&SoundTestSettingMax, (void *)&SoundTestGetVolume, (void *)&SoundTestSetVolume, (void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&MenuItemLabelDefault, (void *)&MenuItemHelpDefault, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&SoundTestSettingState, (void *)&MenuItemStateAt, (void *)&SoundTestSettingDraw, (void *)&SoundTestSettingPick, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&SoundTestSettingAdjust, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)&SoundTestSettingStep, (void *)&SoundTestSettingMin, (void *)&SoundTestSettingMax, (void *)0x00000000, (void *)0x00000000};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029CF8C[21] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&SoundTestNameLabel, (void *)&MenuItemHelpDefault, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&MenuItemStateDefault, (void *)&MenuItemStateAt, (void *)&MenuItemDrawDefault, (void *)&SoundTestNamePick, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)0x00000000, (void *)0x00000000};
#pragma pop
