#include "m2c/m2c_prelude.h"
#pragma push
#pragma cplusplus on
#include "game/debug/sce_viewer_menu.h"
#pragma pop
#include "game/event/face_ids.h"
#include "game/system/proc_commands.h"
#include "game/event/sprite.h"
#include "game/text/text_colors.h"
#include "game/event/rect_record.h"
#include "game/menu/menu_window_vtbl.h"
#include "game/menu/menu_vtables.h"
#include "game/event/face_work.h"
#include "game/debug/sce_viewer_work.h"
#include "game/native_vtbl.h"
#include "game/system/proc_record.h"
#include "game/system/pad_record.h"
#include "game/debug/sce_viewer_objects.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/menu/menu_model.h"
#include "game/proto/system_functions.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/map_functions.h"
#include "game/proto/menu_base_slots.h"
#include "game/proto/menu_providers.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/text_draw.h"
#include "game/proto/menu.h"
#include "game/proto/file_cache.h"
#include "game/proto/map_item_menus.h"
#include "game/proto/face.h"
#include "game/proto/arena.h"
#include "game/proto/rect.h"
#include "game/proto/sce_viewer.h"

// a debug screen: shows the pictures of s/rect.bin (E_Rect), the backgrounds of the event scenes and what stands in them

#ifdef PORT_GAME_SDK
int sprintf(char *, const char *, ...);
#endif
PORT_C_BEGIN
void RectSetRate(T_80109490 *PICTURE, f32 RATE);
// the text of the line of the menu that is drawn
extern char lbl_80339E60[];
PORT_C_END

#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
// the strings before those this file uses. the function itself is stripped, as the two below
static void tu_pool_lbl_8027ED98(const char **P) {
  P[0] = "\202\310\202\265";
  P[1] = "\203v\203\214\203C\203\204\201[";
  P[2] = "\202b\202o";
}
#pragma force_active on

#ifdef __MWERKS__
PORT_C_BEGIN
extern void *SCE_CYCLE_TIME_LINE;
extern void *SCE_BACK_CONTRAST_LINE;
extern void *SCE_FACE_CONTRAST_LINE;
extern void *SCE_EFFECT_LINE;
extern void *lbl_8029ACAC[];
extern void *lbl_8029AD38[];
extern void *lbl_8029AD8C[];
extern void *lbl_8029ADE0[];
extern void *lbl_8029AE34[];
PORT_C_END
#endif
PORT_SECTION(".data") void *SCE_MENU_LINES[5] = {&SCE_CYCLE_TIME_LINE, &SCE_BACK_CONTRAST_LINE, &SCE_FACE_CONTRAST_LINE, &SCE_EFFECT_LINE, NULL};

void SceViewerCloseFaces(SceneViewerProc *PROC);
void SceViewerUpdate(SceneViewerProc *PROC);
void SceViewerDraw(SceneViewerProc *PROC);
void SceViewerNextPicture(SceneViewerProc *PROC);
void SceViewerShowPicture(SceneViewerProc *PROC);

PORT_SECTION(".data") ProcWord SCE_VIEWER_SCRIPT[28] = {
  0x00002003, (ProcWord)"E_SceViewer",
  0x00032102, 0x000001F4,
  0x00001104,
  0x0000200F, (ProcWord)&MapViewHold,
  0x00002005, (ProcWord)&SceViewerDraw,
  0x00002102, 0x00000000,
  // the next picture
  0x00001001,
  0x0000200F, (ProcWord)&SceViewerShowPicture,
  0x0000201A, (ProcWord)&SceViewerUpdate,
  0x0000200F, (ProcWord)&SceViewerNextPicture,
  0x0000100C,
  // SCENE_VIEWER_END
  0x00631001,
  0x0000200F, (ProcWord)&SceViewerCloseFaces,
  0x0000200F, (ProcWord)&MapViewRelease,
  0x00022102, 0x000001F4,
  0x00001104,
  0x00000000
};
#define SCENE_VIEWER_END 99
// the picture to show next that ends the viewer
#define NO_PICTURE 9999

