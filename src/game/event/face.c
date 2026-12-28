#include "m2c/m2c_prelude.h"
#include "game/port_wide.h"
#pragma push
#pragma cplusplus on
#include "game/event/face_test_menu.h"
#pragma pop
#include "game/event/face_test_face.h"
#include "game/native_vtbl.h"
#include "game/system/proc_record.h"
#include "game/proto/menu_and_prompt_slots.h"
#include "game/window_and_item_vtbl.h"

#ifdef __MWERKS__
#define STRING_AT_80275488(N) (lbl_80275488 + (N))
#else
PORT_C_BEGIN
extern char lbl_80275542[];
PORT_C_END
#define STRING_AT_80275488(N) (lbl_80275542 + ((N) - 0xBA))
#endif
#define STR_FACE_DUMMY STRING_AT_80275488(0xEF)
#define STR_ZOOM STRING_AT_80275488(0xF9)
#define STR_FACE_TITANIA STRING_AT_80275488(0x105)
#define STR_FACE_DATA STRING_AT_80275488(0x110)
#define STR_FACE_FOLDER STRING_AT_80275488(0x122)
// the entries of the debug menu: a wink of the right and of the left eye, eyes held closed, half open and open, blinking
#define STR_WINK_RIGHT STRING_AT_80275488(0x17E)
#define STR_WINK_LEFT STRING_AT_80275488(0x189)
#define STR_EYES_CLOSED STRING_AT_80275488(0x194)
#define STR_EYES_HALF_OPEN STRING_AT_80275488(0x1A3)
#define STR_EYES_OPEN STRING_AT_80275488(0x1B4)
#define STR_BLINK STRING_AT_80275488(0x1C3)

#include "game/system/ease_types.h"
#include "game/event/face_ids.h"
#include "game/menu/menu_vtables.h"
#include "game/gfx/gfx2d_actions.h"
#include "game/menu/menu_item_work.h"
#include "game/menu/menu_work.h"
#include "game/event/face_fader_work.h"
#include "game/event/face_zoom_work.h"
#include "game/event/face_eyes_work.h"
#include "game/event/face_mouth_work.h"
#include "game/event/face_shade_work.h"
#include "game/event/face_fade_out_work.h"
#include "game/event/face_fade_in_work.h"
#include "game/event/face_slide_work.h"
#include "game/event/face_slot_owner_work.h"
#include "game/event/face_work.h"
#include "game/gfx/texture_palette.h"
#include "game/proto/proc.h"
#include "game/proto/system_functions.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/text_functions.h"
#include "game/port_rng_trace.h"
#include "game/proto/ident_base.h"
#include "game/proto/Prim2D.h"
#include "game/proto/file_cache.h"
#include "game/proto/face.h"
#include "game/proto/face_files.h"
#include "game/event/sprite.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/event/face_fader_script.h"
#include "game/system/pad_record.h"
#pragma force_active off

// the faces of the units: the conversations, the unit window and the menus open them here. a face is a process of its own (E_Face)
// that draws its picture, with a process below it for the mouth and one for the eyes. facedata.bin has a row for each face: its
// file, the name of the person and where the mouth and the eyes are. FaceNull is a face the caller draws itself, with StillFaceDraw.
// the rest are a debug menu to look at the faces (FaceTestMenuOpen) and what fades and slides them

extern void * lbl_80292CA8[];
extern ProcWord lbl_80292CD0[];

/* tu file FaceTestMouthDraw */
#pragma push
#pragma cplusplus on
#include "game/proto/menu.h"
#include "game/proto/system_functions.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/text_functions.h"
extern "C" void FaceDrawEye(FaceEyesProc *EYES, s32 LID, s32 EYE);
extern "C" {
extern char lbl_802754FD[];
extern char lbl_8027550A[];
}
#pragma force_active on
// draws the entry of the debug menu for the kind of mouth, normal or strong
#ifdef __MWERKS__
extern "C" inline void FaceTestMouthDraw(Item80292FE8 *UNUSED, MenuProc *MENU, MenuItemProc *ITEM) {
#else
PORT_C_ENTRY void FaceTestMouthDraw(struct Item80292FE8 *UNUSED, MenuProc *MENU, MenuItemProc *ITEM) {
#endif
  char *TEXTS[2] = {lbl_802754FD, lbl_8027550A};
  s32 STRONG;

  STRONG = 0;
  if (lbl_80375750->W.FLAGS & FACE_STRONG_MOUTH) {
    STRONG = 1;
  }
  Gfx2DStateBegin();
  Gfx2DStateTransform(MENU->W.X, MENU->W.Y, 0.0f, 1.0f);
  Gfx2DStateTexture((Gfx2DWords8 *)NULL, 3);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(5);
  Gfx2DSetTextPosition(ITEM->W.X, ITEM->W.Y);
  Gfx2DSetText(TEXTS[STRONG]);
  Gfx2DSetScale(0.6666667f);
  if (ITEM->W.SELECTED != 0) {
    Gfx2DSetTopColor(0xFF, 0xFF, 0, 0xFF);
  }
  if (ITEM->W.STATE == MENU_ITEM_GREY) {
    Gfx2DSetTopColor(0, 0, 0, 0xFF);
  }
  Gfx2DEndDraw();
}
#pragma pop

/* tu file FaceFaderTick */
#pragma push
#pragma force_active on
// the tick of E_FaceFader
void FaceFaderTick(SpriteFadeProc *FADE) {
  FADE->W.FRAME = FADE->W.FRAME + 1;
  FADE->W.SPRITE->W.ALPHA = Ease(EASE_LINEAR, (f32)FADE->W.FROM_ALPHA, (f32)FADE->W.TO_ALPHA, (f32)FADE->W.FRAME, (f32)FADE->W.DURATION);
}
#pragma pop

/* tu file FaceSetPlace */
#pragma push
#include "game/event/talk_face_places.h"

#pragma force_active on
// puts a face at one of the ten places of a conversation, with the flags of the place. below 0 it stays where it is
void FaceSetPlace(void *FACE, s8 PLACE) {
  if (PLACE >= 0) {
    ((FaceProc *)FACE)->W.PLACE = PLACE;
    ((FaceProc *)FACE)->W.X = TALK_FACE_PLACES[PLACE].X;
    ((FaceProc *)FACE)->W.Y = TALK_FACE_PLACES[PLACE].Y;
    ((FaceProc *)FACE)->W.FLAGS |= (s16)TALK_FACE_PLACES[PLACE].FLAGS;
  }
}
#pragma pop

/* tu file FaceGetByPlace */
#pragma push
#include "game/event/face_slots.h"

#pragma force_active on
// the face at a place of a conversation, NULL when nobody is there
#ifdef __MWERKS__
u8 *FaceGetByPlace(s8 PLACE) {
  s32 i;
  if (PLACE < 0) {
    return NULL;
  }
  for (i = 0; i < FACES; i++) {
    if (((u8 **)lbl_8031C700)[i] != NULL && PLACE == (s8)((u8 **)lbl_8031C700)[i][0x43]) {
      return ((u8 **)lbl_8031C700)[i];
    }
  }
  return NULL;
}
#else
u8 *FaceGetByPlace(s8 PLACE) {
  s32 i;
  if (PLACE < 0) {
    return NULL;
  }
  for (i = 0; i < FACES; i++) {
    if (((u8 **)lbl_8031C700)[i] != NULL && PLACE == ((FaceProc *)lbl_8031C700[i])->W.PLACE) {
      return ((u8 **)lbl_8031C700)[i];
    }
  }
  return NULL;
}
#endif
#pragma pop

/* tu file FaceUseSmallPicture */
#pragma push
PORT_C_BEGIN
extern char lbl_80275488[];
PORT_C_END

#pragma force_active on
// what comes next on the flat layer is the small picture in the file of a face
void FaceUseSmallPicture(void *KEY, s32 DRAW_FLAGS) {
  void *DATA;
  s32 PICTURE;

  DATA = IdentFind((const char *)KEY);
  DATA = DATA ? DATA : IdentFind(STR_FACE_DUMMY);
  PICTURE = PORT_RD16(u16, ((SpriteInfo *)DATA)->SMALL_PICTURE);
  if (PICTURE == 0xFFFF) {
    PICTURE = 0;
  }
  Gfx2DStatePalettePicture(FaceLoad(KEY), PICTURE, 0, DRAW_FLAGS);
  FaceRelease(KEY);
}
#pragma pop

/* tu file FaceZoomTestTick */
#pragma push
#ifdef PORT_GAME_SDK
int sprintf(char *, const char *, ...);
#endif

#pragma force_active on
// the tick of a debug screen that shows a face in any size, up and down change it. b goes back
void FaceZoomTestTick(FaceZoomProc *TEST) {

  char TEXT[0x100];
  u32 SLOT;

  if (PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held) & PAD_ANY_UP) {
    TEST->W.SCALE += 0.1f;
  }
  if (PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held) & PAD_ANY_DOWN) {
    TEST->W.SCALE -= 0.1f;
  }
  sprintf(TEXT, STR_ZOOM, TEST->W.SCALE);
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 0.0f, 1.0f);
  Gfx2DStateTexture(0, 3);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(5);
  Gfx2DSetTextPosition(400.0f, 200.0f);
  Gfx2DSetText(TEXT);
  Gfx2DSetScale(0.6666667f);
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 0.0f, TEST->W.SCALE);
  Gfx2DStateEnd();
  StillFaceDraw((200.0f) / TEST->W.SCALE, 500.0f / TEST->W.SCALE, 0xFF, TEST->W.FACE);
  if (PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held) & PAD_KEY_B) {
    if (TEST->W.FACE != NULL) {
      SLOT = TEST->W.FACE->W.SLOT;
      if (lbl_8031C700[SLOT] != NULL) {
        ProcEnd((Proc802B0BB8 *)lbl_8031C700[SLOT]);
      }
      lbl_8031C700[SLOT] = NULL;
    }
    ProcWake((Proc802B0BB8 *)TEST);
  }
}
#pragma pop

/* tu file FaceZoomTestInit */
#pragma push
#pragma use_lmw_stmw on

