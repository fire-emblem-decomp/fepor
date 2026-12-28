#pragma push
#pragma cplusplus on
#include "game/screen/title_debug_menu.h"
#pragma pop
#include "m2c/m2c_prelude.h"
#ifdef FEPOR_RUNTIME
#include "game/port_runtime.h"
#endif
#include "game/system/game_scenes.h"
#include "game/system/ease_types.h"
#include "game/window_and_item_vtbl.h"
#include "game/byte_pointer_vtbl.h"
#include "game/menu/menu_work.h"
#include "game/menu/menu_item_work.h"
#include "game/menu/menu_item_vtbl.h"
#include "game/menu/menu_vtables.h"
#include "game/menu/menu_window_vtbl.h"
#include "game/menu/question_menu_vtbl.h"
#include "game/screen/title_script.h"
#include "game/screen/title_work.h"
#include "game/native_vtbl.h"
#include "game/system/proc_record.h"
#include "game/system/pad_record.h"
#include "game/screen/title_menu_objects.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/menu/route_texture.h"
#include "game/debug/debug_show_flags.h"
#include "game/event/rect_record.h"
#include "game/map/game_state.h"
#include "game/save/system_record.h"
#include "game/gxcolor.h"
#include "game/port_button_icons.h"
#include "game/port_options.h"
#include "game/save/stream_record.h"
#include "game/tex_obj.h"
#include "game/text/text_colors.h"
#include "game/proto/system_functions.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/save_functions.h"
#include "game/proto/menu_and_prompt_slots.h"
#include "game/proto/menu_base_slots.h"
#include "game/proto/proc.h"
#include "game/proto/menu.h"
#include "game/proto/file_cache.h"
#include "game/proto/texture_image.h"
#include "game/proto/map_item_menus.h"
#ifndef __MWERKS__
#include "game/proto/movie.h"
#endif
#include "game/proto/arena.h"
#include "game/proto/card_jobs.h"
#include "game/proto/rect.h"
#include "game/proto/sound_manager.h"

// the title screen (E_Title, TITLE_SCRIPT) and the opening movie that starts when nobody presses a button. below it the title menu of
// the debug builds, which the finished game never shows: another E_Title (DEBUG_TITLE_SCRIPT) that opens a menu with a row for the chapter,
// the file menu and the battle previewer

#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
// the strings of the file and those before it, in the original's order. the function itself is stripped
static void tu_pool_strings(const char **P) {
  P[0] = "\223\372\226{\214\352";
  P[1] = "English";
  P[2] = "German";
  P[3] = "French";
  P[4] = "Spanish";
  P[5] = "Italian";
  P[6] = "Dutch";
  P[7] = "";
  P[8] = "D_";
  P[9] = "F_";
  P[10] = "S_";
  P[11] = "I_";
  P[12] = "_D";
  P[13] = "_F";
  P[14] = "_S";
  P[15] = "_I";
  P[16] = "-";
  P[17] = "C";
  P[18] = "B";
  P[19] = "A";
  P[20] = "\202\310\202\265";
  P[21] = "\203v\203\214\203C\203\204\201[";
  P[22] = "\202b\202o";
  P[23] = "E_Title";
  P[24] = "title.cmp";
  P[25] = "window/title.tpl";
  P[26] = "BGM_ENV_TITLE1";
  P[27] = "SFX_SYS_GAME_START1";
  P[28] = "RID_\203^\203C\203g\203\213";
  P[29] = "movie/opening.thp";
  P[30] = "DatabaseHead";
  P[31] = "D:%s [%s]";
  P[32] = "SFX_SYS_ATT_WINDOW_OPEN1";
  P[33] = "SFX_SYS_ATT_WINDOW_CLOSE1";
  P[34] = "SFX_SYS_SELECT3";
  P[35] = "SFX_SYS_CANCEL1";
  P[36] = "SFX_SYS_MISS1";
  P[37] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
  P[38] = " \212J\216n";
  P[39] = "N/A";
  P[40] = "DefaultMenuItem";
  P[41] = "\203w\203\213\203v\203f\203t\203H\203\213\203g\217\356\225\361";
  P[42] = "\203^\203C\203g\203\213\203\201\203j\203\205\201[";
  P[43] = "Normal";
  P[44] = "Hard";
  P[45] = "Maniac";
  P[46] = "Easy";
  P[47] = "#P02A#ORank:%s";
  P[48] = "Lang:%s";
  P[49] = "SFX_SYS_SELECT1";
  P[50] = "Shift MemoryCard File";
  P[51] = "\203A\203b\203v\203f\201[\203g";
  P[52] = "Import <C:\134FE8.mci";
  P[53] = "Export >C:\134FE8.mci";
  P[54] = "Battle Previewer";
  P[55] = "Production version";
  P[56] = "Filemenu";
  P[57] = "C%02d/%s %s";
}
extern ProcWord DEBUG_TITLE_SCRIPT[];
extern void *lbl_802967E0[];
extern void *lbl_8029691C[];
extern void *lbl_802969A8[];
extern void *lbl_802969FC[];
extern void *lbl_80296A50[];
extern void *lbl_80296AD8[];
extern void *lbl_80296B24[];
extern void *lbl_80296B70[];
extern void *lbl_80296BBC[];
extern void *lbl_80296C08[];
extern void *lbl_80296C54[];
extern void *lbl_80296CA0[];
extern void *lbl_80296CEC[];
extern void *lbl_80296D38[];

PORT_C_BEGIN
void Gfx2DStateBegin(void);
void Gfx2DStateTransform(f32 X, f32 Y, f32 Z, f32 SCALE);
void Gfx2DStateMoveDepth(f32 STEP);
void Gfx2DStateAlpha(u8 ALPHA);
void Gfx2DStateTexture(Gfx2DWords8 *TEXTURE, u16 FLAGS);
void Gfx2DStateEnd(void);
void Gfx2DBeginDraw(u8 TYPE);
void Gfx2DSetRect(f32 X, f32 Y, f32 WIDTH, f32 HEIGHT);
void Gfx2DSetDrawAlpha(u8 ALPHA);
void Gfx2DSetColor(u8 RED, u8 GREEN, u8 BLUE, u8 ALPHA);
void Gfx2DSetOtherCorners(void);
void Gfx2DSetTextPosition(f32 X, f32 Y);
void Gfx2DSetScale(f32 SCALE);
void Gfx2DEndDraw(void);
PORT_C_END
#ifdef PORT_GAME_SDK
u16 GXGetTexObjHeight(TexObj *);
u16 GXGetTexObjWidth(TexObj *);
int sprintf(char *, const char *, ...);
#endif