static inline void list_pictures(SceneViewerProc *PROC, Hdr80375060 *FILE_DATA) {
  s32 i;
  PROC->W.COUNT = ModuleCountSymbols(FILE_DATA);
  PROC->W.NAMES = (char **)ArenaAllocPlain(PROC->W.COUNT * sizeof(char *));
  for (i = 0; i < PROC->W.COUNT; i++) {
    PROC->W.NAMES[i] = (char *)ModuleGetSymbolName(FILE_DATA, i);
  }
}

void SceViewerOpen(void *PARENT) {
  SceneViewerProc *PROC;

  PROC = PROC_VIEW_OF(SceneViewerProc, ProcStartBlocking(SCE_VIEWER_SCRIPT, (Proc802B0BB8 *)PARENT));
  list_pictures(PROC, (Hdr80375060 *)CacheLoad("s/rect.bin"));
  PROC->W.CURRENT = 0;
  PROC->W.SELECTED = 0;
  PROC->W.MENU_HIDDEN = 0;
  PROC->W.PREVIEW_ACTIVE = 0;
  PROC->W.RIGHT = 0;
  PROC->W.LEFT = 0;
}

// a large face has an id like FID_L_IKE
static inline u8 is_large_face(SpriteInfo *FACE) {
  u8 IS_LARGE = 0;
  if (PORT_BPTR(char, FACE->ID)[3] == PORT_BPTR(char, FACE->ID)[5] && PORT_BPTR(char, FACE->ID)[4] == 'L') {
    IS_LARGE = 1;
  }
  return IS_LARGE;
}

// any of the large faces
static inline const char *random_face(void) {
  SpriteInfo *ROWS;
  s32 COUNT;
  s32 i;
  s32 j;
  ROWS = (SpriteInfo *)FaceGetRows();
  COUNT = 0;
  for (i = 0; i < FaceGetRowCount(); i++) {
    if (is_large_face(&ROWS[i])) {
      COUNT++;
    }
  }
  COUNT = GetRnd(COUNT);
  for (j = 0; j < FaceGetRowCount(); j++) {
    if (is_large_face(&ROWS[j]) && --COUNT == 0) {
      return PORT_BPTR(char, ROWS[j].ID);
    }
  }
  return NULL;
}

// ends the two faces beside the picture, or shows two others
#pragma push
#pragma use_lmw_stmw on
void SceViewerCloseFaces(SceneViewerProc *PROC) {
  if (PROC->W.PREVIEW_ACTIVE == 0) {
    return;
  }
  PROC->W.PREVIEW_ACTIVE = !PROC->W.PREVIEW_ACTIVE;
  if (PROC->W.PREVIEW_ACTIVE) {
    PROC->W.LEFT = FaceOpenInSlot(0, random_face(), 204, 296, FACE_MOUTH_CLOSED | FACE_MIRRORED, NULL, (uptr)PROC);
    PROC->W.RIGHT = FaceOpenInSlot(1, random_face(), 404, 296, FACE_MOUTH_CLOSED, NULL, (uptr)PROC);
    PROC->W.LEFT->W.ALPHA = 255;
    PROC->W.RIGHT->W.ALPHA = 255;
  } else {
    FaceCloseSlot(0);
    FaceCloseSlot(1);
    PROC->W.RIGHT = 0;
    PROC->W.LEFT = 0;
  }
}
#pragma pop

static inline void step_picture(SceneViewerProc *PROC, s32 STEP) {
  PROC->W.SELECTED = PROC->W.CURRENT + STEP;
  PROC->W.SELECTED %= PROC->W.COUNT;
  ProcWake(PROC_OF(PROC));
}

static inline u8 is_middle_row(s32 ROW) {
  if (ROW == 8) {
    return 1;
  }
  return 0;
}