void FaceEyesWinkRight(FaceEyesProc *EYES);
void FaceEyesWinkRightInit(FaceEyesProc *EYES);
void FaceEyesWinkLeft(FaceEyesProc *EYES);
void FaceEyesWinkLeftInit(FaceEyesProc *EYES);
void FaceEyesHoldOpen(FaceEyesProc *EYES);
void FaceEyesHoldHalfOpen(FaceEyesProc *EYES);
void FaceEyesHoldHalfOpenInit(FaceEyesProc *EYES);
void FaceEyesHoldClosed(FaceEyesProc *EYES);
void FaceEyesHoldClosedInit(FaceEyesProc *EYES);
PORT_C_ENTRY void FaceEyesBlink(FaceEyesProc *EYES);
void FaceEyesWait(FaceEyesProc *EYES);
void FaceEyesInit(FaceEyesProc *EYES);
void FaceMouthTick(FaceMouthProc *MOUTH);
void FaceMouthInit(FaceMouthProc *MOUTH);
void FaceShadeTick(FaceShadeProc *SHADE);
void FaceShadeInit(FaceShadeProc *SHADE);
void FaceFadeOutTick(FaceFadeOutProc *FADE);
void FaceFadeOutInit(FaceFadeOutProc *FADE);
void FaceFadeInTick(FaceFadeInProc *FADE);
void FaceFadeInInit(FaceFadeInProc *FADE);
void FaceSlideTick(FaceSlideProc *SLIDE);
void FaceDelayDeleteEnd(FaceSlotOwnerProc *OWNER);
void FaceEnd(FaceProc *FACE);
void FaceDraw(FaceProc *FACE);
PORT_C_BEGIN
extern char lbl_80275493[];
extern char lbl_8027549A[];
extern char lbl_802754AA[];
extern char lbl_802754B7[];
extern char lbl_802754C4[];
extern char lbl_802754D2[];
extern char lbl_802754E1[];
extern char lbl_802754EF[];
PORT_C_END
// E_FaceNull
static ProcWord lbl_80292B18[6] = {0x00002003, (ProcWord)lbl_80275488, 0x00002004, (ProcWord)&FaceEnd, 0x0000100B, 0};
// E_Face, FaceDelayDelete and E_FaceSlider
static ProcWord lbl_80292B30[20] = {
  0x00002003, (ProcWord)lbl_80275493, 0x00002004, (ProcWord)&FaceEnd, 0x0000201A, (ProcWord)&FaceDraw, 0,
  0x00002003, (ProcWord)lbl_8027549A, 0x00002004, (ProcWord)&FaceDelayDeleteEnd, 0x0000100A, 0x0000100B, 0,
  0x00002003, (ProcWord)lbl_802754AA, 0x0000100A, 0x0000201A, (ProcWord)&FaceSlideTick, 0
};
// E_FaceFadeIn, E_FaceFadeOut and E_FaceBriInOut
static ProcWord lbl_80292B80[24] = {
  0x00002003, (ProcWord)lbl_802754B7, 0x0000100A, 0x0000200F, (ProcWord)&FaceFadeInInit, 0x0000201A, (ProcWord)&FaceFadeInTick, 0,
  0x00002003, (ProcWord)lbl_802754C4, 0x0000100A, 0x0000200F, (ProcWord)&FaceFadeOutInit, 0x0000201A, (ProcWord)&FaceFadeOutTick, 0,
  0x00002003, (ProcWord)lbl_802754D2, 0x0000100A, 0x0000200F, (ProcWord)&FaceShadeInit, 0x0000201A, (ProcWord)&FaceShadeTick, 0
};
// E_FacePakCtrl, the mouth
static ProcWord lbl_80292BE0[7] = {0x00002003, (ProcWord)lbl_802754E1, 0x0000200F, (ProcWord)&FaceMouthInit, 0x0000201A, (ProcWord)&FaceMouthTick, 0};
// E_FaceEyeCtrl, the eyes. its labels are the EyeSequence
static ProcWord lbl_80292BFC[43] = {
  0x00002003, (ProcWord)lbl_802754EF, 0x00001001, 0x0000200F, (ProcWord)&FaceEyesInit,
  0x00011001, 0x0000201A, (ProcWord)&FaceEyesWait,
  0x00021001, 0x0000201A, (ProcWord)&FaceEyesBlink,
  0x00031001, 0x0000200F, (ProcWord)&FaceEyesHoldClosedInit, 0x00081001, 0x0000201A, (ProcWord)&FaceEyesHoldClosed, 0x0000201A, (ProcWord)&FaceEyesWait,
  0x00041001, 0x0000200F, (ProcWord)&FaceEyesHoldHalfOpenInit, 0x00091001, 0x0000201A, (ProcWord)&FaceEyesHoldHalfOpen, 0x0000201A, (ProcWord)&FaceEyesWait,
  0x00051001, 0x0000201A, (ProcWord)&FaceEyesHoldOpen, 0x0000201A, (ProcWord)&FaceEyesWait,
  0x00061001, 0x0000200F, (ProcWord)&FaceEyesWinkLeftInit, 0x0000201A, (ProcWord)&FaceEyesWinkLeft,
  0x00071001, 0x0000200F, (ProcWord)&FaceEyesWinkRightInit, 0x0000201A, (ProcWord)&FaceEyesWinkRight, 0
};

// the row of a face in facedata.bin, the one of FID_DUMMY for a face it doesn't know
static inline SpriteInfo *face_data(const char *KEY) {
  SpriteInfo *DATA = (SpriteInfo *)IdentFind(KEY);
  if (DATA != NULL) {
    return DATA;
  }
  return (SpriteInfo *)IdentFind(STR_FACE_DUMMY);
}

// the face gets the mouth its row names
static inline void take_mouth_of_data(FaceProc *FACE) {
  FACE->W.FLAGS |= FACE_MOUTH_OF_DATA;
  if (FACE->W.FLAGS & FACE_MOUTH_OF_DATA) {
    FACE->W.FLAGS &= ~(FACE_MOUTH_OF_DATA | FACE_STRONG_MOUTH);
    if (FACE->W.INFO->PLAIN_MOUTH == 0) {
      FACE->W.FLAGS |= FACE_STRONG_MOUTH;
    }
  }
}

static inline void begin_still_face(FaceProc *FACE, const char *KEY, s32 SLOT, s32 FLAGS) {
  FACE->W.INFO = face_data(KEY);
  FACE->W.SLOT = SLOT;
  FACE->W.FLAGS = FLAGS;
  FACE->W.BRIGHTNESS = 0xFF;
  FACE->W.ALPHA = 0;
  FACE->W.SCALE = 1.0f;
  FACE->W.F48 = 0.0f;
  take_mouth_of_data(FACE);
  FACE->W.PLACE = -1;
  ((FaceProc **)lbl_8031C700)[SLOT] = FACE;
  FACE->W.TEXTURE = FaceLoad(PORT_BPTR(char, FACE->W.INFO->ID));
}

// opens a face that nobody draws but the caller. NULL when all places are taken
static inline FaceProc *open_still_face(const char *KEY, s32 FLAGS) {
  s32 SLOT;
  s32 i;
  FaceProc *FACE;

  for (i = 0; i < FACES; i++) {
    if (((FaceProc **)lbl_8031C700)[i] == NULL) {
      SLOT = i;
      break;
    }
  }
  if (i == FACES) {
    return NULL;
  }
  if (((FaceProc **)lbl_8031C700)[SLOT] != NULL) {
    return NULL;
  }
  FACE = (FaceProc *)ProcStart(lbl_80292B18, (Proc802B0BB8 *)3);
  begin_still_face(FACE, KEY, SLOT, FLAGS);
  return FACE;
}

#pragma force_active on
void FaceZoomTestInit(FaceZoomProc *TEST) {
  TEST->W.FACE = (FaceProc *)open_still_face(STR_FACE_TITANIA, 0);
  TEST->W.SCALE = 1.0f;
}
#pragma pop

/* tu file FaceTestMenuOpen */
#pragma push
PORT_C_BEGIN
extern SpriteInfo *lbl_80375740;
extern s32 lbl_80375748;
extern s32 lbl_8037574C;
PORT_C_END
#ifdef __MWERKS__
PORT_C_BEGIN
extern u8 lbl_80375778[8];
PORT_C_END
#endif

// the first place without a face, -1 for none
static inline s8 free_slot(void) {
  s32 i;
  for (i = 0; i < FACES; i++) {
    if (lbl_8031C700[i] == NULL) return i;
  }
  return -1;
}

#pragma force_active on
// opens the debug menu for faces with the first row of facedata.bin
void FaceTestMenuOpen(Proc802B0BB8 *PARENT) {

  u8 SLOT;
  FaceFadeInProc *FADE;
  s8 FREE;
  void *KEY;
  lbl_80375748 = 0;
  lbl_80375750 = NULL;
  lbl_8037574C = 0;
  KEY = PORT_BPTR(char, lbl_80375740[0].ID);
  FREE = free_slot();
  lbl_80375750 = FaceOpenInSlot(FREE, (const char *)KEY, 480, 380, 0, 0, 0);
  SLOT = lbl_80375750->W.SLOT;
  FADE = (FaceFadeInProc *)ProcStart(lbl_80292B80, (Proc802B0BB8 *)3);
  FADE->W.SLOT = SLOT;
  FADE->W.DURATION = 8;
  MenuOpen(&lbl_80375778, PARENT, 0);
}
#pragma pop

/* tu file FaceTestFaceInput */
#pragma push
PORT_C_BEGIN
extern s32 lbl_80375744;
PORT_C_END

static inline void close_face(FaceProc *FACE) {
  void **SLOT;
  if (FACE == NULL) {
    return;
  }
  SLOT = &lbl_8031C700[FACE->W.SLOT];
  if (*SLOT != NULL) {
    ProcEnd((Proc802B0BB8 *)(*SLOT));
  }
  *SLOT = NULL;
}

// the native caller passed the slot as a byte, the host takes the definition's types
#ifdef __MWERKS__
typedef FaceProc *FaceOpen8(s8 SLOT, void *KEY, s32 X, s32 Y, s32 FLAGS, s32 UNUSED, sptr PARENT);
#else
typedef FaceProc *FaceOpen8(s32 SLOT, void *KEY, s32 X, s32 Y, s32 FLAGS, void *UNUSED, uptr PARENT);
#endif