PORT_C_BEGIN
// whether the title was shown before. the first time a movie comes in front of it
extern u8 lbl_80375AAC;
PORT_C_END
#ifdef __MWERKS__
s32 SystemWasReset(s32);
u8 MovieIsPlaying();
void MoviePlay(void *PATH, s32 LOOPS, s32 ARG2);
#else
PORT_C_ENTRY u8 SystemWasReset(s32);
#endif

// the labels of the script of the title screen
enum TitleLabel { TITLE_SCREEN, TITLE_MOVIE, TITLE_STARTED };

#define TITLE_MUSIC_FADE 500

// the pictures of window/title.tpl
enum TitlePicture {
  TITLE_COPYRIGHT,
  // a light behind the words
  TITLE_LIGHT,
  TITLE_PRESS_START,
  TITLE_PRESS_START_GERMAN,
  TITLE_PRESS_START_FRENCH,
  TITLE_PRESS_START_ITALIAN,
  TITLE_PRESS_START_SPANISH
};

#pragma push
#pragma force_active on
void TitleKill(TitleProc *PROC) {
  TexturesReleaseSlot(&PROC->W.PALETTE);
  CacheReleasePath("title.cmp");
}

void TitleInit(TitleProc *PROC) {
  CacheLoad("title.cmp");
  TexturesLoadSlot(&PROC->W.PALETTE, "window/title.tpl");
  PROC->W.FRAME = 0;
  PROC->W.STARTED = 0;
  if (lbl_80375AAC == 0 && SystemWasReset(0) == 0) {
    ProcGoto(PROC_OF(PROC), TITLE_MOVIE);
  }
  lbl_80375AAC = 1;
}

void TitleHide(void) {
  RectKill(NULL);
  BGMStop("BGM_ENV_TITLE1", TITLE_MUSIC_FADE);
}

void TitleInput(TitleProc *PROC) {
  if (PLAYER_PAD->held & (PAD_KEY_A | PAD_KEY_START)) {
    SFXPlay("SFX_SYS_GAME_START1", 100);
    BGMStop("BGM_ENV_TITLE1", TITLE_MUSIC_FADE);
    PROC->W.STARTED = 1;
    ProcGoto(PROC_OF(PROC), TITLE_STARTED);
  }
}
#pragma pop

// the colours of the debug menu: the bar of the cursor, which gets solid to the right, the window and its title bar
PORT_SECTION(".sdata2") const u32 lbl_80377EF0__raw = 0xFF9B0000;
#define CURSOR_COLOR_1 (*(s32 *)&lbl_80377EF0__raw)
PORT_SECTION(".sdata2") const u32 lbl_80377EF4__raw = 0xFF9B0000;
#define CURSOR_COLOR_2 (*(s32 *)&lbl_80377EF4__raw)
PORT_SECTION(".sdata2") const u32 lbl_80377EF8__raw = 0xFF9B00FF;
#define CURSOR_COLOR_3 (*(s32 *)&lbl_80377EF8__raw)
PORT_SECTION(".sdata2") const u32 lbl_80377EFC__raw = 0xFF9B00FF;
#define CURSOR_COLOR_4 (*(s32 *)&lbl_80377EFC__raw)
PORT_SECTION(".sdata2") const u32 lbl_80377F00__raw = 0xFFFFFFFF;
#define WINDOW_COLOR_1 (*(s32 *)&lbl_80377F00__raw)
PORT_SECTION(".sdata2") const u32 lbl_80377F04__raw = 0xFFFFFFFF;
#define WINDOW_COLOR_2 (*(s32 *)&lbl_80377F04__raw)
PORT_SECTION(".sdata2") const u32 lbl_80377F08__raw = 0xFFFFFFFF;
#define WINDOW_COLOR_3 (*(s32 *)&lbl_80377F08__raw)
PORT_SECTION(".sdata2") const u32 lbl_80377F0C__raw = 0xFFFFFFFF;
#define WINDOW_COLOR_4 (*(s32 *)&lbl_80377F0C__raw)
PORT_SECTION(".sdata2") const u32 lbl_80377F10__raw = 0xFFFFFFFF;
#define BAR_COLOR_1 (*(s32 *)&lbl_80377F10__raw)
PORT_SECTION(".sdata2") const u32 lbl_80377F14__raw = 0xFFFFFFFF;
#define BAR_COLOR_2 (*(s32 *)&lbl_80377F14__raw)
PORT_SECTION(".sdata2") const u32 lbl_80377F18__raw = 0xFFFFFFFF;
#define BAR_COLOR_3 (*(s32 *)&lbl_80377F18__raw)
PORT_SECTION(".sdata2") const u32 lbl_80377F1C__raw = 0xFFFFFFFF;
#define BAR_COLOR_4 (*(s32 *)&lbl_80377F1C__raw)

static inline void init_picture(Tex *PICTURE, void *PICTURES, u16 INDEX) {
  TexturesInitTexObj(PICTURES, &PICTURE->obj, INDEX);
  PICTURE->w = GXGetTexObjWidth(&PICTURE->obj);
  PICTURE->h = GXGetTexObjHeight(&PICTURE->obj);
}

static inline void use_picture(Tex *PICTURE, u16 FLAGS) {
  Gfx2DStateBegin();
  Gfx2DStateTexture(&PICTURE->obj, FLAGS);
  Gfx2DStateEnd();
}

static inline void set_place(f32 Z) {
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, Z, 1.0f);
  Gfx2DStateEnd();
}