static inline void draw_line(SceneViewerProc *PROC, char *TEXT, f32 Y) {
  Gfx2DBeginDraw(7);
  Gfx2DSetDrawAlpha(PROC->W.HUD_TIMER);
  Gfx2DSetTextPosition(16.0f, Y);
  Gfx2DSetText(TEXT);
  Gfx2DEndDraw();
}

static inline void draw_hint(s32 X, s32 Y, const char *TEXT) {
  TextQueueStyled(X, Y, TEXT_WHITE, 0, 1, TEXT, 1.0f, 0.0f);
}

// the stick moves the picture, l and r change its size and the c stick turns it, z makes all that slower and shows the numbers.
// up and down go to the next picture, b with z leaves, x hides the list, y shows two faces and a opens the menu
#pragma push
#pragma use_lmw_stmw on
void SceViewerUpdate(SceneViewerProc *PROC) {
  // INDEX at function scope keeps i in its register
  s32 INDEX;
  s32 Y;
  f32 SPEED;
  Pad802F9918 *PAD;
  s32 i;
  char TEXT[0x40];

  SPEED = 1.0f;
  if (PLAYER_PAD->held & PAD_KEY_Z) {
    SPEED = 0.1f;
  }
  SCE_PICTURE->W.X -= SPEED * (f32)PLAYER_PAD->status->stickX / 8.0f;
  SCE_PICTURE->W.Y += SPEED * (f32)PLAYER_PAD->status->stickY / 8.0f;
  SCE_PICTURE->W.SX -= SPEED * (f32)(u8)PLAYER_PAD->status->triggerLeft / 5000.0f;
  SCE_PICTURE->W.SX += SPEED * (f32)(u8)PLAYER_PAD->status->triggerRight / 5000.0f;
  if (SCE_PICTURE->W.SX < 0.2f) {
    SCE_PICTURE->W.SX = 0.2f;
  }
  SCE_PICTURE->W.SY = SCE_PICTURE->W.SX;
  SCE_PICTURE->W.ANGLE += SPEED * (f32)PLAYER_PAD->status->substickX / 16.0f;
  if (PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held) & PAD_KEY_START) {
    SCE_PICTURE->W.Z = 0.0f;
    SCE_PICTURE->W.Y = 0.0f;
    SCE_PICTURE->W.X = 0.0f;
    SCE_PICTURE->W.SY = 1.0f;
    SCE_PICTURE->W.SX = 1.0f;
    SCE_PICTURE->W.ANGLE = 0.0f;
    RectCenter(SCE_PICTURE);
  }
  // the numbers fade away when z is released
  PROC->W.HUD_TIMER--;
  if (PROC->W.HUD_TIMER < 0) {
    PROC->W.HUD_TIMER = 0;
  }
  if (PLAYER_PAD->held & PAD_KEY_Z) {
    PROC->W.HUD_TIMER = 255;
  }
  if (PROC->W.HUD_TIMER != 0) {
    Gfx2DStateBegin();
    Gfx2DStateTransform(0.0f, 0.0f, 0.0f, 1.0f);
    Gfx2DStateTexture(0, 0x13);
    Gfx2DStateEnd();
    sprintf(TEXT, "X=%4d  Y=%4d", (s32)SCE_PICTURE->W.X, (s32)SCE_PICTURE->W.Y);
    draw_line(PROC, TEXT, 16.0f);
    sprintf(TEXT, "Scale=%3d%%", (s32)(100.0f * SCE_PICTURE->W.SX));
    draw_line(PROC, TEXT, 40.0f);
    sprintf(TEXT, "RZ=%3d", (s32)SCE_PICTURE->W.ANGLE);
    draw_line(PROC, TEXT, 64.0f);
    Gfx2DStateBegin();
    Gfx2DStateTransform(0.0f, 0.0f, 10.0f, 1.0f);
    Gfx2DStateTexture(0, 0x10);
    Gfx2DStateEnd();
    Gfx2DBeginDraw(1);
    Gfx2DSetRect(16.0f, 16.0f, 144.0f, 72.0f);
    Gfx2DSetColor(0, 0, 0, PROC->W.HUD_TIMER);
    Gfx2DEndDraw();
  }
  PAD = PLAYER_PAD;
  if (PAD->trig & (PAD_KEY_UP | PAD_KEY_LEFT)) {
    PROC->W.SELECTED = PROC->W.CURRENT + PROC->W.COUNT + -1;
    PROC->W.SELECTED %= PROC->W.COUNT;
    ProcWake(PROC_OF(PROC));
  } else if (PAD->trig & (PAD_KEY_DOWN | PAD_KEY_RIGHT)) {
    step_picture(PROC, 1);
  } else if ((PAD->held & (PAD_KEY_B | PAD_KEY_Z)) == (PAD_KEY_B | PAD_KEY_Z)) {
    PROC->W.SELECTED = NO_PICTURE;
    ProcWake(PROC_OF(PROC));
  } else {
    if (PAD->held & (PAD->prev ^ PAD->held) & PAD_KEY_X) {
      PROC->W.MENU_HIDDEN++;
    }
    if (PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held) & PAD_KEY_Y) {
      PROC->W.PREVIEW_ACTIVE = PROC->W.PREVIEW_ACTIVE == 0;
      if (PROC->W.PREVIEW_ACTIVE != 0) {
        PROC->W.LEFT = FaceOpenInSlot(0, random_face(), 204, 296, FACE_MOUTH_CLOSED | FACE_MIRRORED, NULL, (uptr)PROC);
        PROC->W.RIGHT = FaceOpenInSlot(1, random_face(), 404, 296, FACE_MOUTH_CLOSED, NULL, (uptr)PROC_OF(PROC));
        PROC->W.LEFT->W.ALPHA = 255;
        PROC->W.RIGHT->W.ALPHA = 255;
      } else {
        FaceCloseSlot(0);
        FaceCloseSlot(1);
        PROC->W.RIGHT = NULL;
        PROC->W.LEFT = NULL;
      }
    }
    if (PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held) & PAD_KEY_A) {
      MenuOpen(&SCE_MENU, PROC_OF(PROC), 0);
      return;
    }
  }
  if (!(PROC->W.MENU_HIDDEN & 1)) {
    Gfx2DStateBegin();
    Gfx2DStateTransform(0.0f, 0.0f, 0.0f, 1.0f);
    Gfx2DStateTexture(0, 0x13);
    Gfx2DStateEnd();
    // 18 names around the picture that shows, without the "RID_" in front
    for (i = 0, Y = 16; i < 18; i++, Y += 24) {
      u8 COLOR = is_middle_row(i);
      INDEX = PROC->W.CURRENT - 8;
      INDEX += i;
      INDEX = (PROC->W.COUNT + INDEX) % PROC->W.COUNT;
      TextQueueStyled(360, Y, COLOR, 0, 1, "(%03d/%03d)%s", 1.0f, 0.0f, INDEX + 1, PROC->W.COUNT, PROC->W.NAMES[INDEX] + 4);
    }
    draw_hint(224, 320, "#P027Menu");
    draw_hint(224, 344, "#P02AFace");
    draw_hint(224, 368, "#P02BTglDisplay");
    draw_hint(224, 392, "#P032InitPosition");
    draw_hint(200, 416, "#P033#P034+#P028End");
    draw_hint(80, 320, "#P02CMove");
    draw_hint(56, 344, "#P02F#P030Enlarge");
    draw_hint(56, 368, "#P02D#P02EShrink");
    draw_hint(80, 392, "#P029Rotate");
    draw_hint(56, 416, "#P033#P034Adjust");
    Gfx2DStateBegin();
    Gfx2DStateTransform(0.0f, 0.0f, 10.0f, 1.0f);
    Gfx2DStateTexture(0, 0x10);
    Gfx2DStateEnd();
    Gfx2DBeginDraw(1);
    Gfx2DSetRect(352.0f, 0.0f, 608.0f, 480.0f);
    Gfx2DSetColor(0, 0, 0, 180);
    Gfx2DSetDrawDepth(8.0f);
    Gfx2DEndDraw();
  }
}
#pragma pop