static inline s32 free_slot_word(void) {
  s32 i;
  for (i = 0; i < FACES; i++) {
    if (lbl_8031C700[i] == NULL) {
      return i;
    }
  }
  return -1;
}

#pragma force_active on
// the buttons on the first entry: left and right show the next face, x opens FaceZoomTestTick
s32 FaceTestFaceInput(struct Item80292D00 *UNUSED, Proc802B0BB8 *MENU) {

  Pad802F9918 *PAD;
  u8 CHANGED;
  u8 SLOT;
  void *KEY;
  FaceFadeInProc *FADE;
  s32 FLAGS;

  CHANGED = 0;
  PAD = PLAYER_PAD;
  if (PAD->held & (PAD->prev ^ PAD->held) & PAD_KEY_X) {
    ProcStartBlocking(lbl_80292CD0, MENU);
    return 0;
  }
  if (PAD->trig & PAD_ANY_LEFT) {
    CHANGED = 1;
    if (lbl_80375748 > 0) {
      lbl_80375748--;
    } else {
      lbl_80375748 = lbl_80375744 - 1;
    }
  }
  if (PAD->trig & PAD_ANY_RIGHT) {
    CHANGED = 1;
    if (lbl_80375748 < lbl_80375744 - 1) {
      lbl_80375748++;
    } else {
      lbl_80375748 = 0;
    }
  }
  if (CHANGED) {
    KEY = PORT_BPTR(char, lbl_80375740[lbl_80375748].ID);
    if (lbl_80375750 != NULL) {
      close_face(lbl_80375750);
    }
    FLAGS = lbl_8037574C;
    lbl_80375750 = (*(FaceOpen8 *)&FaceOpenInSlot)((s8)free_slot_word(), KEY, 480, 380, FLAGS, 0, 0);
    SLOT = lbl_80375750->W.SLOT;
    FADE = (FaceFadeInProc *)ProcStart(lbl_80292B80, (Proc802B0BB8 *)3);
    FADE->W.SLOT = SLOT;
    FADE->W.DURATION = 8;
  }
  return 0;
}
#pragma pop

/* tu file FaceTestFaceDraw */
#pragma push
#pragma force_active on
// draws the first entry, the id of the face
void FaceTestFaceDraw(struct Item80292D00 *UNUSED, MenuProc *MENU, MenuItemProc *ITEM) {
  void *KEY = PORT_BPTR(char, lbl_80375740[lbl_80375748].ID);

  Gfx2DStateBegin();
  Gfx2DStateTransform(MENU->W.X, MENU->W.Y, 0.0f, 1.0f);
  Gfx2DStateTexture(0, 3);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(5);
  Gfx2DSetTextPosition(ITEM->W.X, ITEM->W.Y);
  Gfx2DSetText((char *)KEY);
  Gfx2DSetScale(0.6666667f);
  if (ITEM->W.SELECTED != 0) {
    Gfx2DSetTopColor(0xFF, 0xFF, 0, 0xFF);
  }
  if (ITEM->W.STATE == MENU_ITEM_GREY) {
    Gfx2DSetTopColor(0, 0, 0, 0xFF);
  }
  Gfx2DEndDraw();
}
#pragma pop

/* tu file FaceEyesWinkRight */
// how many frames pass until the eyes blink again
static inline s32 frames_to_blink(FaceEyesProc *EYES) {
  s32 RANDOM = GetVisualRnd() >> 16;
  switch (EYES->W.FREQUENCY) {
  case BLINK_SELDOM:
    return (RANDOM >> 7) + 300;
  case BLINK_NORMAL:
    return (RANDOM >> 7) + 30;
  case BLINK_OFTEN:
    return (RANDOM >> 10) + 1;
  case BLINK_ALL_THE_TIME:
    return 1;
  case BLINK_NEVER:
    return 0x7FFFFFFF;
  default:
    return 1;
  }
}

#pragma push
#pragma force_active on
// a wink of the right eye, the blinking goes on after it
void FaceEyesWinkRight(FaceEyesProc *EYES) {
  s32 LID;

  LID = EYE_OPEN;
  switch (EYES->W.FRAME) {
  case 0: case 1: case 2: case 3: case 4: case 5:
    LID = EYE_HALF_OPEN;
    break;
  case 6: case 7: case 8: case 9: case 10: case 11:
    LID = EYE_CLOSED;
    break;
  case 12: case 13: case 14: case 15: case 16: case 17:
    LID = EYE_HALF_OPEN;
    break;
  case 18:
    ProcGoto(PROC_OF(EYES), EYES_WAIT);
    EYES->W.SEQUENCE = EYES_WAIT;
    EYES->W.TIMER = frames_to_blink(EYES);
    break;
  }
  FaceDrawEye(EYES, EYE_OPEN, FACE_PICTURE_LEFT_EYE);
  FaceDrawEye(EYES, LID, FACE_PICTURE_RIGHT_EYE);
  EYES->W.FRAME++;
}
#pragma pop

/* tu file FaceEyesWinkRightInit */
#pragma push
#pragma force_active on
void FaceEyesWinkRightInit(FaceEyesProc *EYES) {
  EYES->W.FRAME = 0;
}
#pragma pop

/* tu file FaceEyesWinkLeft */
#pragma push
#pragma force_active on
// the same with the left eye
void FaceEyesWinkLeft(FaceEyesProc *EYES) {
  s32 LID;

  LID = EYE_OPEN;
  switch (EYES->W.FRAME) {
  case 0: case 1: case 2: case 3: case 4: case 5:
    LID = EYE_HALF_OPEN;
    break;
  case 6: case 7: case 8: case 9: case 10: case 11:
    LID = EYE_CLOSED;
    break;
  case 12: case 13: case 14: case 15: case 16: case 17:
    LID = EYE_HALF_OPEN;
    break;
  case 18:
    ProcGoto(PROC_OF(EYES), EYES_WAIT);
    EYES->W.SEQUENCE = EYES_WAIT;
    EYES->W.TIMER = frames_to_blink(EYES);
    break;
  }
  FaceDrawEye(EYES, LID, FACE_PICTURE_LEFT_EYE);
  FaceDrawEye(EYES, EYE_OPEN, FACE_PICTURE_RIGHT_EYE);
  EYES->W.FRAME++;
}
#pragma pop

/* tu file FaceEyesWinkLeftInit */
#pragma push
#pragma force_active on
void FaceEyesWinkLeftInit(FaceEyesProc *EYES) {
  EYES->W.FRAME = 0;
}
#pragma pop

/* tu file FaceEyesHoldOpen */
#pragma push
#pragma force_active on
// the eyes stay open until something else is asked of them
void FaceEyesHoldOpen(FaceEyesProc *EYES) {
  FaceDrawEye(EYES, EYE_OPEN, FACE_PICTURE_LEFT_EYE);
  FaceDrawEye(EYES, EYE_OPEN, FACE_PICTURE_RIGHT_EYE);
  if (EYES->W.SEQUENCE != EYES_HOLD_OPEN) {
    ProcGoto(PROC_OF(EYES), EYES_WAIT);
    EYES->W.TIMER = frames_to_blink(EYES);
  }
}
#pragma pop

/* tu file FaceEyesHoldHalfOpen */
#pragma push
#pragma force_active on
// the eyes go half shut and stay so until something else is asked of them
void FaceEyesHoldHalfOpen(FaceEyesProc *EYES) {
  if (EYES->W.FRAME <= 2) {
    s32 LID = EYE_OPEN;
    switch (EYES->W.FRAME) {
    case 0:
    case 1:
    case 2:
      LID = EYE_HALF_OPEN;
      break;
    case 3:
    case 4:
    case 5:
      LID = EYE_CLOSED;
      break;
    case 6:
    case 7:
    case 8:
      LID = EYE_HALF_OPEN;
      break;
    case 9:
      break;
    case 10:
      ProcGoto(PROC_OF(EYES), EYES_WAIT);
      break;
    }
    FaceDrawEye(EYES, LID, FACE_PICTURE_LEFT_EYE);
    FaceDrawEye(EYES, LID, FACE_PICTURE_RIGHT_EYE);
    EYES->W.FRAME++;
    return;
  }
  FaceDrawEye(EYES, EYE_HALF_OPEN, FACE_PICTURE_LEFT_EYE);
  FaceDrawEye(EYES, EYE_HALF_OPEN, FACE_PICTURE_RIGHT_EYE);
  if (EYES->W.SEQUENCE != EYES_HOLD_HALF_OPEN) {
    ProcGoto(PROC_OF(EYES), EYES_WAIT);
    EYES->W.TIMER = frames_to_blink(EYES);
  }
}
#pragma pop

/* tu file FaceEyesHoldHalfOpenInit */
#pragma push
#pragma force_active on
void FaceEyesHoldHalfOpenInit(FaceEyesProc *EYES) {
  EYES->W.FRAME = 0;
}
#pragma pop

/* tu file FaceEyesHoldClosed */
#pragma push
#pragma force_active on
// the eyes shut and stay so until something else is asked of them
void FaceEyesHoldClosed(FaceEyesProc *EYES) {
  if (EYES->W.FRAME <= 5) {
    s32 LID = EYE_OPEN;
    switch (EYES->W.FRAME) {
    case 0:
    case 1:
    case 2:
      LID = EYE_HALF_OPEN;
      break;
    case 3:
    case 4:
    case 5:
      LID = EYE_CLOSED;
      break;
    case 6:
    case 7:
    case 8:
      LID = EYE_HALF_OPEN;
      break;
    case 10:
      ProcGoto(PROC_OF(EYES), EYES_WAIT);
      break;
    }
    FaceDrawEye(EYES, LID, FACE_PICTURE_LEFT_EYE);
    FaceDrawEye(EYES, LID, FACE_PICTURE_RIGHT_EYE);
    EYES->W.FRAME = EYES->W.FRAME + 1;
    return;
  }
  FaceDrawEye(EYES, EYE_CLOSED, FACE_PICTURE_LEFT_EYE);
  FaceDrawEye(EYES, EYE_CLOSED, FACE_PICTURE_RIGHT_EYE);
  if (EYES->W.SEQUENCE != EYES_HOLD_CLOSED) {
    ProcGoto(PROC_OF(EYES), EYES_BLINK);
  }
}
#pragma pop