#pragma push
#pragma force_active on
// draws what lies over the logo: the copyright, the words "press start" that get brighter and darker in three seconds, and a light
// behind them that does it in one. after start only the copyright doesn't blink
void TitleDraw(TitleProc *PROC) {
  Tex PICTURE;
  f32 LIGHT;
  s32 INDEX;
  u8 GREY;

  PROC->W.FRAME++;
  set_place(200.0f);
  init_picture(&PICTURE, PROC->W.PALETTE, TITLE_COPYRIGHT);
  use_picture(&PICTURE, 0);
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(152.0f, 416.0f, PICTURE.w, PICTURE.h);
  Gfx2DEndDraw();
  if (PROC->W.STARTED && (PROC->W.FRAME & 4)) {
    return;
  }

  LIGHT = Ease(EASE_LINEAR, 155.0f, 355.0f, PROC->W.FRAME % 60, 60.0f);
  if (LIGHT > 255.0f) {
    LIGHT = 511.0f - LIGHT;
  }
  set_place(902.0f);
  init_picture(&PICTURE, PROC->W.PALETTE, TITLE_LIGHT);
  use_picture(&PICTURE, 0x10);
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(80.0f, 368.0f, PICTURE.w, PICTURE.h);
  Gfx2DSetDrawAlpha(LIGHT);
  Gfx2DEndDraw();

  LIGHT = Ease(EASE_LINEAR, 63.0f, 447.0f, PROC->W.FRAME % 180, 180.0f);
  if (LIGHT > 255.0f) {
    LIGHT = 511.0f - LIGHT;
  }
  set_place(900.0f);
  switch (SYSTEM_RECORD.lang) {
  case LANGUAGE_GERMAN:
    INDEX = TITLE_PRESS_START_GERMAN;
    break;
  case LANGUAGE_FRENCH:
    INDEX = TITLE_PRESS_START_FRENCH;
    break;
  case LANGUAGE_ITALIAN:
    INDEX = TITLE_PRESS_START_ITALIAN;
    break;
  case LANGUAGE_SPANISH:
    INDEX = TITLE_PRESS_START_SPANISH;
    break;
  default:
    INDEX = TITLE_PRESS_START;
    break;
  }
  init_picture(&PICTURE, PROC->W.PALETTE, INDEX);
  PORT_TITLE_BUTTON(&PICTURE.obj, PICTURE.w, PICTURE.h, LIGHT)
  use_picture(&PICTURE, 0x10);
  Gfx2DBeginDraw(1);
  Gfx2DSetRect((608 - PICTURE.w) / 2, 360.0f, PICTURE.w, PICTURE.h);
  GREY = LIGHT;
  Gfx2DSetColor(GREY, GREY, GREY, 255);
  Gfx2DEndDraw();
}

// shows the logo, a layout named "title" in japanese, and starts the music
void TitleShowLogo(void *PARENT) {
  T_80109490 *LOGO = (T_80109490 *)RectOpen((sptr)"RID_\203^\203C\203g\203\213", PARENT);
  LOGO->W.X = 64.0f;
  LOGO->W.Y = 0.0f;
  BGMPlay("BGM_ENV_TITLE1", TITLE_MUSIC_FADE);
#ifdef FEPOR_RUNTIME
  fepor_title_started();
#endif
}

// a or start ends the opening movie. at its end the title comes back
void TitleMovieWait(Proc802B0BB8 *PROC) {
  s32 HELD = PLAYER_PAD->held;
  if (PORT_SKIP_INTRO_PRESS(HELD & (PLAYER_PAD->prev ^ HELD) & (PAD_KEY_A | PAD_KEY_START))) {
    ProcWake(PROC);
    return;
  }
  if (MovieIsPlaying() == 0) {
    ProcGoto(PROC, TITLE_SCREEN);
  }
}

void TitleMoviePlay(void) {
#ifdef __MWERKS__
  MoviePlay((u8 *)"movie/opening.thp", 0, 0);
#else
  static char PATH[] = "movie/opening.thp";
  MoviePlay(PATH, 0, 0);
#endif
#ifdef FEPOR_RUNTIME
  fepor_input_anchor_next_poll("fepor: opening movie started");
#endif
}

// starts the title of the debug builds
void DebugTitleOpen(Proc802B0BB8 *PARENT) {
  ProcStartBlocking(DEBUG_TITLE_SCRIPT, PARENT);
}

void DebugTitleMusicOn(void) {
  BGMPlay("BGM_ENV_TITLE1", TITLE_MUSIC_FADE);
}

void DebugTitleWait(Proc802B0BB8 *PROC) {
  u32 HELD = PLAYER_PAD->held;
  if (HELD & (PLAYER_PAD->prev ^ HELD) &
      (PAD_KEY_Z | PAD_KEY_R | PAD_KEY_L | PAD_KEY_A | PAD_KEY_B | PAD_KEY_X | PAD_KEY_Y | PAD_KEY_START)) {
    SFXPlay("SFX_SYS_GAME_START1", 100);
    ProcWake(PROC);
  }
}

void DebugTitleMusicOff(void) {
  BGMStop("BGM_ENV_TITLE1", TITLE_MUSIC_FADE);
}
#pragma pop

#pragma push
#ifdef __MWERKS__
void TextQueueStyled(s16, s16, s32, u8, u8, const char *, f32, f32, ...);
#else
PORT_C_BEGIN
void TextQueueStyled(s16 X, s16 Y, s32 COLOR, u8 SHADOW, u8 OUTLINE, const char *FORMAT, f32 SCALE, f32 SLANT, ...);
PORT_C_END
#endif

static inline const char *read_text(Stream8028E1BC *STREAM) {
  return PORT_GADDR(const char *, StreamGetU32(STREAM));
}

static inline void show_database(const char *DATE, const char *MAKER) {
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 500.0f, 1.0f);
  Gfx2DStateTexture(NULL, 3);
  Gfx2DStateEnd();
  TextQueueStyled(184, 400, TEXT_WHITE, 0, 1, "D:%s [%s]", 1.0f, 0.0f, DATE, MAKER);
}

#pragma force_active on
// shows the two texts at the head of the database of the game, which say when it was made and by whom
void DebugTitleDrawVersion(void) {
  Stream8028E1BC STREAM;
  const char *DATE;

  StreamOpenByName(&STREAM, "DatabaseHead", 0);
  STREAM.CUR += 4;
  DATE = read_text(&STREAM);
  show_database(DATE, PORT_GADDR(const char *, StreamGetU32(&STREAM)));
#ifdef __MWERKS__
  STREAM.VT = STATIC_VTABLE(__vt__9V8028E1D0);
  STREAM.VT = VTABLE_ADDRESS_8028E1BC(__vt__9V8028E1BC);
  if (STREAM.OWNED) {
    ArenaFree(STREAM.BEGIN);
    STREAM.BEGIN = NULL;
    STREAM.OWNED = 0;
  }
#else
  port_destroy_memory_stream(&STREAM, -1);
#endif
}