// how dark a scene makes the face of whoever doesn't speak
#define SILENT_FACE 77

// the two faces speak in turn
void SceViewerDraw(SceneViewerProc *PROC) {
  if (SCE_PICTURE != NULL) {
    RectSetBlend(SCE_PICTURE, RectGetBlend(SCE_PICTURE));
  }
  if (PROC->W.LEFT != NULL) {
    if ((s32)(GameGetTicks() & 0x1FF) < 0x100) {
      PROC->W.LEFT->W.BRIGHTNESS = RectGetFaceBrightness(SCE_PICTURE);
      PROC->W.RIGHT->W.BRIGHTNESS = RectGetFaceBrightness(SCE_PICTURE) - SILENT_FACE;
      return;
    }
    PROC->W.LEFT->W.BRIGHTNESS = RectGetFaceBrightness(SCE_PICTURE) - SILENT_FACE;
    PROC->W.RIGHT->W.BRIGHTNESS = RectGetFaceBrightness(SCE_PICTURE);
  }
}

void SceViewerNextPicture(SceneViewerProc *PROC) {
  RectKill(PROC->W.NAMES[PROC->W.CURRENT]);
  SCE_PICTURE = NULL;
  if (PROC->W.SELECTED == NO_PICTURE) {
    ProcGoto(PROC_OF(PROC), SCENE_VIEWER_END);
    return;
  }
  PROC->W.CURRENT = PROC->W.SELECTED;
}