/* tu file FaceEyesHoldClosedInit */
#pragma push
#pragma force_active on
void FaceEyesHoldClosedInit(FaceEyesProc *EYES) {
  EYES->W.FRAME = 0;
}
#pragma pop

/* tu file FaceEyesBlink */
#pragma push
#pragma force_active on
// one blink
PORT_C_ENTRY void FaceEyesBlink(FaceEyesProc *EYES) {
  s32 LID = EYE_OPEN;

  switch (EYES->W.FRAME) {
  case 0:
  case 1:
  case 2:
    LID = EYE_HALF_OPEN;
    break;
  case 3:
  case 4:
  case 5:
    LID = EYE_CLOSED;
    break;
  case 6:
  case 7:
  case 8:
    LID = EYE_HALF_OPEN;
    break;
  case 9:
    break;
  case 10:
    ProcGoto(PROC_OF(EYES), EYES_WAIT);
    break;
  }
  FaceDrawEye(EYES, LID, FACE_PICTURE_LEFT_EYE);
  FaceDrawEye(EYES, LID, FACE_PICTURE_RIGHT_EYE);
  EYES->W.FRAME++;
}
#pragma pop

/* tu file FaceEyesWait */
#pragma push
#pragma force_active on
// the eyes are open until the next blink is due or something else is asked of them
void FaceEyesWait(FaceEyesProc *EYES) {
  s16 SEQUENCE;

  EYES->W.TIMER = EYES->W.TIMER - 1;
  FaceDrawEye(EYES, EYE_OPEN, FACE_PICTURE_LEFT_EYE);
  FaceDrawEye(EYES, EYE_OPEN, FACE_PICTURE_RIGHT_EYE);
  SEQUENCE = EYES->W.SEQUENCE;
  if (SEQUENCE != EYES_WAIT) {
    ProcGoto(PROC_OF(EYES), (u8) SEQUENCE);
    return;
  }
  if (EYES->W.TIMER < 0) {
    EYES->W.TIMER = frames_to_blink(EYES);
    EYES->W.FRAME = 0;
    ProcGoto(PROC_OF(EYES), EYES_BLINK);
  }
}
#pragma pop

/* tu file FaceEyesInit */
#pragma push
#pragma force_active on
void FaceEyesInit(FaceEyesProc *EYES) {
  EYES->W.FACE = (FaceProc *)PROC_OF(EYES)->PARENT;
  EYES->W.FREQUENCY = BLINK_NORMAL;
  EYES->W.TIMER = frames_to_blink(EYES);
  EYES->W.SEQUENCE = EYES_WAIT;
}
#pragma pop

/* tu file FaceDrawEye */
#pragma push
#pragma use_lmw_stmw on

#include "game/proto/gfx_functions.h"

PORT_C_BEGIN
extern f32 lbl_803750A0;
PORT_C_END

#pragma opt_dead_assignments off
#pragma force_active on
// draws one eye of a face, LID as open as EYE_OPEN and the others say. EYE is its first picture. a face with both eyes in one
// picture has the same place for the two and needs none of them drawn
PORT_C_ENTRY void FaceDrawEye(FaceEyesProc *EYES, s32 LID, s32 EYE) {
  s32 WIDTH;
  s32 HEIGHT;
  s16 Y;
  s16 X;
  ResFixA *HEADER;
  s32 FACE_WIDTH;
  f32 SCALE;
  s16 LEFT;
  s16 TOP;
  s32 PICTURE;
  SpriteInfo *DATA;
  FaceProc *FACE;
  s32 FACE_HEIGHT;

  FACE = EYES->W.FACE;
  DATA = FACE->W.INFO;
  PICTURE = EYE;
  if (!(PORT_RD16(u16, DATA->PARTS) & FACE_HAS_MOUTH)) {
    PICTURE -= FACE_MOUTH_PICTURES;
  }
  if ((u32)(PICTURE - FACE_PICTURE_LEFT_EYE) <= 1 || PICTURE == FACE_PICTURE_LEFT_EYE + 2) {
    if (PORT_RD16(u16, DATA->LEFT_EYE_X) == PORT_RD16(u16, DATA->RIGHT_EYE_X)) {
      return;
    }
  }
  if (EYE == FACE_PICTURE_LEFT_EYE) {
    X = PORT_RD16(u16, DATA->LEFT_EYE_X);
    Y = PORT_RD16(u16, DATA->LEFT_EYE_Y);
  } else {
    X = PORT_RD16(u16, DATA->RIGHT_EYE_X);
    Y = PORT_RD16(u16, DATA->RIGHT_EYE_Y);
  }
  switch (LID) {
  case EYE_OPEN:
    break;
  case EYE_HALF_OPEN:
  case 3:
    PICTURE += 1;
    break;
  case EYE_CLOSED:
    PICTURE += 2;
    break;
  }
  HEADER = PORT_PTR(ResFixA, TexturesGet(FACE->W.TEXTURE, FACE_PICTURE_WHOLE)->a);
  FACE = EYES->W.FACE;
  FACE_WIDTH = HEADER->width;
  FACE_HEIGHT = HEADER->height;
  if (FACE->W.FLAGS & FACE_MIRRORED) {
    X = FACE_WIDTH - (s32)X;
  }
  LEFT = (s32)X + (FACE->W.X - (FACE_WIDTH >> 1));
  TOP = (s32)Y + (FACE->W.Y - FACE_HEIGHT);
  HEADER = PORT_PTR(ResFixA, TexturesGet(FACE->W.TEXTURE, PICTURE)->a);
  WIDTH = HEADER->width;
  HEIGHT = HEADER->height;
  if (EYES->W.FACE->W.FLAGS & FACE_MIRRORED) {
    LEFT = (s32)LEFT - WIDTH;
  }
  Gfx2DStateBegin();
  FACE = EYES->W.FACE;
  SCALE = FACE->W.SCALE;
  Gfx2DStateTransform(0.0f, 0.0f, lbl_803750A0 + FACE->W.INFO->DEPTH / (255.0f), SCALE);
  Gfx2DStatePalettePicture(EYES->W.FACE->W.TEXTURE, PICTURE, EYES->W.FACE->W.SLOT, 0x11);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  if (EYES->W.FACE->W.FLAGS & FACE_MIRRORED) {
    Gfx2DSetCorner1(LEFT, TOP, WIDTH, 0.0f);
    Gfx2DSetCorner2(LEFT + WIDTH, TOP + HEIGHT, 0.0f, HEIGHT);
  } else {
    Gfx2DSetCorner1(LEFT, TOP, 0.0f, 0.0f);
    Gfx2DSetCorner2(LEFT + WIDTH, TOP + HEIGHT, WIDTH, HEIGHT);
  }
  Gfx2DSetColor(EYES->W.FACE->W.BRIGHTNESS, EYES->W.FACE->W.BRIGHTNESS, EYES->W.FACE->W.BRIGHTNESS, EYES->W.FACE->W.ALPHA);
  Gfx2DEndDraw();
}
#pragma pop

/* tu file FaceMouthTick */
#pragma push
#pragma use_lmw_stmw on

#pragma opt_dead_assignments off
#pragma force_active on
// moves the mouth and draws it: open, half open, closed, half open, each for a few frames by chance
void FaceMouthTick(FaceMouthProc *MOUTH) {
  s32 WIDTH;
  s32 HEIGHT;
  s16 LEFT;
  s16 TOP;
  ResFixA *HEADER;
  s32 FACE_WIDTH;
  f32 SCALE;
  s16 Y;
  s16 X;
  s32 PICTURE;
  s32 OPEN_PICTURE;
  FaceProc *FACE;
  s32 FACE_HEIGHT;
  u16 FLAGS;

  if (MOUTH->W.TIMER > 0) {
    MOUTH->W.TIMER--;
    if (MOUTH->W.TIMER == 0) {
      MOUTH->W.TIMER = FEPOR_RNG_MOUTH(8, 0x8007B52C, MOUTH) + 1;
      MOUTH->W.FRAME = (MOUTH->W.FRAME + 1) & 3;
    }
  }
  FACE = MOUTH->W.FACE;
  FLAGS = FACE->W.FLAGS;
  X = PORT_RD16(u16, FACE->W.INFO->MOUTH_X);
  Y = PORT_RD16(u16, FACE->W.INFO->MOUTH_Y);
  OPEN_PICTURE = (FLAGS & FACE_STRONG_MOUTH) ? FACE_PICTURE_STRONG_MOUTH : FACE_PICTURE_MOUTH;
  PICTURE = OPEN_PICTURE;
  switch (MOUTH->W.FRAME) {
  case 0:
    if (FLAGS & FACE_MOUTH_OPEN) {
      MOUTH->W.TIMER = -1;
    }
    break;
  case 1:
  case 3:
    PICTURE++;
    if (FLAGS & FACE_MOUTH_HALF_OPEN) {
      MOUTH->W.TIMER = -1;
    }
    break;
  case 2:
    PICTURE = OPEN_PICTURE + 2;
    if (FLAGS & FACE_MOUTH_CLOSED) {
      MOUTH->W.TIMER = -1;
    }
    break;
  }
  HEADER = PORT_PTR(ResFixA, TexturesGet(MOUTH->W.FACE->W.TEXTURE, FACE_PICTURE_WHOLE)->a);
  FACE = MOUTH->W.FACE;
  FACE_WIDTH = HEADER->width;
  FACE_HEIGHT = HEADER->height;
  if (FACE->W.FLAGS & FACE_MIRRORED) {
    X = FACE_WIDTH - (s32)X;
  }
  LEFT = (s32)X + (FACE->W.X - (FACE_WIDTH >> 1));
  TOP = (s32)Y + (FACE->W.Y - FACE_HEIGHT);
  HEADER = PORT_PTR(ResFixA, TexturesGet(FACE->W.TEXTURE, PICTURE)->a);
  WIDTH = HEADER->width;
  HEIGHT = HEADER->height;
  if (MOUTH->W.FACE->W.FLAGS & FACE_MIRRORED) {
    LEFT = (s32)LEFT - WIDTH;
  }
  Gfx2DStateBegin();
  FACE = MOUTH->W.FACE;
  SCALE = FACE->W.SCALE;
  Gfx2DStateTransform(0.0f, 0.0f, lbl_803750A0 + FACE->W.INFO->DEPTH / (255.0f), SCALE);
  Gfx2DStatePalettePicture(MOUTH->W.FACE->W.TEXTURE, PICTURE, MOUTH->W.FACE->W.SLOT, 0x11);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  if (MOUTH->W.FACE->W.FLAGS & FACE_MIRRORED) {
    Gfx2DSetCorner1(LEFT, TOP, WIDTH, 0.0f);
    Gfx2DSetCorner2(LEFT + WIDTH, TOP + HEIGHT, 0.0f, HEIGHT);
  } else {
    Gfx2DSetCorner1(LEFT, TOP, 0.0f, 0.0f);
    Gfx2DSetCorner2(LEFT + WIDTH, TOP + HEIGHT, WIDTH, HEIGHT);
  }
  Gfx2DSetColor(MOUTH->W.FACE->W.BRIGHTNESS, MOUTH->W.FACE->W.BRIGHTNESS, MOUTH->W.FACE->W.BRIGHTNESS, MOUTH->W.FACE->W.ALPHA);
  Gfx2DEndDraw();
}
#pragma pop