void DebugTitleMenuOpen(Proc802B0BB8 *PARENT) {
  MenuOpen(&lbl_80375A9C, PARENT, 0);
}

void DebugTitleKill(void) {
  CacheReleasePath("title.cmp");
}

void DebugTitleInit(sptr PARENT) {
  T_80109490 *LOGO;

  CacheLoad("title.cmp");
  CacheDump();
  LOGO = (T_80109490 *)RectOpen((sptr)"RID_\203^\203C\203g\203\213", (void *)PARENT);
  LOGO->W.X = 64.0f;
  LOGO->W.Y = 0.0f;
  LOGO->W.Z = -10.0f;
}
#pragma pop

#pragma push
// the constructors of the menus and their items. each level of the classes stores its own vtable
#pragma use_lmw_stmw on

#ifdef __MWERKS__
PORT_C_BEGIN
extern u8 lbl_803750D0[8];
PORT_C_END
#endif

static inline void construct_start_menu(MenuGroup8031CA78 *MENU) {
  MENU->vt = MENU_VTABLE8028E500(__vt__9V8028E500);
  MENU->f0 = lbl_803750D0;
  MENU->vt = lbl_802905FC;
  MENU->vt = lbl_80290324;
  MENU->vt = lbl_8029691C;
}

#ifdef __MWERKS__
static inline void construct_chapter_row(MenuVtState80375A78 *ITEM) {
  ITEM->vt = lbl_8028E4B4;
  ITEM->vt = lbl_80296D38;
  ITEM->vt = lbl_80296CEC;
}
#endif

static inline void construct_row(MenuVptr80375A80 *ITEM, void *VTABLE) {
  ITEM->vt = VTABLE;
}

#ifdef __MWERKS__
static inline void construct_title_menu(MenuPair80375A9C *MENU) {
  MENU->VT = MENU_VTABLE8028E500(__vt__9V8028E500);
  MENU->F0 = lbl_802967E0;
  MENU->VT = lbl_80296A50;
}
#endif

#pragma force_active on
// runs before main (.ctors)
PORT_C_ENTRY void TitleMenusSetUp(void) {
#ifdef __MWERKS__
  construct_chapter_row(&lbl_80375A78);
  construct_row(&lbl_80375A80, lbl_80296CA0);
  construct_row(&lbl_80375A84, lbl_80296C54);
  construct_row(&lbl_80375A88, lbl_80296C08);
  construct_row(&lbl_80375A8C, lbl_80296BBC);
  construct_row(&lbl_80375A90, lbl_80296B70);
#else
  port_init_debug_title_menu();
#endif
  construct_row(&lbl_80375A94, lbl_80296B24);
#ifdef __MWERKS__
  construct_row(&lbl_80375A98, lbl_80296AD8);
  construct_title_menu(&lbl_80375A9C);
#endif
  construct_row(&lbl_80375AA4, lbl_802969FC);
  construct_row(&lbl_80375AA8, lbl_802969A8);
  construct_start_menu(&lbl_8031CA78);
}
#pragma pop

// a third menu with one row, "start". nothing opens it
#pragma push
#pragma force_active on
char *StartMenuTitle(void) {
  return "";
}

s32 StartMenuGetX(void) {
  return 256;
}

s32 StartMenuGetY(void) {
  return 72;
}

s32 StartMenuGetTop(void) {
  return 24;
}

s32 StartMenuGetWidth(void) {
  return 320;
}

s32 StartMenuPick(void) {
  return 0;
}
#pragma pop

#pragma push
#pragma cplusplus on
#include "game/proto/text_draw.h"

// the menu by the two slots its title needs
struct StartMenu {
  u8 pad[4];
  virtual char *title();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v20();
  virtual void v21();
  virtual void v22();
  virtual void v23();
  virtual void v24();
  virtual void v25();
  virtual void v26();
  virtual void v27();
  virtual void v28();
  virtual void v29();
  virtual void v30();
  virtual void v31();
  virtual void draw_frame();
};

extern "C" {
#ifdef __MWERKS__
void Gfx2DSetText(char *);
#else
void Gfx2DSetText(const char *);
#endif
}

#pragma force_active on
extern "C" {
void StartMenuDraw(StartMenu *MENU) {
  Tex PICTURE;
  f32 X;

  MENU->draw_frame();
  init_picture(&PICTURE, lbl_803757B8, 0x15);
  use_picture(&PICTURE, 0x10);
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(0.0f, 0.0f, PICTURE.w, PICTURE.h);
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(-1.0f);
  Gfx2DStateTexture(0, 0x13);
  Gfx2DStateEnd();
  X = 179 - TextWidth(MENU->title(), -1, 1.0f) / 2;
  Gfx2DBeginDraw(6);
  Gfx2DSetTextPosition(X, 48.0f);
  Gfx2DSetColor(0, 0, 0, 255);
  Gfx2DSetText(MENU->title());
  Gfx2DEndDraw();
}
#pragma force_active off
}
#pragma pop

#pragma push
#pragma force_active on
// "start"
char *StartRow2Label(void) {
  return " \212J\216n";
}

s32 StartRow2Pick(void) {
  GameSetNextScene(SCENE_FILE_MENU);
  return MENU_CLOSE | MENU_SOUND_SELECT;
}

char *StartRowLabel(void) {
  return " \212J\216n";
}

s32 StartRowPick(void) {
  GameSetNextScene(SCENE_FILE_MENU);
  return MENU_CLOSE | MENU_SOUND_SELECT;
}

// the title menu of the debug builds, "title menu" in japanese
char *DebugTitleMenuTitle(void) {
  return "\203^\203C\203g\203\213\203\201\203j\203\205\201[";
}

s32 DebugTitleMenuGetX(void) {
  return 64;
}

s32 DebugTitleMenuGetY(void) {
  return 272;
}

s32 DebugTitleMenuGetWidth(void) {
  return 320;
}

s32 DebugTitleMenuCancel(void) {
  return 0;
}

// x picks the next difficulty
s32 DebugTitleMenuNextRank(void) {
  lbl_8033A708.DIFFICULTY++;
  lbl_8033A708.DIFFICULTY = lbl_8033A708.DIFFICULTY % 4;
  return 0;
}
#pragma pop

#pragma push
#pragma cplusplus on

#include "game/menu/item_menu_functions.h"