void SceViewerShowPicture(SceneViewerProc *PROC) {
  SCE_PICTURE = (T_80109490 *)RectOpen((sptr)PROC->W.NAMES[PROC->W.CURRENT], NULL);
}

// the static objects of the menu
PORT_C_ENTRY void SceViewerInitStatics(void) {
#ifdef __MWERKS__
  SCE_MENU.vt = MENU_VTABLE8028E500(__vt__9V8028E500);
  SCE_MENU.vt = lbl_802905FC;
  SCE_CYCLE_TIME_LINE = lbl_8029AE34;
  SCE_BACK_CONTRAST_LINE = lbl_8029ADE0;
  SCE_FACE_CONTRAST_LINE = lbl_8029AD8C;
  SCE_EFFECT_LINE = lbl_8029AD38;
  SCE_MENU.a = SCE_MENU_LINES;
  SCE_MENU.vt = lbl_8029ACAC;
#else
  port_init_scene_viewer_menu();
#endif
}

// its .ctors entry belongs to this unit
PORT_CTOR_ENTRY static void *const SceViewerInitStatics__ctor = (void *)SceViewerInitStatics;

// the menu of the viewer: its place, the height of a row, and four lines. left and right change their values
#pragma force_active off
static void tu_pool_lbl_8027ED98_MENU(const char **P) {
  P[0] = "DefaultMenu";
  P[1] = "SFX_SYS_CANCEL1";
  P[2] = "SFX_SYS_MISS1";
  P[3] = "SFX_SYS_SELECT1";
  P[4] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
}
#pragma force_active on

s32 SceMenuGetX(void) {
  return 360;
}

s32 SceMenuGetY(void) {
  return 296;
}

s32 SceMenuGetRowHeight(void) {
  return 22;
}

#pragma push
#pragma cplusplus on
extern "C" {
void SceMenuDraw(Menu802905FC *MENU, MenuProc *CONTROL) {
  MENU->v32(CONTROL);
}
}
#pragma pop

char *SceEffectGetText(void) {
  sprintf(lbl_80339E60, "#Oeffect     %3d", RectGetOpening(SCE_PICTURE));
  return lbl_80339E60;
}

// "the kind of 2d weather"
const char *SceEffectGetHelp(void) {
  return "\223V\213C2D\202\314\216\355\227\336";
}