/* tu file FaceMouthInit */
#pragma push
#pragma force_active on
void FaceMouthInit(FaceMouthProc *MOUTH) {
  MOUTH->W.FACE = (FaceProc *)PROC_OF(MOUTH)->PARENT;
  MOUTH->W.TIMER = 1;
  MOUTH->W.FRAME = 1;
}
#pragma pop

/* tu file FaceStartSpeaking */
#pragma push
#pragma force_active on
// the mouth of a face begins to move
void FaceStartSpeaking(void *FACE) {
  FaceMouthProc *MOUTH;

  MOUTH = (FaceMouthProc *)((FaceProc *)FACE)->W.MOUTH;
  if (MOUTH != NULL) {
    ((FaceProc *)FACE)->W.FLAGS = (u16) (((FaceProc *)FACE)->W.FLAGS & ~FACE_MOUTH_HELD);
    MOUTH->W.TIMER = 1;
#ifdef FEPOR_RUNTIME
    fepor_opening_speech_seen();
#endif
  }
}
#pragma pop

/* tu file FaceSetEyes */
#pragma push
#pragma force_active on
// how often the eyes of a face blink (EyeFrequency) and what they do next (EyeSequence), 0 or less for no change
void FaceSetEyes(void *FACE, s16 FREQUENCY, s16 SEQUENCE) {
  FaceEyesProc *EYES;

  EYES = (FaceEyesProc *)((FaceProc *)FACE)->W.EYES;
  if (EYES != NULL) {
    if (FREQUENCY > 0) {
      EYES->W.FREQUENCY = FREQUENCY;
    }
    if (SEQUENCE > 0) {
      EYES->W.SEQUENCE = SEQUENCE;
    }
  }
}
#pragma pop

/* tu file FaceHoldMouth */
#pragma push
#pragma force_active on
// the mouth of a face stops at one of its positions, FACE_MOUTH_OPEN to FACE_MOUTH_CLOSED
void FaceHoldMouth(void *FACE, s32 POSITION) {
  FaceMouthProc *MOUTH;

  MOUTH = (FaceMouthProc *)((FaceProc *)FACE)->W.MOUTH;
  if (MOUTH != NULL) {
    ((FaceProc *)FACE)->W.FLAGS = (u16) (((FaceProc *)FACE)->W.FLAGS & ~FACE_MOUTH_HELD);
    if (MOUTH->W.TIMER != -1) {
      MOUTH->W.TIMER = 1;
    }
    ((FaceProc *)FACE)->W.FLAGS = (u16) (((FaceProc *)FACE)->W.FLAGS | POSITION);
  }
}
#pragma pop

/* tu file FaceClose */
#pragma push
#pragma force_active on
// a face goes away
void FaceClose(FaceProc *FACE) {
  if (FACE != NULL) {
    u8 SLOT = FACE->W.SLOT;
    if (lbl_8031C700[SLOT] != NULL) {
      ProcEnd((Proc802B0BB8 *)lbl_8031C700[SLOT]);
    }
    lbl_8031C700[SLOT] = NULL;
  }
}
#pragma pop

/* tu file FaceCloseSlot */
#pragma push
#pragma force_active on
// the face with this number goes away
void FaceCloseSlot(s32 SLOT) {
  if (lbl_8031C700[SLOT]) {
    ProcEnd((Proc802B0BB8 *)lbl_8031C700[SLOT]);
  }
  lbl_8031C700[SLOT] = 0;
}
#pragma pop

/* tu file FaceShadeTick */
#pragma push
#pragma force_active on
// E_FaceBriInOut: a face gets lighter or darker
void FaceShadeTick(FaceShadeProc *SHADE) {
  FaceProc *FACE = (FaceProc *)lbl_8031C700[SHADE->W.SLOT];
  FACE->W.BRIGHTNESS = Ease(SHADE->W.MODE, SHADE->W.FROM, SHADE->W.TO, SHADE->W.FRAME, SHADE->W.DURATION);
  if (SHADE->W.FRAME == SHADE->W.DURATION) {
    ProcWake(PROC_OF(SHADE));
  } else {
    SHADE->W.FRAME++;
  }
}
#pragma pop

/* tu file FaceShadeInit */
#pragma push
#pragma force_active on
void FaceShadeInit(FaceShadeProc *SHADE) {
  FaceProc *FACE = (FaceProc *)lbl_8031C700[SHADE->W.SLOT];
  SHADE->W.FRAME = 0;
  SHADE->W.FROM = FACE->W.BRIGHTNESS;
  if (SHADE->W.FROM < SHADE->W.TO) {
    SHADE->W.MODE = EASE_LINEAR;
  } else {
    SHADE->W.MODE = EASE_OUT_2;
  }
}
#pragma pop

/* tu file FaceFadeOutTick */
#pragma push
#pragma force_active on
void FaceFadeOutTick(FaceFadeOutProc *FADE) {
  FaceProc *FACE;

  FACE = (FaceProc *)lbl_8031C700[FADE->W.SLOT];
  FACE->W.ALPHA = Ease(EASE_LINEAR, FADE->W.FROM_ALPHA, 0.0f, FADE->W.FRAME, FADE->W.DURATION);
  if (FADE->W.DURATION == FADE->W.FRAME) {
    ProcWake(PROC_OF(FADE));
  } else {
    FADE->W.FRAME++;
  }
}
#pragma pop

/* tu file FaceFadeOutInit */
#pragma push
#pragma force_active on
void FaceFadeOutInit(FaceFadeOutProc *FADE) {
  FaceProc *FACE = ((FaceProc **)lbl_8031C700)[FADE->W.SLOT];
  FADE->W.FRAME = 0;
  FADE->W.FROM_ALPHA = FACE->W.ALPHA;
}
#pragma pop

/* tu file FaceFadeInTick */
#pragma push
#pragma force_active on
void FaceFadeInTick(FaceFadeInProc *FADE) {
  FaceProc *FACE = (FaceProc *)lbl_8031C700[FADE->W.SLOT];
  FACE->W.ALPHA = Ease(EASE_LINEAR, 0.0f, 255.0f, FADE->W.FRAME, FADE->W.DURATION);
  if (FADE->W.DURATION == FADE->W.FRAME) {
    ProcWake(PROC_OF(FADE));
  } else {
    FADE->W.FRAME++;
  }
}
#pragma pop

/* tu file FaceFadeInInit */
#pragma push
#pragma force_active on
void FaceFadeInInit(FaceFadeInProc *FADE) {
  FaceProc *FACE = (FaceProc *)lbl_8031C700[FADE->W.SLOT];
  FADE->W.FRAME = 0;
  FACE->W.ALPHA = 0;
}
#pragma pop

/* tu file FaceSlideTick */
#pragma push
#pragma force_active on
void FaceSlideTick(FaceSlideProc *SLIDE) {
  s32 FRAME;

  ((FaceProc *)SLIDE->W.FACE)->W.X = Ease(EASE_OUT_3, SLIDE->W.FROM_X, SLIDE->W.TO_X, (f32) SLIDE->W.FRAME, (f32) SLIDE->W.DURATION);
  FRAME = SLIDE->W.FRAME;
  if (FRAME == SLIDE->W.DURATION) {
    ProcWake(PROC_OF(SLIDE));
    return;
  }
  SLIDE->W.FRAME = FRAME + 1;
}
#pragma pop

/* tu file StillFaceDrawEye */
#pragma push
#pragma use_lmw_stmw on