extern "C" {
// the native call passes the colours' addresses, the host passes the colours the definition takes
#ifdef __MWERKS__
void Gfx2DSetCornerColors(GXColor *FIRST, GXColor *SECOND, GXColor *THIRD, GXColor *FOURTH);
#define DRAW_GRADIENT(A, B, C, D) Gfx2DSetCornerColors(&(A), &(B), &(C), &(D))
#else
void Gfx2DSetCornerColors(GXColor FIRST, GXColor SECOND, GXColor THIRD, GXColor FOURTH);
#define DRAW_GRADIENT(A, B, C, D) Gfx2DSetCornerColors((A), (B), (C), (D))
#endif
// the names of the languages
extern char *lbl_8028D1E0[];
}

#pragma force_active on
extern "C" {
void DebugTitleMenuDraw(Menu80296A50 *SELF, MenuProc *MENU) {
  GXColor WINDOW_1;
  GXColor WINDOW_2;
  GXColor WINDOW_3;
  GXColor WINDOW_4;
  GXColor BAR_1;
  GXColor BAR_2;
  GXColor BAR_3;
  GXColor BAR_4;
  u8 IN_FRONT;
  char *NAME;

  Gfx2DStateBegin();
  Gfx2DStateTransform(MENU->W.X, MENU->W.Y, ((Menu8028E500 *)MENU->W.MENU)->v25(), 1.0f);
  Gfx2DStateTexture(0, 0x12);
  IN_FRONT = 0;
  if (PROC_OF(MENU)->HOLD == 0 && PROC_OF(MENU)->FREEZE == 0) {
    IN_FRONT = 1;
  }
  if (IN_FRONT == 0) {
    Gfx2DStateAlpha(128);
  }
  Gfx2DStateEnd();
  Gfx2DBeginDraw(3);
  Gfx2DSetRect(0.0f, -8.0f, MENU->W.WIDTH, MENU->W.HEIGHT + 16);
  Gfx2DSetOtherCorners();
  PORT_GXCOLOR_ASSIGN_WORD(WINDOW_4, WINDOW_COLOR_4);
  PORT_GXCOLOR_ASSIGN_WORD(WINDOW_3, WINDOW_COLOR_3);
  PORT_GXCOLOR_ASSIGN_WORD(WINDOW_2, WINDOW_COLOR_2);
  PORT_GXCOLOR_ASSIGN_WORD(WINDOW_1, WINDOW_COLOR_1);
  DRAW_GRADIENT(WINDOW_1, WINDOW_2, WINDOW_3, WINDOW_4);
  Gfx2DEndDraw();
  Gfx2DBeginDraw(3);
  Gfx2DSetRect(0.0f, -8.0f, 500.0f, 32.0f);
  Gfx2DSetOtherCorners();
  PORT_GXCOLOR_ASSIGN_WORD(BAR_4, BAR_COLOR_4);
  PORT_GXCOLOR_ASSIGN_WORD(BAR_3, BAR_COLOR_3);
  PORT_GXCOLOR_ASSIGN_WORD(BAR_2, BAR_COLOR_2);
  PORT_GXCOLOR_ASSIGN_WORD(BAR_1, BAR_COLOR_1);
  DRAW_GRADIENT(BAR_1, BAR_2, BAR_3, BAR_4);
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, 0x13);
  Gfx2DStateEnd();
  switch (lbl_8033A708.DIFFICULTY) {
  case DIFFICULTY_NORMAL:
    NAME = "Normal";
    break;
  case DIFFICULTY_HARD:
    NAME = "Hard";
    break;
  case DIFFICULTY_MANIAC:
    NAME = "Maniac";
    break;
  case DIFFICULTY_EASY:
    NAME = "Easy";
    break;
  default:
    NAME = 0;
    break;
  }
  TextQueue(352, 32, TEXT_WHITE, "#P02A#ORank:%s", NAME);
  TextQueue(376, 56, TEXT_WHITE, "Lang:%s", lbl_8028D1E0[(u8)SYSTEM_RECORD.langS]);
}
#pragma force_active off
}
#pragma pop

#pragma push
#pragma cplusplus on

// the slots of a menu that the cursor needs: where the first row is, how high a row is and how deep the menu lies
struct TitleMenu {
  u8 pad[4];
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
  virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
  virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
  virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
  virtual void v16(); virtual s32 top(); virtual void v18(); virtual void v19();
  virtual s16 row_height(); virtual void v21(); virtual void v22(); virtual void v23();
  virtual void v24(); virtual f32 depth();
};

#pragma force_active on
extern "C" {
// the bar of the cursor goes half of the way to its row in each tick
void DebugTitleMenuDrawCursor(Menu80296A50 *SELF, MenuProc *MENU) {
  GXColor FIRST;
  GXColor SECOND;
  GXColor THIRD;
  GXColor FOURTH;
  void *ITEM;
  s16 Y;

  ITEM = ProcByNumber(MENU->W.ITEM_INDICES[MENU->W.CURSOR]);
  Y = ((MenuItemProc *)ITEM)->W.Y + ((TitleMenu *)MENU->W.MENU)->top();
  if (MENU->W.CURSOR_Y < 0) {
    MENU->W.CURSOR_Y = Y;
  } else {
    MENU->W.CURSOR_Y = (MENU->W.CURSOR_Y + Y) / 2;
  }
  Gfx2DStateBegin();
  Gfx2DStateTransform(MENU->W.X, MENU->W.Y, ((TitleMenu *)MENU->W.MENU)->depth() - 1.0f, 1.0f);
  Gfx2DStateTexture(0, 0x12);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(3);
  Gfx2DSetRect(0.0f, MENU->W.CURSOR_Y, MENU->W.WIDTH, ((TitleMenu *)MENU->W.MENU)->row_height());
  Gfx2DSetOtherCorners();
  PORT_GXCOLOR_ASSIGN_WORD(FOURTH, CURSOR_COLOR_4);
  PORT_GXCOLOR_ASSIGN_WORD(THIRD, CURSOR_COLOR_3);
  PORT_GXCOLOR_ASSIGN_WORD(SECOND, CURSOR_COLOR_2);
  PORT_GXCOLOR_ASSIGN_WORD(FIRST, CURSOR_COLOR_1);
  DRAW_GRADIENT(FIRST, SECOND, THIRD, FOURTH);
  Gfx2DEndDraw();
}
#pragma force_active off
}
#pragma pop