#pragma force_active off
static void tu_pool_lbl_8027ED98_ITEM(const char **P) {
  P[0] = "N/A";
  P[1] = "DefaultMenuItem";
}
#pragma force_active on

s32 SceEffectChange(void) {
  s32 VALUE = RectGetOpening(SCE_PICTURE);

  if (PLAYER_PAD->rep & PAD_ANY_LEFT) {
    VALUE--;
  }
  if (PLAYER_PAD->rep & PAD_ANY_RIGHT) {
    VALUE++;
  }
  if (VALUE > 255) {
    VALUE = 255;
  }
  if (VALUE < 0) {
    VALUE = 0;
  }
  RectSetOpening(SCE_PICTURE, VALUE);
  return 0;
}

char *SceFaceContrastGetText(void) {
  sprintf(lbl_80339E60, "#Ofacecont   %3d", RectGetFaceBrightness(SCE_PICTURE));
  return lbl_80339E60;
}

// "the contrast of the face"
const char *SceFaceContrastGetHelp(void) {
  return "\203t\203F\203C\203X\202\314\203R\203\223\203g\203\211\203X\203g";
}

s32 SceFaceContrastChange(void) {
  s32 VALUE = RectGetFaceBrightness(SCE_PICTURE);

  if (PLAYER_PAD->rep & PAD_ANY_LEFT) {
    VALUE--;
  }
  if (PLAYER_PAD->rep & PAD_ANY_RIGHT) {
    VALUE++;
  }
  if (VALUE > 255) {
    VALUE = 255;
  }
  if (VALUE < 0) {
    VALUE = 0;
  }
  RectSetFaceBrightness(SCE_PICTURE, VALUE);
  return 0;
}

char *SceBackContrastGetText(void) {
  sprintf(lbl_80339E60, "#Obackcont   %3d", RectGetBlend(SCE_PICTURE));
  return lbl_80339E60;
}

// "the contrast of the background"
const char *SceBackContrastGetHelp(void) {
  return "\224w\214i\202\314\203R\203\223\203g\203\211\203X\203g";
}

s32 SceBackContrastChange(void) {
  s32 VALUE = RectGetBlend(SCE_PICTURE);

  if (PLAYER_PAD->rep & PAD_ANY_LEFT) {
    VALUE--;
  }
  if (PLAYER_PAD->rep & PAD_ANY_RIGHT) {
    VALUE++;
  }
  if (VALUE > 255) {
    VALUE = 255;
  }
  if (VALUE < 0) {
    VALUE = 0;
  }
  RectSetBlend(SCE_PICTURE, VALUE);
  return 0;
}

char *SceCycleTimeGetText(void) {
  sprintf(lbl_80339E60, "#Ocycletime  %4.2f", RectGetRate(SCE_PICTURE));
  return lbl_80339E60;
}

// "the seconds until the animation has gone around once"
u8 *SceCycleTimeGetHelp(void) {
  return ((u8 *)"\203A\203j\203\201\201[\203V\203\207\203\223\202\2521\216\374\202\267\202\351\202\314\202\311\202\251\202\251\202\351\225b\220\224");
}

s32 SceCycleTimeChange(void) {
  f32 SECONDS;
  s32 PRESSED;

  SECONDS = RectGetRate(SCE_PICTURE);
  PRESSED = PLAYER_PAD->rep;
  if (PRESSED & PAD_ANY_LEFT) {
    SECONDS -= 0.05f;
  }
  if (PRESSED & PAD_ANY_RIGHT) {
    SECONDS += 0.05f;
  }
  if (SECONDS > 10.0f) {
    SECONDS = 10.0f;
  }
  if (SECONDS < 0.05f) {
    SECONDS = 0.05f;
  }
  RectSetRate(SCE_PICTURE, SECONDS);
  return 0;
}