#pragma opt_lifetimes off
#pragma force_active on
// draws an open eye of a still face. PICTURE is FACE_PICTURE_LEFT_EYE or FACE_PICTURE_RIGHT_EYE
void StillFaceDrawEye(FaceProc *FACE, s32 X, s32 Y, s32 ALPHA, s32 PICTURE) {
  u8 BRIGHTNESS;
  s32 WIDTH;
  s32 HEIGHT;
  s16 LEFT;
  s16 TOP;
  ResFixA *HEADER;
  s32 FACE_WIDTH;
  s32 FACE_HEIGHT;

  BRIGHTNESS = FACE->W.BRIGHTNESS;
  if ((u32)(PICTURE - FACE_PICTURE_LEFT_EYE) <= 1 || PICTURE == FACE_PICTURE_LEFT_EYE + 2) {
    if (PORT_RD16(u16, FACE->W.INFO->LEFT_EYE_X) == PORT_RD16(u16, FACE->W.INFO->RIGHT_EYE_X)) {
      return;
    }
  }
  if (PICTURE == FACE_PICTURE_LEFT_EYE) {
    LEFT = PORT_RD16(u16, FACE->W.INFO->LEFT_EYE_X);
    TOP = PORT_RD16(u16, FACE->W.INFO->LEFT_EYE_Y);
  } else {
    LEFT = PORT_RD16(u16, FACE->W.INFO->RIGHT_EYE_X);
    TOP = PORT_RD16(u16, FACE->W.INFO->RIGHT_EYE_Y);
  }
  if (LEFT == -1) {
    return;
  }
  if (!(PORT_RD16(u16, FACE->W.INFO->PARTS) & FACE_HAS_MOUTH)) {
    PICTURE -= FACE_MOUTH_PICTURES;
  }
  HEADER = PORT_PTR(ResFixA, TexturesGet(FACE->W.TEXTURE, FACE_PICTURE_WHOLE)->a);
  FACE_WIDTH = HEADER->width;
  FACE_HEIGHT = HEADER->height;
  if (FACE->W.FLAGS & FACE_MIRRORED) {
    LEFT = FACE_WIDTH - (s32)LEFT;
  }
  LEFT = (s32)LEFT + (X - (FACE_WIDTH >> 1));
  TOP = (s32)TOP + (Y - FACE_HEIGHT);
  HEADER = PORT_PTR(ResFixA, TexturesGet(FACE->W.TEXTURE, PICTURE)->a);
  WIDTH = HEADER->width;
  HEIGHT = HEADER->height;
  if (FACE->W.FLAGS & FACE_MIRRORED) {
    LEFT = (s32)LEFT - WIDTH;
  }
  Gfx2DStateBegin();
  Gfx2DStatePalettePicture(FACE->W.TEXTURE, PICTURE, FACE->W.SLOT, 0x11);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  if (FACE->W.FLAGS & FACE_MIRRORED) {
    Gfx2DSetCorner1(LEFT, TOP, WIDTH, 0.0f);
    Gfx2DSetCorner2(LEFT + WIDTH * FACE->W.SCALE, TOP + HEIGHT * FACE->W.SCALE, 0.0f, HEIGHT);
  } else {
    Gfx2DSetCorner1(LEFT, TOP, 0.0f, 0.0f);
    Gfx2DSetCorner2(LEFT + WIDTH * FACE->W.SCALE, TOP + HEIGHT * FACE->W.SCALE, WIDTH, HEIGHT);
  }
  Gfx2DSetColor(BRIGHTNESS, BRIGHTNESS, BRIGHTNESS, ALPHA);
  Gfx2DEndDraw();
}
#pragma pop

/* tu file StillFaceDraw */
#pragma push
#pragma use_lmw_stmw on

#pragma force_active on
// draws a still face with its mouth and its eyes. the middle of its lower edge is at X and Y
void StillFaceDraw(s32 X, s32 Y, s32 ALPHA, FaceProc *FACE) {
  u8 BRIGHTNESS;
  s32 HEIGHT;
  s32 FACE_LEFT;
  s32 WIDTH;
  s32 FACE_TOP;
  ResFixA *HEADER;
  s32 PICTURE;
  s32 LEFT;
  s32 TOP;
  s32 FACE_HEIGHT;
  s32 FACE_WIDTH;
  u16 FLAGS;

  BRIGHTNESS = FACE->W.BRIGHTNESS;
  HEADER = PORT_PTR(ResFixA, TexturesGet(FACE->W.TEXTURE, 0)->a);
  FACE_WIDTH = HEADER->width;
  FACE_HEIGHT = HEADER->height;
  FACE_LEFT = X - (FACE_WIDTH >> 1);
  FACE_TOP = Y - FACE_HEIGHT;
  Gfx2DStateBegin();
  Gfx2DStatePalettePicture(FACE->W.TEXTURE, 0, FACE->W.SLOT, 0x11);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  if (FACE->W.FLAGS & FACE_MIRRORED) {
    Gfx2DSetCorner1(FACE_LEFT, FACE_TOP, FACE_WIDTH, 0.0f);
    Gfx2DSetCorner2(FACE_LEFT + FACE_WIDTH * FACE->W.SCALE, FACE_TOP + FACE_HEIGHT * FACE->W.SCALE, 0.0f, FACE_HEIGHT);
  } else {
    Gfx2DSetCorner1(FACE_LEFT, FACE_TOP, 0.0f, 0.0f);
    Gfx2DSetCorner2(FACE_LEFT + FACE_WIDTH * FACE->W.SCALE, FACE_TOP + FACE_HEIGHT * FACE->W.SCALE, FACE_WIDTH, FACE_HEIGHT);
  }
  Gfx2DSetColor(BRIGHTNESS, BRIGHTNESS, BRIGHTNESS, ALPHA);
  Gfx2DEndDraw();
  if (PORT_RD16(u16, FACE->W.INFO->PARTS) & FACE_HAS_MOUTH) {
    FLAGS = FACE->W.FLAGS;
    PICTURE = (FLAGS & FACE_STRONG_MOUTH) ? FACE_PICTURE_STRONG_MOUTH + 2 : FACE_PICTURE_MOUTH + 2;
    LEFT = PORT_RD16(u16, FACE->W.INFO->MOUTH_X);
    TOP = PORT_RD16(u16, FACE->W.INFO->MOUTH_Y);
    if (FLAGS & FACE_MIRRORED) {
      LEFT = FACE_WIDTH - LEFT;
    }
    LEFT = LEFT + FACE_LEFT;
    TOP = TOP + FACE_TOP;
    HEADER = PORT_PTR(ResFixA, TexturesGet(FACE->W.TEXTURE, PICTURE)->a);
    WIDTH = HEADER->width;
    HEIGHT = HEADER->height;
    if (FACE->W.FLAGS & FACE_MIRRORED) {
      LEFT -= WIDTH;
    }
    Gfx2DStateBegin();
    Gfx2DStatePalettePicture(FACE->W.TEXTURE, PICTURE, FACE->W.SLOT, 0x11);
    Gfx2DStateEnd();
    Gfx2DBeginDraw(1);
    if (FACE->W.FLAGS & FACE_MIRRORED) {
      Gfx2DSetCorner1(LEFT, TOP, WIDTH, 0.0f);
      Gfx2DSetCorner2(LEFT + WIDTH * FACE->W.SCALE, TOP + HEIGHT * FACE->W.SCALE, 0.0f, HEIGHT);
    } else {
      Gfx2DSetCorner1(LEFT, TOP, 0.0f, 0.0f);
      Gfx2DSetCorner2(LEFT + WIDTH * FACE->W.SCALE, TOP + HEIGHT * FACE->W.SCALE, WIDTH, HEIGHT);
    }
    Gfx2DSetColor(BRIGHTNESS, BRIGHTNESS, BRIGHTNESS, ALPHA);
    Gfx2DEndDraw();
  }
  if (PORT_RD16(u16, FACE->W.INFO->PARTS) & FACE_HAS_EYES) {
    StillFaceDrawEye(FACE, X, Y, ALPHA, FACE_PICTURE_LEFT_EYE);
    StillFaceDrawEye(FACE, X, Y, ALPHA, FACE_PICTURE_RIGHT_EYE);
  }
}
#pragma pop

/* tu file StillFaceClose */
#pragma push
#pragma force_active on
// the same as FaceClose, for the still faces
void StillFaceClose(FaceProc *FACE) {
  if (FACE != NULL) {
    u8 SLOT = FACE->W.SLOT;
    if (lbl_8031C700[SLOT] != NULL) {
      ProcEnd((Proc802B0BB8 *)lbl_8031C700[SLOT]);
    }
    lbl_8031C700[SLOT] = NULL;
  }
}
#pragma pop

/* tu file FaceDelayDeleteEnd */
#pragma push
#pragma force_active on
// the end of FaceDelayDelete takes its face with it
void FaceDelayDeleteEnd(FaceSlotOwnerProc *OWNER) {
  FaceProc *FACE;
  void **SLOT;

  FACE = (FaceProc *)OWNER->W.FACE;
  if (FACE != NULL) {
    SLOT = &lbl_8031C700[FACE->W.SLOT];
    if (*SLOT != NULL) {
      ProcEnd((Proc802B0BB8 *)(*SLOT));
    }
    *SLOT = NULL;
  }
}
#pragma pop

/* tu file StillFaceOpen */
#pragma push
#pragma use_lmw_stmw on
#pragma force_active on
// opens a still face, as the inline above does. NULL when there are eight already
Proc802B0BB8 *StillFaceOpen(const char *KEY, s32 FLAGS) {
  s32 SLOT;
  s32 i;
  FaceProc *FACE;

  for (i = 0; i < FACES; i++) {
    if (((FaceProc **)lbl_8031C700)[i] == NULL) {
      SLOT = i;
      break;
    }
  }
  if (i == FACES) {
    return NULL;
  }
  if (((FaceProc **)lbl_8031C700)[SLOT] != NULL) {
    return NULL;
  }
  FACE = (FaceProc *)ProcStart(lbl_80292B18, (Proc802B0BB8 *)3);
  begin_still_face(FACE, KEY, SLOT, FLAGS);
  return (Proc802B0BB8 *)FACE;
}
#pragma pop

/* tu file FaceOpen */
#pragma push
#pragma force_active on
// opens a face in the first free place
void *FaceOpen(void *KEY, s32 X, s32 Y, s32 FLAGS, void *PARENT) {

  return FaceOpenInSlot(free_slot(), (const char *)KEY, X, Y, FLAGS, NULL, (sptr)PARENT);
}
#pragma pop

/* tu file FaceOpenInSlot */
#pragma push
#pragma use_lmw_stmw on

// what the two kinds of faces have in common at first
static inline void begin_face(FaceProc *FACE, SpriteInfo *DATA, s32 SLOT, s32 X, s32 Y, s32 FLAGS) {
  FACE->W.INFO = DATA;
  FACE->W.SLOT = SLOT;
  FACE->W.X = X;
  FACE->W.Y = Y;
  FACE->W.FLAGS = FLAGS;
  FACE->W.BRIGHTNESS = 0xFF;
  FACE->W.ALPHA = 0;
  FACE->W.SCALE = 1.0f;
  FACE->W.F48 = 0.0f;
  if (FLAGS & FACE_MOUTH_OF_DATA) {
    FACE->W.FLAGS &= ~(FACE_MOUTH_OF_DATA | FACE_STRONG_MOUTH);
    if (FACE->W.INFO->PLAIN_MOUTH == 0) {
      FACE->W.FLAGS |= FACE_STRONG_MOUTH;
    }
  }
  FACE->W.MOUTH = NULL;
  FACE->W.EYES = NULL;
}