#pragma push
#pragma force_active on
char *DebugTitleShiftCardLabel(void) {
  return "Shift MemoryCard File";
}

s32 DebugTitleShiftCardPick(void) {
  MCConvertRegion();
  GameSetNextScene(SCENE_DEBUG_TITLE);
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

#pragma push
#pragma cplusplus on
// the texts of a row are black and a little smaller than usual
static inline void use_text_at_menu(MenuProc *MENU) {
  Gfx2DStateBegin();
  Gfx2DStateTransform(MENU->W.X, MENU->W.Y, ((Menu8028E500 *)MENU->W.MENU)->v25() - 2.0f, 1.0f);
  Gfx2DStateTexture(0, 0x13);
  Gfx2DStateEnd();
}

static inline void draw_row_text(MenuItemProc *ITEM, char *TEXT) {
  Gfx2DBeginDraw(5);
  Gfx2DSetTextPosition(ITEM->W.X, ITEM->W.Y);
  Gfx2DSetColor(0, 0, 0, 255);
  Gfx2DSetText(TEXT);
  Gfx2DSetScale(0.75f);
  Gfx2DEndDraw();
}

#pragma force_active on
extern "C" void DebugTitleRowDraw(Item80296D38 *SELF, MenuProc *MENU, MenuItemProc *ITEM) {
  use_text_at_menu(MENU);
  Gfx2DBeginDraw(5);
  Gfx2DSetTextPosition(ITEM->W.X, ITEM->W.Y);
  Gfx2DSetColor(0, 0, 0, 255);
  Gfx2DSetText(((Item8028E4B4 *)ITEM->W.HANDLER)->v4(ITEM));
  Gfx2DSetScale(0.75f);
  Gfx2DEndDraw();
}
#pragma pop

#pragma push
#pragma force_active on
// "update"
char *DebugTitleUpdateLabel(void) {
  return "\203A\203b\203v\203f\201[\203g";
}

s32 DebugTitleUpdatePick(void *SELF, Proc802B0BB8 *MENU) {
  SaveUpdateStart(MENU->PARENT);
  GameSetNextScene(SCENE_DEBUG_TITLE);
  return MENU_CLOSE | MENU_SOUND_SELECT;
}

// these two copy the memory card file of the game from and to the computer of a programmer
char *DebugTitleImportLabel(void) {
  return "Import <C:\134FE8.mci";
}

s32 DebugTitleImportPick(void) {
  MCImportFile(0, 0);
  GameSetNextScene(SCENE_DEBUG_TITLE);
  return MENU_CLOSE | MENU_SOUND_SELECT;
}

char *DebugTitleExportLabel(void) {
  return "Export >C:\134FE8.mci";
}

s32 DebugTitleExportPick(void) {
  MCExportFile(0, 0);
  GameSetNextScene(SCENE_DEBUG_TITLE);
  return MENU_CLOSE | MENU_SOUND_SELECT;
}

char *DebugTitlePreviewerLabel(void) {
  return "Battle Previewer";
}

// l and r held turn the times of the frame on or off, z shows those of the graphics chip
s32 DebugTitlePreviewerPick(void) {
  GameSetNextScene(SCENE_BATTLE_PREVIEW);
  if ((u32)(PLAYER_PAD->held & (PAD_KEY_L | PAD_KEY_R)) == (PAD_KEY_L | PAD_KEY_R)) {
    DEBUG_SHOW_TIMES ^= 1;
  }
  if (PLAYER_PAD->held & PAD_KEY_Z) {
    DEBUG_SHOW_GPU = 1;
  }
  return MENU_CLOSE | MENU_SOUND_SELECT;
}

char *DebugTitleProductionLabel(void) {
  return "Production version";
}

s32 DebugTitleProductionPick(void) {
  GameSetNextScene(SCENE_TITLE);
  return MENU_CLOSE | MENU_SOUND_SELECT;
}

char *DebugTitleFileMenuLabel(void) {
  return "Filemenu";
}

s32 DebugTitleFileMenuPick(void) {
  GameSetNextScene(SCENE_FILE_MENU);
  return MENU_CLOSE | MENU_SOUND_SELECT;
}

// the row of the chapter draws its text itself
char *DebugTitleChapterLabel(void) {
  return "";
}
#pragma pop

#pragma push
#pragma cplusplus on
#include "game/system/database_tables.h"

#pragma force_active on
// left and right change the chapter as long as there is one with that number
extern "C" s32 DebugTitleChapterChange(Item80296CEC *SELF) {
  s32 STEP;
  u32 KEYS;

  KEYS = PLAYER_PAD->rep;
  if (KEYS & PAD_ANY_LEFT) {
    STEP = -1;
  }
  if (KEYS & PAD_ANY_RIGHT) {
    STEP = 1;
  }
  if (ChapterGetByIndex(SELF->CHAPTER + STEP) == NULL) {
    return 0;
  }
  SELF->CHAPTER += STEP;
  return 0;
}

#ifdef __MWERKS__
extern "C" {
char *ChapterTitle(Tbl803754A4 *CHAPTER);
}
#else
#include "game/proto/chapter_files.h"
#endif

extern "C" {
void DebugTitleChapterDraw(Item80296CEC *SELF, MenuProc *MENU, MenuItemProc *ITEM) {
  char TEXT[64];
  Tbl803754A4 *CHAPTER;
  char *MAP;
  u8 NUMBER;

  use_text_at_menu(MENU);
  Gfx2DBeginDraw(5);
  Gfx2DSetTextPosition(ITEM->W.X, ITEM->W.Y);
  Gfx2DSetColor(0, 0, 0, 255);
  Gfx2DSetText(((Item8028E4B4 *)ITEM->W.HANDLER)->v4(ITEM));
  Gfx2DSetScale(0.75f);
  Gfx2DEndDraw();
  CHAPTER = (Tbl803754A4 *)ChapterGetByIndex(SELF->CHAPTER);
  MAP = PORT_BPTR(char, CHAPTER->MAP);
  NUMBER = CHAPTER->ID;
  sprintf(TEXT, "C%02d/%s %s", NUMBER, MAP, ChapterTitle(CHAPTER));
  draw_row_text(ITEM, TEXT);
}
#pragma force_active off
}
#pragma pop

#pragma push
#pragma force_active on
PORT_CTOR_ENTRY static void *const TitleMenusSetUp__ctor = (void *)TitleMenusSetUp;
#pragma pop

#pragma push
#pragma force_active on
// the rows of the debug menu
PORT_SECTION(".data") void *lbl_802967E0[8] = {
  (void *)&lbl_80375A78, (void *)&lbl_80375A80, (void *)&lbl_80375A84, (void *)&lbl_80375A88, (void *)&lbl_80375A8C,
  (void *)&lbl_80375A90, (void *)&lbl_80375A98, NULL
};
#pragma pop

#pragma push
#pragma force_active on
// the title of the debug builds
PORT_SECTION(".data") ProcWord DEBUG_TITLE_SCRIPT[23] = {
  0x00002003, (ProcWord)"E_Title",
  0x00002005, (ProcWord)&DebugTitleDrawVersion,
  0x00002004, (ProcWord)&DebugTitleKill,
  0x0000200F, (ProcWord)&DebugTitleInit,
  0x0000200F, (ProcWord)&DebugTitleMusicOn,
  0x00022102, 0x0000010B,
  0x00001104,
  0x0000201A, (ProcWord)&DebugTitleWait,
  0x0000200F, (ProcWord)&DebugTitleMenuOpen,
  0x00032102, 0x0000010B,
  0x00001104,
  0x0000200F, (ProcWord)&DebugTitleMusicOff,
  0x00000000
};
#pragma pop

PORT_C_BEGIN
s32 CommonSoundsLoaded(void);
#ifdef __MWERKS__
PORT_C_ENTRY void MovieFadeSound(void);
#else
void MovieFadeSound(void);
#endif
#ifdef __MWERKS__
void MovieStop(void);
#endif
PORT_C_END
#pragma push
#pragma force_active on
// the title screen
PORT_SECTION(".data") ProcWord TITLE_SCRIPT[48] = {
  0x00002003, (ProcWord)"E_Title",
  0x00002004, (ProcWord)&TitleKill,
  0x0000200F, (ProcWord)&TitleInit,
  // TITLE_SCREEN. after 2700 ticks the movie comes
  0x00001001,
  0x00002005, (ProcWord)&TitleDraw,
  0x0000200F, (ProcWord)&TitleShowLogo,
  0x00022102, 0x000001F4,
  0x00001104,
  0x0A8C101B,
  0x0000201A, (ProcWord)&TitleInput,
  0x00032102, 0x000001F4,
  0x00001104,
  0x0000200F, (ProcWord)&TitleHide,
  // TITLE_MOVIE
  0x00011001,
  0x00002005, 0x00000000,
  0x00002102, 0x00000000,
  0x00002015, (ProcWord)&CommonSoundsLoaded,
  0x0000200F, (ProcWord)&TitleMoviePlay,
  0x0000201A, (ProcWord)&TitleMovieWait,
  0x0000200F, (ProcWord)&MovieFadeSound,
  0x00032102, 0x000000FA,
  0x00001104,
  0x0000200F, (ProcWord)&MovieStop,
  0x0000100C,
  // TITLE_STARTED
  0x00021001,
  0x00032102, 0x000003E8,
  0x00001104,
  0x00002102, 0x00000000,
  0x00000000
};
#pragma pop

PORT_C_BEGIN
extern char DialogPlaceAnswers[];
extern char DialogDrawCursor[];
PORT_C_ENTRY void DialogMoveCursor(struct Menu80290324 *arg0, MenuProc *arg1);
#include "game/proto/menu.h"
PORT_C_ENTRY s32 DialogAnswersX(void);
void LabelMenuTransform(Menu802905FC *arg0, MenuProc *it);
PORT_C_END
#pragma push
#pragma force_active on
// the menu nothing opens, and its rows
PORT_SECTION(".data") void *lbl_8029691C[35] = {
  NULL, NULL, (void *)&StartMenuTitle, (void *)&MenuOpensWithoutCursor, (void *)&StartMenuDraw, (void *)&CommandMenuOpened,
  (void *)&DialogClosed, (void *)&DialogPlaceAnswers, (void *)&StartMenuPick, (void *)&DialogHelpNop, (void *)&MenuPressZNop,
  (void *)&MenuPressStartNop, (void *)&DialogDrawCursor, (void *)&DialogMoveCursor, (void *)&MenuPassLeftRight, (void *)&MenuShowCursorOnInput,
  (void *)&MenuHandleButtons, (void *)&MenuGetItem, (void *)&DialogAnswersX, (void *)&StartMenuGetTop, (void *)&StartMenuGetX,
  (void *)&StartMenuGetY, (void *)&LabelMenuRowHeight, (void *)&DialogX, (void *)&StartMenuGetWidth, (void *)&LabelMenuOpenTicks,
  (void *)&LabelMenuCloseTicks, (void *)&DialogDepth, (void *)&DialogOpenSound, (void *)&DialogCloseSound, (void *)&MenuCancelSoundDefault,
  (void *)&MenuErrorSoundDefault, (void *)&DialogSelectSound, (void *)&MenuCursorSoundDefault, (void *)&LabelMenuTransform
};
#pragma pop

PORT_C_BEGIN
extern char DialogAnswerDraw[];
PORT_C_END
#pragma push
#pragma force_active on
PORT_SECTION(".data") void *lbl_802969A8[21] = {
  NULL, NULL, (void *)&MenuItemMessageDefault, (void *)&StartRow2Label, (void *)&MenuItemHelpDefault, (void *)&MenuItemHelpMessage,
  (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&MenuItemStateDefault, (void *)&DialogDefaultState, (void *)&DialogAnswerDraw,
  (void *)&StartRow2Pick, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop,
  (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)&LabelMenuItemBegin, (void *)&LabelMenuItemColour
};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void *lbl_802969FC[21] = {
  NULL, NULL, (void *)&MenuItemMessageDefault, (void *)&StartRowLabel, (void *)&MenuItemHelpDefault, (void *)&MenuItemHelpMessage,
  (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&MenuItemStateDefault, (void *)&DialogDefaultState, (void *)&DialogAnswerDraw,
  (void *)&StartRowPick, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop,
  (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)&LabelMenuItemBegin, (void *)&LabelMenuItemColour
};
#pragma pop

#pragma push
#pragma force_active on
// the debug menu
PORT_SECTION(".data") void *lbl_80296A50[34] = {
  NULL, NULL, (void *)&DebugTitleMenuTitle, (void *)&MenuOpensWithoutCursor, (void *)&DebugTitleMenuDraw, (void *)&MenuOpenedNop,
  (void *)&MenuClosedNop, (void *)&MenuPlaceItemsNop, (void *)&DebugTitleMenuCancel, (void *)&DebugTitleMenuNextRank, (void *)&MenuPressZNop,
  (void *)&MenuPressStartNop, (void *)&DebugTitleMenuDrawCursor, (void *)&MenuMoveCursor, (void *)&MenuPassLeftRight, (void *)&MenuShowCursorOnInput,
  (void *)&MenuHandleButtons, (void *)&MenuGetItem, (void *)&MenuItemsXDefault, (void *)&MenuItemsYDefault, (void *)&DebugTitleMenuGetWidth,
  (void *)&MenuHeightDefault, (void *)&MenuRowHeightDefault, (void *)&DebugTitleMenuGetX, (void *)&DebugTitleMenuGetY, (void *)&MenuOpenTicksDefault,
  (void *)&MenuCloseTicksDefault, (void *)&MenuDepthDefault, (void *)&MenuOpenSoundDefault, (void *)&MenuCloseSoundDefault, (void *)&MenuCancelSoundDefault,
  (void *)&MenuErrorSoundDefault, (void *)&MenuSelectSoundDefault, (void *)&MenuCursorSoundDefault
};
#pragma pop

#pragma push
#pragma force_active on
// its rows by their texts: "shift memory card file"
PORT_SECTION(".data") void *lbl_80296AD8[19] = {
  NULL, NULL, (void *)&MenuItemMessageDefault, (void *)&DebugTitleShiftCardLabel, (void *)&MenuItemHelpDefault, (void *)&MenuItemHelpMessage,
  (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&MenuItemStateDefault, (void *)&MenuItemStateAt, (void *)&DebugTitleRowDraw,
  (void *)&DebugTitleShiftCardPick, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop,
  (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault
};
#pragma pop

#pragma push
#pragma force_active on
// "update"
PORT_SECTION(".data") void *lbl_80296B24[19] = {
  NULL, NULL, (void *)&MenuItemMessageDefault, (void *)&DebugTitleUpdateLabel, (void *)&MenuItemHelpDefault, (void *)&MenuItemHelpMessage,
  (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&MenuItemStateDefault, (void *)&MenuItemStateAt, (void *)&DebugTitleRowDraw,
  (void *)&DebugTitleUpdatePick, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop,
  (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault
};
#pragma pop

#pragma push
#pragma force_active on
// "import"
PORT_SECTION(".data") void *lbl_80296B70[19] = {
  NULL, NULL, (void *)&MenuItemMessageDefault, (void *)&DebugTitleImportLabel, (void *)&MenuItemHelpDefault, (void *)&MenuItemHelpMessage,
  (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&MenuItemStateDefault, (void *)&MenuItemStateAt, (void *)&DebugTitleRowDraw,
  (void *)&DebugTitleImportPick, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop,
  (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault
};
#pragma pop

#pragma push
#pragma force_active on
// "export"
PORT_SECTION(".data") void *lbl_80296BBC[19] = {
  NULL, NULL, (void *)&MenuItemMessageDefault, (void *)&DebugTitleExportLabel, (void *)&MenuItemHelpDefault, (void *)&MenuItemHelpMessage,
  (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&MenuItemStateDefault, (void *)&MenuItemStateAt, (void *)&DebugTitleRowDraw,
  (void *)&DebugTitleExportPick, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop,
  (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault
};
#pragma pop

#pragma push
#pragma force_active on
// "battle previewer"
PORT_SECTION(".data") void *lbl_80296C08[19] = {
  NULL, NULL, (void *)&MenuItemMessageDefault, (void *)&DebugTitlePreviewerLabel, (void *)&MenuItemHelpDefault, (void *)&MenuItemHelpMessage,
  (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&MenuItemStateDefault, (void *)&MenuItemStateAt, (void *)&DebugTitleRowDraw,
  (void *)&DebugTitlePreviewerPick, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop,
  (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault
};
#pragma pop

#pragma push
#pragma force_active on
// "production version"
PORT_SECTION(".data") void *lbl_80296C54[19] = {
  NULL, NULL, (void *)&MenuItemMessageDefault, (void *)&DebugTitleProductionLabel, (void *)&MenuItemHelpDefault, (void *)&MenuItemHelpMessage,
  (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&MenuItemStateDefault, (void *)&MenuItemStateAt, (void *)&DebugTitleRowDraw,
  (void *)&DebugTitleProductionPick, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop,
  (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault
};
#pragma pop

#pragma push
#pragma force_active on
// "filemenu"
PORT_SECTION(".data") void *lbl_80296CA0[19] = {
  NULL, NULL, (void *)&MenuItemMessageDefault, (void *)&DebugTitleFileMenuLabel, (void *)&MenuItemHelpDefault, (void *)&MenuItemHelpMessage,
  (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&MenuItemStateDefault, (void *)&MenuItemStateAt, (void *)&DebugTitleRowDraw,
  (void *)&DebugTitleFileMenuPick, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop,
  (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault
};
#pragma pop

#ifdef __MWERKS__
PORT_C_BEGIN
extern char DebugTitleChapterPick[];
PORT_C_END
#endif
#pragma push
#pragma force_active on
// the chapter
PORT_SECTION(".data") void *lbl_80296CEC[19] = {
  NULL, NULL, (void *)&MenuItemMessageDefault, (void *)&DebugTitleChapterLabel, (void *)&MenuItemHelpDefault, (void *)&MenuItemHelpMessage,
  (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&MenuItemStateDefault, (void *)&MenuItemStateAt, (void *)&DebugTitleChapterDraw,
  (void *)&DebugTitleChapterPick, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&DebugTitleChapterChange, (void *)&MenuItemIdleNop,
  (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault
};
#pragma pop

#pragma push
#pragma force_active on
// what all rows have in common
PORT_SECTION(".data") void *lbl_80296D38[20] = {
  NULL, NULL, (void *)&MenuItemMessageDefault, (void *)&MenuItemLabelDefault, (void *)&MenuItemHelpDefault, (void *)&MenuItemHelpMessage,
  (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&MenuItemStateDefault, (void *)&MenuItemStateAt, (void *)&DebugTitleRowDraw,
  (void *)&MenuItemPickDefault, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop,
  (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, NULL
};
#pragma pop