// the native tables of the menu and its lines
PORT_C_BEGIN
#ifdef __MWERKS__
extern char LabelMenuDrawCursor[];
#endif
PORT_C_END
PORT_SECTION(".data") void *lbl_8029ACAC[35] = {
  NULL, NULL, &MenuTitleDefault, &MenuOpensWithoutCursor, &SceMenuDraw, &CommandMenuOpened, &CommandMenuClosed, &LabelMenuPlaceWindow, &MenuCancel,
  &MenuToggleHelp, &MenuPressZNop, &MenuPressStartNop, &LabelMenuDrawCursor, &MenuMoveCursor, &MenuPassLeftRight, &MenuShowCursorOnInput, &MenuHandleButtons,
  &MenuGetItem, &CommandMenuItemsX, &CommandMenuItemsY, &CommandMenuWidth, &MenuHeightDefault, &SceMenuGetRowHeight, &SceMenuGetX, &SceMenuGetY,
  &LabelMenuOpenTicks, &LabelMenuCloseTicks, &MenuDepthDefault, &MenuOpenSoundDefault, &MenuCloseSoundDefault, &MenuCancelSoundDefault, &MenuErrorSoundDefault, &MenuSelectSoundDefault,
  &MenuCursorSoundDefault, &LabelMenuTransform
};

PORT_SECTION(".data") void *lbl_8029AD38[21] = {
  NULL, NULL, &MenuItemMessageDefault, &SceEffectGetText, &SceEffectGetHelp, &MenuItemHelpMessage, &MenuItemTextDefault, &MenuItemIconDefault, &MenuItemStateDefault,
  &MenuItemStateAt, &LabelMenuItemDraw, &MenuItemPickDefault, &MenuItemPressXNop, &MenuItemPressZNop, &SceEffectChange, &MenuItemIdleNop, &MenuItemEnterNop,
  &MenuItemLeaveNop, &MenuItemSlotDefault, &LabelMenuItemBegin, &LabelMenuItemColour
};

PORT_SECTION(".data") void *lbl_8029AD8C[21] = {
  NULL, NULL, &MenuItemMessageDefault, &SceFaceContrastGetText, &SceFaceContrastGetHelp, &MenuItemHelpMessage, &MenuItemTextDefault, &MenuItemIconDefault, &MenuItemStateDefault,
  &MenuItemStateAt, &LabelMenuItemDraw, &MenuItemPickDefault, &MenuItemPressXNop, &MenuItemPressZNop, &SceFaceContrastChange, &MenuItemIdleNop, &MenuItemEnterNop,
  &MenuItemLeaveNop, &MenuItemSlotDefault, &LabelMenuItemBegin, &LabelMenuItemColour
};

PORT_SECTION(".data") void *lbl_8029ADE0[21] = {
  NULL, NULL, &MenuItemMessageDefault, &SceBackContrastGetText, &SceBackContrastGetHelp, &MenuItemHelpMessage, &MenuItemTextDefault, &MenuItemIconDefault, &MenuItemStateDefault,
  &MenuItemStateAt, &LabelMenuItemDraw, &MenuItemPickDefault, &MenuItemPressXNop, &MenuItemPressZNop, &SceBackContrastChange, &MenuItemIdleNop, &MenuItemEnterNop,
  &MenuItemLeaveNop, &MenuItemSlotDefault, &LabelMenuItemBegin, &LabelMenuItemColour
};

PORT_SECTION(".data") void *lbl_8029AE34[21] = {
  NULL, NULL, &MenuItemMessageDefault, &SceCycleTimeGetText, &SceCycleTimeGetHelp, &MenuItemHelpMessage, &MenuItemTextDefault, &MenuItemIconDefault, &MenuItemStateDefault,
  &MenuItemStateAt, &LabelMenuItemDraw, &MenuItemPickDefault, &MenuItemPressXNop, &MenuItemPressZNop, &SceCycleTimeChange, &MenuItemIdleNop, &MenuItemEnterNop,
  &MenuItemLeaveNop, &MenuItemSlotDefault, &LabelMenuItemBegin, &LabelMenuItemColour
};