#pragma force_active on
// opens a face in a place that is still free. the middle of its lower edge is at X and Y. it starts invisible, E_FaceFadeIn shows it
FaceProc *FaceOpenInSlot(s32 SLOT, const char *KEY, s32 X, s32 Y, s32 FLAGS, void *UNUSED, uptr PARENT) {
  SpriteInfo *DATA = face_data(KEY);
  FaceProc *FACE;
  FaceEyesProc *EYES;

  if (((FaceProc **)lbl_8031C700)[SLOT] != NULL) {
    return NULL;
  }
  if (FLAGS & FACE_STILL) {
    if (PARENT == 0) {
      PARENT = 3;
    }
    FACE = (FaceProc *)ProcStart(lbl_80292B18, (Proc802B0BB8 *)PARENT);
    begin_face(FACE, DATA, SLOT, X, Y, FLAGS);
    ((FaceProc **)lbl_8031C700)[SLOT] = FACE;
    FACE->W.TEXTURE = NULL;
    return FACE;
  }
  if (PARENT == 0) {
    PARENT = 3;
  }
  FACE = (FaceProc *)ProcStart(lbl_80292B30, (Proc802B0BB8 *)PARENT);
  begin_face(FACE, DATA, SLOT, X, Y, FLAGS);
  if (!(FLAGS & FACE_STILL)) {
    if (PORT_RD16(u16, DATA->PARTS) & FACE_HAS_MOUTH) {
      FACE->W.MOUTH = ProcStart(lbl_80292BE0, (Proc802B0BB8 *)FACE);
    }
    if (PORT_RD16(u16, DATA->PARTS) & FACE_HAS_EYES) {
      FACE->W.EYES = ProcStart(lbl_80292BFC, (Proc802B0BB8 *)FACE);
      switch (FLAGS & FACE_EYES_HELD) {
      case FACE_EYES_HELD:
        break;
      case FACE_EYES_CLOSED:
        EYES = (FaceEyesProc *)FACE->W.EYES;
        if (EYES != NULL) {
          EYES->W.SEQUENCE = EYES_HOLD_CLOSED;
          EYES->W.FRAME = 5;
          ProcGoto(PROC_OF(EYES), EYES_STAY_CLOSED);
        }
        break;
      case FACE_EYES_HALF_OPEN:
        EYES = (FaceEyesProc *)FACE->W.EYES;
        if (EYES != NULL) {
          EYES->W.SEQUENCE = EYES_HOLD_HALF_OPEN;
          EYES->W.FRAME = 2;
          ProcGoto(PROC_OF(EYES), EYES_STAY_HALF_OPEN);
        }
        break;
      }
    }
  }
  ((FaceProc **)lbl_8031C700)[SLOT] = FACE;
  FACE->W.TEXTURE = FaceLoad(PORT_BPTR(char, FACE->W.INFO->ID));
  return FACE;
}
#pragma pop

/* tu file FaceEnd */
#pragma push
#pragma force_active on
void FaceEnd(FaceProc *FACE) {
  if (FACE->W.TEXTURE != NULL) {
    FaceRelease(PORT_BPTR(char, FACE->W.INFO->ID));
  }
}
#pragma pop

/* tu file FaceDraw */
#pragma push
#pragma use_lmw_stmw on

#pragma opt_common_subs off
#pragma force_active on
// draws a face, its mouth and eyes are drawn by their own processes. nearer ones have a lower number in their row
void FaceDraw(FaceProc *FACE) {
  extern void FaceCutOffSides(void *STATE, u32 SIDES);
  ResFixA *HEADER;
  s32 LEFT;
  s32 TOP;
  s32 WIDTH;
  s32 HEIGHT;
  u32 SIDES;

  HEADER = PORT_PTR(ResFixA, TexturesGet(FACE->W.TEXTURE, 0)->a);
  WIDTH = HEADER->width;
  HEIGHT = HEADER->height;
  LEFT = FACE->W.X - (f32)(WIDTH / 2);
  TOP = FACE->W.Y - (f32)HEIGHT;
  if (LEFT > 608) {
    return;
  }
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, lbl_803750A0 + FACE->W.INFO->DEPTH / (255.0f), 1.0f);
  Gfx2DStatePalettePicture(FACE->W.TEXTURE, 0, FACE->W.SLOT, 0x11);
  if (FACE->W.FLAGS & FACE_CUT_OFF) {
    if (FACE->W.FLAGS & FACE_MIRRORED) {
      SIDES = ((u32)(FACE->W.X - (82.0f)) << 16) + 300;
    } else {
      SIDES = 82.0f + FACE->W.X;
    }
#ifdef __MWERKS__
    Gfx2DStateSetCall(FaceCutOffSides, (void *)SIDES);
#else
    port_gfx2d_state_action(port_gfx2d_8007CF30, (void *)(uptr)SIDES);
#endif
  }
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  if (FACE->W.FLAGS & FACE_MIRRORED) {
    Gfx2DSetCorner1(LEFT, TOP, WIDTH, 0.0f);
    Gfx2DSetCorner2(LEFT + WIDTH, TOP + HEIGHT, 0.0f, HEIGHT);
  } else {
    Gfx2DSetCorner1(LEFT, TOP, 0.0f, 0.0f);
    Gfx2DSetCorner2(LEFT + WIDTH, TOP + HEIGHT, WIDTH, HEIGHT);
  }
  Gfx2DSetColor(FACE->W.BRIGHTNESS, FACE->W.BRIGHTNESS, FACE->W.BRIGHTNESS, FACE->W.ALPHA);
  Gfx2DEndDraw();
  Gfx2DStateClearCall();
}
#pragma pop

/* tu file FaceCutOffSides */
#pragma push
#ifdef PORT_GAME_SDK
void GXSetScissor(u32 a, u32 b, u32 c, u32 d);
#endif

#pragma force_active on
// a state of the flat layer: nothing is drawn beside a face. SIDES has the left edge above and the width below
void FaceCutOffSides(void *STATE, u32 SIDES) {
  PORT_SCISSOR_2D(SIDES >> 16, 0, SIDES & 0xFFFF, 480);
}

#ifndef __MWERKS__
PORT_C_ENTRY void port_gfx2d_8007CF30(void *ARGUMENT) {
  FaceCutOffSides(NULL, (u32)(uptr)ARGUMENT);
}
#endif
#pragma pop

/* tu file FacesClear */
#pragma push
#pragma force_active on
// all places for faces are free, at the start of the game
void FacesClear(void) {
  lbl_8031C700[0] = 0;
  lbl_8031C700[1] = 0;
  lbl_8031C700[2] = 0;
  lbl_8031C700[3] = 0;
  lbl_8031C700[4] = 0;
  lbl_8031C700[5] = 0;
  lbl_8031C700[6] = 0;
  lbl_8031C700[7] = 0;
}
#pragma pop

/* tu file FaceGetName */
#pragma push
#pragma force_active on
// the name of the person with a face
char *FaceGetName(void *KEY) {
  void *DATA = IdentFind((const char *)KEY);
  DATA = DATA ? DATA : IdentFind(STR_FACE_DUMMY);
  return MessageGet(PORT_BPTR(char, ((SpriteInfo *)DATA)->NAME_KEY));
}
#pragma pop

/* tu file FaceGetData */
#pragma push
#pragma force_active on
// the row of a face in facedata.bin
void *FaceGetData(void *KEY) {
  void *DATA = IdentFind((const char *)KEY);
  if (DATA != NULL) {
    return DATA;
  }
  // rule: bytes this string starts inside the menu string pool
  return IdentFind(STR_FACE_DUMMY);
}
#pragma pop

/* tu file FaceGetRows */
#pragma push
#pragma force_active on
// the rows of facedata.bin
void *FaceGetRows(void) {
  return lbl_80375740;
}
#pragma pop

/* tu file FaceGetRowCount */
#pragma push
#pragma force_active on
// and how many there are
s32 FaceGetRowCount(void) {
  return lbl_80375744;
}
#pragma pop

/* tu file FaceDataLoad */
#pragma push
#pragma force_active on
// reads facedata.bin, each row is found by its id from then on
void FaceDataLoad(void) {
  s32 i;
  FaceTable *TABLE = (FaceTable *)ModuleLoad(STR_FACE_DATA);
  lbl_80375744 = PORT_RD32(s32, TABLE->COUNT);
  lbl_80375740 = PORT_BPTR(SpriteInfo, TABLE->ROWS);
  for (i = 0; i < lbl_80375744; i++) {
    IdentAdd(PORT_BPTR(char, lbl_80375740[i].ID), &lbl_80375740[i]);
  }
}
#pragma pop

/* tu file FaceIsLoaded */
#pragma push
#ifdef PORT_GAME_SDK
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
#endif

#pragma force_active on
// 1 when the file of a face is loaded
u8 FaceIsLoaded(void *DATA) {
  char PATH[0x40];

  strcpy(PATH, STR_FACE_FOLDER);
  strcat(PATH, PORT_BPTR(char, ((SpriteInfo *)DATA)->FILE));
  return CacheIsReady(PATH);
}
#pragma pop

/* tu file FaceRequest */
#pragma push
#pragma force_active on
// asks for the file of a face before it is needed
void FaceRequest(u8 *DATA, s32 CACHE_FLAGS) {
  char PATH[0x40];

  strcpy(PATH, STR_FACE_FOLDER);
  strcat(PATH, PORT_BPTR(char, ((SpriteInfo *)DATA)->FILE));
  CachePreloadWithFlags(PATH, CACHE_FLAGS);
}
#pragma pop

/* tu file FaceTestMenuStaticInit */
#pragma push
#ifdef __MWERKS__
typedef struct {
  void *f0;
  void *vt;
} Obj__55;

PORT_C_BEGIN
#ifdef __MWERKS__
extern u8 lbl_80292D00[];
extern u8 lbl_80292D4C[];
extern u8 lbl_80292DD4[];
extern u8 lbl_80292E20[];
extern u8 lbl_80292E6C[];
extern u8 lbl_80292EB8[];
extern u8 lbl_80292F04[];
extern u8 lbl_80292F50[];
extern u8 lbl_80292F9C[];
extern u8 lbl_80292FE8[];
#endif
extern void *lbl_80375754;
extern void *lbl_80375758;
extern void *lbl_8037575C;
extern void *lbl_80375760;
extern void *lbl_80375764;
extern void *lbl_80375768;
extern void *lbl_8037576C;
extern void *lbl_80375770;
extern void *lbl_80375774;
PORT_C_END
#endif

#pragma push
#pragma force_active on
// the .ctors entry that makes the debug menu and its nine entries
PORT_C_ENTRY void FaceTestMenuStaticInit(void) {
#ifdef __MWERKS__
  Obj__55 *p = &(*(Obj__55 (*))&lbl_80375778);
  p->vt = MENU_VTABLE8028E500(__vt__9V8028E500);
  lbl_80375754 = VTABLE_ADDRESS_8028E1BC(lbl_80292D00);
  lbl_80375758 = VTABLE_ADDRESS_8028E1BC(lbl_80292FE8);
  lbl_8037575C = VTABLE_ADDRESS_8028E1BC(lbl_80292F9C);
  lbl_80375760 = VTABLE_ADDRESS_8028E1BC(lbl_80292F50);
  lbl_80375764 = VTABLE_ADDRESS_8028E1BC(lbl_80292F04);
  lbl_80375768 = VTABLE_ADDRESS_8028E1BC(lbl_80292EB8);
  lbl_8037576C = VTABLE_ADDRESS_8028E1BC(lbl_80292E6C);
  lbl_80375770 = VTABLE_ADDRESS_8028E1BC(lbl_80292E20);
  lbl_80375774 = VTABLE_ADDRESS_8028E1BC(lbl_80292DD4);
  (*(Obj__55 (*))&(*(Obj__55 (*))&lbl_80375778)).f0 = (*(u8 (*)[])&(*(u8 (*)[])&lbl_80292CA8));
  p->vt = VTABLE_ADDRESS_8028E1BC(lbl_80292D4C);
#else
  port_init_face_test_menu();
#endif
}
#pragma pop

// its .ctors entry belongs to this unit
#pragma force_active on
PORT_CTOR_ENTRY static void *const FaceTestMenuStaticInit__ctor = (void *)FaceTestMenuStaticInit;
#pragma pop

/* tu file FaceTestMenuCancel */
#pragma push
#pragma force_active on
// b in the debug menu closes it and takes the face away
s32 FaceTestMenuCancel(void) {
  if (lbl_80375750 != NULL) {
    close_face(lbl_80375750);
  }
  return MENU_CLOSE | MENU_SOUND_CANCEL;
}
#pragma pop

/* tu file FaceTestWinkRightLabel */
#pragma push
#pragma force_active on
char *FaceTestWinkRightLabel(void) {
  return STR_WINK_RIGHT;
}
#pragma pop

/* tu file FaceTestWinkRightPick */
#pragma push
#pragma force_active on
s32 FaceTestWinkRightPick(void) {
  FaceEyesProc *EYES;

  EYES = (FaceEyesProc *)lbl_80375750->W.EYES;
  if (EYES != NULL) {
    EYES->W.SEQUENCE = EYES_WINK_RIGHT;
  }
  return 0;
}
#pragma pop

/* tu file FaceTestWinkLeftLabel */
#pragma push
#pragma force_active on
char *FaceTestWinkLeftLabel(void) {
  return STR_WINK_LEFT;
}
#pragma pop

/* tu file FaceTestWinkLeftPick */
#pragma push
#pragma force_active on
s32 FaceTestWinkLeftPick(void) {
  FaceEyesProc *EYES;

  EYES = (FaceEyesProc *)lbl_80375750->W.EYES;
  if (EYES != NULL) {
    EYES->W.SEQUENCE = EYES_WINK_LEFT;
  }
  return 0;
}
#pragma pop

/* tu file FaceTestEyesClosedLabel */
#pragma push
#pragma force_active on
char *FaceTestEyesClosedLabel(void) {
  return STR_EYES_CLOSED;
}
#pragma pop

/* tu file FaceTestEyesClosedPick */
#pragma push
#pragma force_active on
s32 FaceTestEyesClosedPick(void) {
  FaceEyesProc *EYES;

  EYES = (FaceEyesProc *)lbl_80375750->W.EYES;
  if (EYES != NULL) {
    EYES->W.SEQUENCE = EYES_HOLD_CLOSED;
  }
  return 0;
}
#pragma pop

/* tu file FaceTestEyesHalfOpenLabel */
#pragma push
#pragma force_active on
char *FaceTestEyesHalfOpenLabel(void) {
  return STR_EYES_HALF_OPEN;
}
#pragma pop

/* tu file FaceTestEyesHalfOpenPick */
#pragma push
#pragma force_active on
s32 FaceTestEyesHalfOpenPick(void) {
  FaceEyesProc *EYES;

  EYES = (FaceEyesProc *)lbl_80375750->W.EYES;
  if (EYES != NULL) {
    EYES->W.SEQUENCE = EYES_HOLD_HALF_OPEN;
  }
  return 0;
}
#pragma pop

/* tu file FaceTestEyesOpenLabel */
#pragma push
#pragma force_active on
char *FaceTestEyesOpenLabel(void) {
  return STR_EYES_OPEN;
}
#pragma pop

/* tu file FaceTestEyesOpenPick */
#pragma push
#pragma force_active on
s32 FaceTestEyesOpenPick(void) {
  FaceEyesProc *EYES;

  EYES = (FaceEyesProc *)lbl_80375750->W.EYES;
  if (EYES != NULL) {
    EYES->W.SEQUENCE = EYES_HOLD_OPEN;
  }
  return 0;
}
#pragma pop

/* tu file FaceTestBlinkLabel */
#pragma push
#pragma force_active on
char *FaceTestBlinkLabel(void) {
  return STR_BLINK;
}
#pragma pop

/* tu file FaceTestBlinkPick */
#pragma push
#pragma force_active on
s32 FaceTestBlinkPick(void) {
  FaceEyesProc *EYES;

  EYES = (FaceEyesProc *)lbl_80375750->W.EYES;
  if (EYES != NULL) {
    EYES->W.SEQUENCE = EYES_WAIT;
  }
  return 0;
}
#pragma pop

/* tu file FaceTestMouthPositionDraw */
#pragma push
#include "game/event/face_sprite_text.h"

#pragma force_active on
// draws the entry for the mouth: moving, open, half open or closed
void FaceTestMouthPositionDraw(struct Item80292F9C *UNUSED, MenuProc *MENU, MenuItemProc *ITEM) {
  s32 POSITION;
  SpriteText80275478 TEXTS;
  u16 FLAGS;

  POSITION = 0;
  FLAGS = lbl_80375750->W.FLAGS;
  TEXTS = lbl_80275478;
  if (FLAGS & FACE_MOUTH_OPEN) POSITION = 1;
  if (FLAGS & FACE_MOUTH_HALF_OPEN) POSITION = 2;
  if (FLAGS & FACE_MOUTH_CLOSED) POSITION = 3;
  Gfx2DStateBegin();
  Gfx2DStateTransform(MENU->W.X, MENU->W.Y, 0.0f, 1.0f);
  Gfx2DStateTexture(0, 3);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(5);
  Gfx2DSetTextPosition(ITEM->W.X, ITEM->W.Y);
  Gfx2DSetText((char *)TEXTS.p[POSITION]);
  Gfx2DSetScale(0.6666667f);
  if (ITEM->W.SELECTED) Gfx2DSetTopColor(0xFF, 0xFF, 0, 0xFF);
  if (ITEM->W.STATE == MENU_ITEM_GREY) Gfx2DSetTopColor(0, 0, 0, 0xFF);
  Gfx2DEndDraw();
}
#pragma pop

/* tu file FaceTestMouthPositionPick */
#pragma push
#pragma force_active on

// a on that entry goes to the next position
s32 FaceTestMouthPositionPick(void) {
  u16 FLAGS;
  s32 POSITION;
  FaceMouthProc *MOUTH;

  POSITION = FACE_MOUTH_OPEN;
  MOUTH = (FaceMouthProc *)lbl_80375750->W.MOUTH;
  if (MOUTH == NULL) {
    return 0;
  }
  FLAGS = lbl_80375750->W.FLAGS;
  if (FLAGS & FACE_MOUTH_OPEN) {
    POSITION = FACE_MOUTH_HALF_OPEN;
  }
  if (FLAGS & FACE_MOUTH_HALF_OPEN) {
    POSITION = FACE_MOUTH_CLOSED;
  }
  if (FLAGS & FACE_MOUTH_CLOSED) {
    POSITION = 0;
  }
  lbl_80375750->W.FLAGS &= ~FACE_MOUTH_HELD;
  MOUTH->W.TIMER = 1;
  lbl_80375750->W.FLAGS |= (u16)POSITION;
  return 0;
}
#pragma pop

#pragma push
/* strings are shift-jis: lbl_802754FD, lbl_8027550A */
// a virtual method defined in its class body in the original (vtable lbl_80292FE8): its local
// initializer is pooled where the class is parsed, at the top of the file, and its code comes last.
// tools/tu_units.py moves the hoist region to the top of the merged tu. the pad at the end is the
// first reference, which places the code after every other function

#pragma cplusplus on
static void FaceTestMouthDraw_ref(void) {
  void (*volatile MOUTH)(Item80292FE8 *, MenuProc *, MenuItemProc *) = FaceTestMouthDraw;
}
#pragma pop
#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_80292CA8[10] = {(void *)&lbl_80375754, (void *)&lbl_80375758, (void *)&lbl_8037575C, (void *)&lbl_80375760, (void *)&lbl_80375764, (void *)&lbl_80375768, (void *)&lbl_8037576C, (void *)&lbl_80375770, (void *)&lbl_80375774, (void *)0x00000000};
#pragma pop

PORT_C_BEGIN
extern char lbl_80275533[];
PORT_C_END
#pragma push
#pragma force_active on
PORT_SECTION(".data") ProcWord lbl_80292CD0[7] = {0x00002003, (ProcWord)&lbl_80275533, 0x0000200F, (ProcWord)&FaceZoomTestInit, 0x0000201A, (ProcWord)&FaceZoomTestTick, 0x00000000};
#pragma pop

PORT_C_BEGIN
extern char lbl_80275542[];
PORT_C_END
#pragma push
#pragma force_active on
PORT_SECTION(".data") ProcWord lbl_80292CEC[5] = {0x00002003, (ProcWord)&lbl_80275542, 0x0000201A, (ProcWord)&FaceFaderTick, 0x00000000};
#pragma pop
