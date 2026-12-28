#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"
#include "game/battle/camera_anime_vtbl.h"
#include "game/save/stream_record.h"
#ifndef __MWERKS__
#ifdef PORT_AURORA
#include <new>
#else
inline void *operator new(PORT_SIZE_T, void *STORAGE) { return STORAGE; }
#endif
#endif

#include "game/proto/scene_actor_functions.h"
#include "game/widget_and_panel_vtbl.h"
#include "game/window_and_item_vtbl.h"
#include "game/battle/camera_anime_widget.h"
#ifndef __MWERKS__
#include "game/widget/camera_widget.h"
#endif
#include "game/game_new.h"
#include "game/proto/camera_anime.h"
#include "game/proto/arena.h"
#include "game/proto/widget.h"
#ifndef __MWERKS__
#include "game/widget/tex_db_record.h"
#endif
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_80287880(const char **P) {
  P[0] = "#\015\012";
  P[1] = "# \203J\203\201\203\211\203A\203j\203\201\201[\203V\203\207\203\223 ";
  P[2] = "\015\012";
  P[3] = "{\015\012";
  P[4] = "\011class\011CameraAnime\015\012";
  P[5] = "\011name\011%s\015\012";
  P[6] = "\011folder\011%s\015\012";
  P[7] = "\011caption\011%s\015\012";
  P[8] = "\011camera\011%s\015\012";
  P[9] = "\011num\011\011%d\015\012";
  P[10] = "\011pos\011\011%.2f, %.2f, %.2f\015\012";
  P[11] = "\011rot\011\011%.2f, %.2f, %.2f\015\012";
  P[12] = "\011dist\011%.2f\015\012";
  P[13] = "\011time\011%d\015\012";
  P[14] = "}\015\012";
  P[15] = "\134\015\012";
  P[16] = "";
  P[17] = "_";
  P[18] = "\221\204_";
  P[19] = "sp_";
  P[20] = "\210\332\223\256";
  P[21] = "\221\226\202\350";
  P[22] = "caption";
  P[23] = "folder";
  P[24] = "camera";
  P[25] = "num";
  P[26] = "string compare: pos > len\012";
  P[27] = "basic_string::substr pos out of range\012";
  P[28] = "basic_string::assign pos out of range";
  P[29] = "basic_string::append pos out of range";
  P[30] = "string constructor: n > max_size\012";
  P[31] = "vector::insert length error\012";
  P[32] = "Memory allocation failure";
  P[33] = "string copy constructor: pos > str len\012";
  P[34] = "basic_string::length error.  Resizing out of range\012";
  P[35] = "basic_string::replace pos out of range\012";
  P[36] = "basic_string::length error\012";
}

/* tu file CameraAnimeWrite */
#pragma push
#pragma cplusplus on
#include "game/proto/widget.h"
#include "game/proto/camera_anime.h"
#pragma force_active off
#pragma pool_strings on
#pragma use_lmw_stmw on

#include "game/str.h"
#include "game/proto/battle_scene.h"

#ifdef __MWERKS__
struct V8028E1BC {
  u8 *BEGIN;
  u8 *CURRENT;
  s32 LENGTH;
  u8 OWNED;
  virtual u8 *v0();
  virtual void v1();
  virtual ~V8028E1BC();
  V8028E1BC() {
    CURRENT = 0;
    BEGIN = 0;
    LENGTH = 0;
    OWNED = 0;
  }
};

struct V8028EBB8 : V8028E1BC {
  virtual u8 *v0();
  virtual ~V8028EBB8();
  virtual void v3();
  V8028EBB8(s32 SIZE) {
    BEGIN = (u8 *)ArenaAlloc(SIZE, "", 0);
    CURRENT = BEGIN;
    LENGTH = SIZE;
    OWNED = 1;
  }
};
#endif
#include "game/proto/stream_write.h"
#ifndef __MWERKS__
#include "game/save/stream_classes.h"
#include "game/save/stream_inlines.h"
#endif
typedef V8028EBB8 FileBuffer;

struct KeyArray {
  u32 CAPACITY;
  u32 SIZE;
  Key801CE440 *DATA;
  Key801CE440 &operator[](u32 INDEX) const { return DATA[INDEX]; }
};

// Widget801CE440 with the string class
struct WrittenAnimation {
  u8 PAD0[0x10];
  Str NAME;
  u8 PAD1C[0x2C];
  KeyArray KEYS;
  Str CAPTION;
  Str FOLDER;
  void *CAMERA;
  s32 COUNT;
};

extern "C" {
#ifdef PORT_GAME_SDK
u32 strlen(const char *TEXT);
int sprintf(char *OUT, const char *FORMAT, ...);
#endif
}
#ifdef __MWERKS__
extern "C" {
void *StrAssignChars(void *STRING, sptr TEXT, u32 LENGTH);
void StrAppend(Str *STRING, const Str *ADDED, u32 START, u32 LENGTH);
void StrAppendChars(Str *STRING, const char *TEXT, u32 LENGTH);
void __dt__3StrFv(Str *STRING, s32 FLAGS);
#include "game/proto/str_chars.h"
Str WidgetGetName(void *WIDGET);
void *__nw__FUl(u32 SIZE);
void StreamSave(FileBuffer *FILE, char *PATH);

static inline void assign(Str *STRING, const char *TEXT) {
  u32 LENGTH = strlen(TEXT);
  StrAssignChars(STRING, (sptr)TEXT, LENGTH);
}

static inline void append_text(Str *STRING, const char *TEXT) {
  u32 LENGTH = strlen(TEXT);
  StrAppendChars(STRING, TEXT, LENGTH);
}

static inline void append_string(Str *OUTPUT, const Str &VALUE) {
  StrAppend(OUTPUT, &VALUE, 0, -1);
}

static inline char *text_of(const Str &VALUE) {
  return StrChars(&VALUE);
}

#pragma push
#pragma force_active on
// writes a camera animation as an entry of a layout file, for the camera editor
void CameraAnimeWrite(WrittenAnimation *ANIMATION, Str *PATH) {
  Str TEXT;
  Key801CE440 *KEY;
  s32 i;
  FileBuffer *FILE;
  char LINE[0x40];

  assign(&TEXT, "#\015\012");
  append_string(&TEXT, StrConcatChars(StrConcatToChars("# \203J\203\201\203\211\203A\203j\203\201\201[\203V\203\207\203\223 ", ANIMATION->CAPTION), "\015\012"));
  append_text(&TEXT, "#\015\012");
  append_text(&TEXT, "\015\012");
  append_text(&TEXT, "{\015\012");
  append_text(&TEXT, "\011class\011CameraAnime\015\012");
  sprintf(LINE, "\011name\011%s\015\012", text_of(ANIMATION->NAME));
  append_text(&TEXT, LINE);
  sprintf(LINE, "\011folder\011%s\015\012", text_of(ANIMATION->FOLDER));
  append_text(&TEXT, LINE);
  sprintf(LINE, "\011caption\011%s\015\012", text_of(ANIMATION->CAPTION));
  append_text(&TEXT, LINE);
  sprintf(LINE, "\011camera\011%s\015\012", text_of(WidgetGetName(ANIMATION->CAMERA)));
  append_text(&TEXT, LINE);
  sprintf(LINE, "\011num\011\011%d\015\012", ANIMATION->COUNT);
  append_text(&TEXT, LINE);
  for (i = 0; i < ANIMATION->COUNT; i++) {
    KEY = &ANIMATION->KEYS[i];
    sprintf(LINE, "\011pos\011\011%.2f, %.2f, %.2f\015\012", KEY->X, KEY->Y, KEY->Z);
    append_text(&TEXT, LINE);
    sprintf(LINE, "\011rot\011\011%.2f, %.2f, %.2f\015\012", KEY->ROTATION_X, KEY->ROTATION_Y, KEY->ROTATION_Z);
    append_text(&TEXT, LINE);
    sprintf(LINE, "\011dist\011%.2f\015\012", KEY->DISTANCE);
    append_text(&TEXT, LINE);
    sprintf(LINE, "\011time\011%d\015\012", KEY->TICKS);
    append_text(&TEXT, LINE);
  }
  append_text(&TEXT, "}\015\012");
  append_text(&TEXT, "\015\012");
  append_text(&TEXT, "\\\015\012");
  FILE = new FileBuffer(0x8000);
  StreamPutBytes(FILE, TEXT.a, text_of(TEXT));
  StreamSave(FILE, text_of(*PATH));
  delete FILE;
}
#pragma pop
#pragma force_active off
}
#endif
#include "game/proto/str_chars.h"
#ifndef __MWERKS__
PORT_C_BEGIN
void *StrAssignChars(void *STRING, sptr TEXT, u32 LENGTH);
void *StrAppendChars(void *STRING, sptr TEXT, u32 LENGTH);
StrRaw *StrAppend(StrRaw *STRING, const StrRaw *ADDED, u32 START, u32 LENGTH);
void *__dt__3StrFv(void *STRING, s16 FLAGS);
void WidgetGetName(void *NAME, u8 *WIDGET);
PORT_C_END

static inline void append_camera_text(StrRaw *STRING, const char *TEXT) {
  StrAppendChars(STRING, (sptr)TEXT, strlen(TEXT));
}

static inline void append_camera_field(StrRaw *STRING, const char *KEY, const StrRaw *VALUE) {
  append_camera_text(STRING, "\011");
  append_camera_text(STRING, KEY);
  append_camera_text(STRING, "\011");
  StrAppend(STRING, VALUE, 0, -1);
  append_camera_text(STRING, "\015\012");
}

PORT_C_ENTRY void CameraAnimeWrite(Widget801CE440 *CAMERA, const StrRaw *NAME) {
  if (CAMERA == NULL || NAME->data == NULL) {
    return;
  }
  StrRaw STRING;
  port_str_init(&STRING, "#\015\012");
  append_camera_text(&STRING, "# \203J\203\201\203\211\203A\203j\203\201\201[\203V\203\207\203\223 ");
  StrAppend(&STRING, &CAMERA->CAPTION, 0, -1);
  append_camera_text(&STRING, "\015\012#\015\012\015\012{\015\012\011class\011CameraAnime\015\012");
  append_camera_field(&STRING, "name", &CAMERA->Widget800DFFEC::NAME);
  append_camera_field(&STRING, "folder", &CAMERA->FOLDER);
  append_camera_field(&STRING, "caption", &CAMERA->CAPTION);
  StrRaw CAMERA_NAME = {};
  if (CAMERA->CAMERA != NULL) {
    WidgetGetName(&CAMERA_NAME, (u8 *)CAMERA->CAMERA);
  }
  append_camera_field(&STRING, "camera", &CAMERA_NAME);
  port_str_destroy(&CAMERA_NAME, -1);
  s32 COUNT = CAMERA->NUM < CAMERA->KEYS.SIZE ? CAMERA->NUM : CAMERA->KEYS.SIZE;
  if (COUNT < 0 || CAMERA->KEYS.DATA == NULL) {
    COUNT = 0;
  }
  char BUFFER[0x100];
  sprintf(BUFFER, "\011num\011\011%d\015\012", COUNT);
  append_camera_text(&STRING, BUFFER);
  for (s32 i = 0; i < COUNT; ++i) {
    const Key801CE440 *KEY = &CAMERA->KEYS.DATA[i];
    sprintf(BUFFER, "\011pos\011\011%.2f, %.2f, %.2f\015\012", KEY->X, KEY->Y, KEY->Z);
    append_camera_text(&STRING, BUFFER);
    sprintf(BUFFER, "\011rot\011\011%.2f, %.2f, %.2f\015\012", KEY->ROTATION_X, KEY->ROTATION_Y, KEY->ROTATION_Z);
    append_camera_text(&STRING, BUFFER);
    sprintf(BUFFER, "\011dist\011%.2f\015\012", KEY->DISTANCE);
    append_camera_text(&STRING, BUFFER);
    sprintf(BUFFER, "\011time\011%d\015\012", KEY->TICKS);
    append_camera_text(&STRING, BUFFER);
  }
  append_camera_text(&STRING, "}\015\012\015\012\\\015\012");
  V8028EBB8 STREAM(STRING.data, STRING.size);
  STREAM.CUR += STRING.size;
  StreamSave(&STREAM, NAME->data);
  port_str_destroy(&STRING, -1);
}
#endif
#pragma pop

/* tu file CameraAnimeRemoveKey */
#pragma push
#pragma force_active on
#ifdef __MWERKS__
// takes a key out of an animation
void CameraAnimeRemoveKey(char *OBJECT, sptr INDEX) {
  extern void *CameraKeysErase(void *KEYS, void *POSITION);
    Widget801CE440 *ANIMATION = (Widget801CE440 *)OBJECT;
    Key801CE440 *KEYS;

    if (INDEX < (s32) ANIMATION->NUM) {
        KEYS = ANIMATION->KEYS.DATA;
        CameraKeysErase(&ANIMATION->KEYS, KEYS + INDEX);
        ANIMATION->NUM = (s32) (ANIMATION->NUM - 1);
    }
}
#else
void CameraAnimeRemoveKey(char *OBJECT, sptr INDEX) {
    Widget801CE440 *ANIMATION = (Widget801CE440 *)OBJECT;
    if (INDEX >= 0 && INDEX < ANIMATION->NUM) {
        CameraKeysErase(&ANIMATION->KEYS, ANIMATION->KEYS.DATA + INDEX);
        ANIMATION->NUM--;
    }
}
#endif
#pragma pop

/* tu file CameraAnimeInsertKey */
#pragma push
#pragma force_active on
#ifdef __MWERKS__
// puts a key behind the one at AFTER, or at the end
void CameraAnimeInsertKey(char *OBJECT, sptr AFTER, sptr KEY) {
  extern void CameraKeysInsert(void *KEYS, void *POSITION, u32 COUNT, void *VALUE);
    Widget801CE440 *ANIMATION = (Widget801CE440 *)OBJECT;
    sptr INDEX;

    INDEX = AFTER + 1;
    if (INDEX < (s32) ANIMATION->NUM) {
        CameraKeysInsert(&ANIMATION->KEYS, ANIMATION->KEYS.DATA + INDEX, 1, (void *)KEY);
    } else {
        CameraKeysInsert(&ANIMATION->KEYS, ANIMATION->KEYS.DATA + ANIMATION->KEYS.SIZE, 1, (void *)KEY);
    }
    ANIMATION->NUM = (s32) (ANIMATION->NUM + 1);
}
#else
void CameraAnimeInsertKey(char *OBJECT, sptr AFTER, sptr KEY) {
    Widget801CE440 *ANIMATION = (Widget801CE440 *)OBJECT;
    const sptr INDEX = AFTER + 1;
    Vec801CE440 *KEYS = &ANIMATION->KEYS;
    Key801CE440 *POSITION = KEYS->DATA;
    if (POSITION != NULL) {
        POSITION += INDEX >= 0 && INDEX < ANIMATION->NUM ? INDEX : KEYS->SIZE;
    }
    CameraKeysInsert(KEYS, POSITION, 1, (const Key801CE440 *)KEY);
    ANIMATION->NUM++;
}
#endif
#pragma pop

/* tu file CameraAnimeShowKey */
/* tu file CameraAnimeKey */
/* tu file CameraAnimeKeyCount */
/* tu file CameraAnimeSetCamera */
/* tu file CameraAnimeGetCamera */
/* tu file CameraAnimePlay */
/* tu file CameraAnimeFolder */
/* tu file CameraAnimeCaption */

/* tu file CameraAnimeUpdate */
#pragma push
/* tu file CameraAnimeShowKey */
#pragma push
#pragma cplusplus on

extern "C" {
extern const f32 lbl_803798A8;
}

#ifdef PORT_GAME_SDK
struct Vec {
  f32 x, y, z;
  Vec() { z = lbl_803798A8; y = lbl_803798A8; x = lbl_803798A8; }
};
#endif

struct NameString {
  u32 SIZE, CAPACITY, DATA;
};

extern "C" {
u8 SceneCameraIsOn(void *CAMERA);
s32 LayoutSelectCamera(void *LAYOUT, void *NAME);
void *SceneCameraGetAnimation(void *CAMERA);
void SceneCameraSetAnimation(void *CAMERA, sptr ANIMATION);
void SceneCameraSelectTarget(void *CAMERA, s32 INDEX);
#ifdef __MWERKS__
void SceneCameraMoveTo(void *CAMERA, Vec OFFSET, Vec ROTATION, void *TICKS, f32 DISTANCE);
#else
void SceneCameraMoveTo(Widget800E9CB0 *CAMERA, const Vec *OFFSET, const Vec *ROTATION, s32 FRAMES, f32 DISTANCE);
#endif

static inline Key801CE440 *key_at(Widget801CE440 *ANIMATION, sptr INDEX) {
  if (INDEX < ANIMATION->NUM) {
    return &ANIMATION->KEYS.DATA[INDEX];
  }
  return 0;
}
}

#pragma force_active on
extern "C" {
// shows one key: turns the camera of the animation on, stops the animation it is in and puts it there at once
#ifdef __MWERKS__
void CameraAnimeShowKey(Widget801CE440 *ANIMATION, sptr INDEX) {
  Vec OFFSET;
  Vec ROTATION;
  void *LAYOUT = ANIMATION->BASE.RES;
  Key801CE440 *KEY = key_at(ANIMATION, INDEX);
  if (KEY != 0 && ANIMATION->CAMERA != 0) {
    Widget801CE440 *PLAYING;
    if (!SceneCameraIsOn(ANIMATION->CAMERA)) {
      NameString NAME;
      (*(void (*)(NameString *NAME, void *WIDGET))&WidgetGetName)(&NAME, ANIMATION->CAMERA);
      LayoutSelectCamera(LAYOUT, &NAME);
      (*(void *(*)(NameString *NAME, s16 FLAGS))&__dt__3StrFv)(&NAME, -1);
    }
    PLAYING = (Widget801CE440 *)SceneCameraGetAnimation(ANIMATION->CAMERA);
    if (PLAYING != 0 && PLAYING->CAMERA != 0) {
      PLAYING->KEY = -1;
      SceneCameraSetAnimation(PLAYING->CAMERA, 0);
    }
    SceneCameraSelectTarget(ANIMATION->CAMERA, 0);
    f32 DISTANCE;
    OFFSET.x = KEY->X;
    OFFSET.y = KEY->Y;
    OFFSET.z = KEY->Z;
    ROTATION.x = KEY->ROTATION_X;
    ROTATION.y = KEY->ROTATION_Y;
    ROTATION.z = KEY->ROTATION_Z;
    DISTANCE = KEY->DISTANCE;
    SceneCameraMoveTo(ANIMATION->CAMERA, OFFSET, ROTATION, 0, DISTANCE);
  }
}
#else
void CameraAnimeShowKey(Widget801CE440 *CAMERA, sptr INDEX) {
  Widget800E9CB0 *OBJECT = static_cast<Widget800E9CB0 *>(CAMERA->CAMERA);
  if (OBJECT == NULL || INDEX < 0 || INDEX >= CAMERA->NUM || INDEX >= CAMERA->KEYS.SIZE) {
    return;
  }
  const Key801CE440 *KEY = &CAMERA->KEYS.DATA[INDEX];
  if (!SceneCameraIsOn(OBJECT)) {
    StrRaw NAME;
    WidgetGetName(&NAME, (u8 *)OBJECT);
    LayoutSelectCamera(CAMERA->RES, &NAME);
    port_str_destroy(&NAME, -1);
  }
  Widget801CE440 *MOTION = static_cast<Widget801CE440 *>(SceneCameraGetAnimation(OBJECT));
  if (MOTION != NULL && MOTION->CAMERA != NULL) {
    MOTION->KEY = -1;
    SceneCameraSetAnimation(MOTION->CAMERA, 0);
  }
  SceneCameraSelectTarget(OBJECT, 0);
  Vec POSITION;
  POSITION.x = KEY->X;
  POSITION.y = KEY->Y;
  POSITION.z = KEY->Z;
  Vec ROTATION;
  ROTATION.x = KEY->ROTATION_X;
  ROTATION.y = KEY->ROTATION_Y;
  ROTATION.z = KEY->ROTATION_Z;
  SceneCameraMoveTo(OBJECT, &POSITION, &ROTATION, 0, KEY->DISTANCE);
}
#endif
#pragma force_active off
}
#pragma pop

/* tu file CameraAnimeKey */
#pragma push
#pragma force_active on
// a key, NULL past the end
#ifdef __MWERKS__
sptr CameraAnimeKey(void *ANIMATION, sptr INDEX) {
    if (INDEX < (s32) ((Widget801CE440 *)ANIMATION)->NUM) {
        return (sptr)(((Widget801CE440 *)ANIMATION)->KEYS.DATA + INDEX);
    }
    return 0;
}
#else
sptr CameraAnimeKey(void *ANIMATION, sptr INDEX) {
    const Widget801CE440 *CAMERA = (const Widget801CE440 *)ANIMATION;
    if (INDEX >= 0 && INDEX < CAMERA->NUM && INDEX < CAMERA->KEYS.SIZE) {
        return (sptr)&CAMERA->KEYS.DATA[INDEX];
    }
    return 0;
}
#endif
#pragma pop

/* tu file CameraAnimeKeyCount */
#pragma push
#pragma force_active on
// the number of keys
s32 CameraAnimeKeyCount(void *ANIMATION) {
    return ((const Widget801CE440 *)ANIMATION)->NUM;
}
#pragma pop

/* tu file CameraAnimeSetCamera */
#pragma push
struct Obj_fn_800E87AC;
PORT_C_BEGIN
void *LayoutFindCamera(struct Obj_fn_800E87AC *LAYOUT, void *NAME);
PORT_C_END

#pragma force_active on
// gives it another camera of the same layout
void CameraAnimeSetCamera(void *ANIMATION, StrRaw *NAME) {
#ifdef __MWERKS__
    ((Widget801CE440 *)ANIMATION)->CAMERA = LayoutFindCamera(((Widget801CE440 *)ANIMATION)->BASE.RES, NAME);
#else
    Widget801CE440 *CAMERA = (Widget801CE440 *)ANIMATION;
    CAMERA->CAMERA = LayoutFindCamera((Obj_fn_800E87AC *)CAMERA->RES, NAME);
#endif
}
#pragma pop

/* tu file CameraAnimeGetCamera */
#pragma push
#pragma force_active on
void *CameraAnimeGetCamera(void *ANIMATION) {
    return ((Widget801CE440 *)ANIMATION)->CAMERA;
}
#pragma pop

/* tu file CameraAnimePlay */
#pragma push
/* tu file CameraAnimePlay */
#pragma push
#pragma cplusplus on

#pragma use_lmw_stmw on
#pragma pool_strings on
#include "game/strraw.h"
#ifdef __MWERKS__
struct AnimationSlots {
  u8 PAD0[0x40];
  virtual void update(s32 CONTEXT);
};
#endif
extern "C" {
void *SceneCameraGetTargetWidget(void *CAMERA);
#ifdef __MWERKS__
void StrSubstring(StrRaw *PART, StrRaw *STRING, u32 START, u32 LENGTH);
#else
#include "game/strraw.h"
#endif
void *StrAssign(void *DEST, void *SOURCE, u32 START, u32 LENGTH);
s32 StrCompare(StrRaw *STRING, u32 START, u32 LENGTH, const char *TEXT, u32 TEXT_LENGTH);
#ifdef __MWERKS__
void ActorWidgetStartMotion(void *ACTOR, const char *MOTION, u8 LOOP, u8 KEEP, u8 BLEND, s32 TICKS, f32 SPEED);
#endif
extern const f32 lbl_803798AC;
}

#ifdef __MWERKS__
#define ANIMATION_OF(OBJECT) ((Widget801CE440 *)(OBJECT))
// the destructor of a string, which is declared for the string class
#define DROP_STRING (*(void (*)(StrRaw *STRING, s32 FLAGS))&(*(void (*)(StrRaw *STRING, s32 FLAGS))&__dt__3StrFv))
#endif

extern "C" {
static inline s32 compare(StrRaw *STRING, const char *TEXT, u32 LENGTH) {
  return StrCompare(STRING, 0, STRING->size, TEXT, LENGTH);
}
}

#pragma optimization_level 2
#pragma opt_common_subs off
#pragma force_active on
extern "C" {
// plays an animation with the camera it names, INDEX says which of the camera's names it looks at. with MOTION the
// actor it looks at also starts to move. the caption gives the motion's name: its last letter is the class, what is in
// the middle the motion. the letter for spear becomes "sp" and movement becomes "run", the names the models have
#ifdef __MWERKS__
void CameraAnimePlay(u8 *OBJECT, s32 INDEX, s8 MIRROR_ROTATION, s8 MIRROR_X, u8 MOTION) {
  StrRaw CLASS_WORD;
  StrRaw MOTION_WORD;
  StrRaw NAME;
  StrRaw LAST_TWO;
  StrRaw WITH_LINE;
  StrRaw MIDDLE;
  void *LAYOUT;
  void *PLAYING;
  void *ACTOR;
  u32 LENGTH;

  LAYOUT = ANIMATION_OF(OBJECT)->BASE.RES;
  if (ANIMATION_OF(OBJECT)->CAMERA == NULL) {
    return;
  }
  if (SceneCameraIsOn(ANIMATION_OF(OBJECT)->CAMERA) == 0) {
    (*(void (*)(StrRaw *NAME, void *WIDGET))&(*(void (*)(StrRaw *NAME, void *WIDGET))&WidgetGetName))(&NAME, ANIMATION_OF(OBJECT)->CAMERA);
    LayoutSelectCamera(LAYOUT, &NAME);
    DROP_STRING(&NAME, -1);
  }
  PLAYING = SceneCameraGetAnimation(ANIMATION_OF(OBJECT)->CAMERA);
  if (PLAYING != NULL && ANIMATION_OF(PLAYING)->CAMERA != NULL) {
    ANIMATION_OF(PLAYING)->KEY = -1;
    SceneCameraSetAnimation(ANIMATION_OF(PLAYING)->CAMERA, (s32)NULL);
  }
  SceneCameraSelectTarget(ANIMATION_OF(OBJECT)->CAMERA, INDEX);
  SceneCameraSetAnimation(ANIMATION_OF(OBJECT)->CAMERA, (sptr)OBJECT);
  if (MOTION) {
    CLASS_WORD.cap = 0;
    CLASS_WORD.size = 0;
    CLASS_WORD.data = 0;
    CLASS_WORD.cap = 0;
    MOTION_WORD.cap = 0;
    MOTION_WORD.size = 0;
    MOTION_WORD.data = 0;
    MOTION_WORD.cap = 0;
    ACTOR = SceneCameraGetTargetWidget(ANIMATION_OF(OBJECT)->CAMERA);
    if (ACTOR != NULL) {
      LENGTH = ANIMATION_OF(OBJECT)->CAPTION.size;
      StrSubstring(&LAST_TWO, &ANIMATION_OF(OBJECT)->CAPTION, LENGTH - 2, 2);
      (*(void (*)(StrRaw *SUM, StrRaw *STRING, const char *TEXT))&StrConcatChars)(&WITH_LINE, &LAST_TWO, ("_"));
      StrAssign(&CLASS_WORD, &WITH_LINE, 0, -1);
      DROP_STRING(&WITH_LINE, -1);
      DROP_STRING(&LAST_TWO, -1);
      if (compare(&CLASS_WORD, ("\221\204_"), strlen(("\221\204_"))) == 0) {
        StrAssignChars(&CLASS_WORD, (sptr)("sp_"), strlen(("sp_")));
      }
      StrSubstring(&MIDDLE, &ANIMATION_OF(OBJECT)->CAPTION, 5, LENGTH - 8);
      StrAssign(&MOTION_WORD, &MIDDLE, 0, -1);
      DROP_STRING(&MIDDLE, -1);
      if (compare(&MOTION_WORD, ("\210\332\223\256"), strlen(("\210\332\223\256"))) == 0) {
        StrAssignChars(&MOTION_WORD, (sptr)("\221\226\202\350"), strlen(("\221\226\202\350")));
      }
      StrAppend((Str *)&CLASS_WORD, (const Str *)&MOTION_WORD, 0, -1);
      ActorWidgetStartMotion((struct Actor800E68A4 *)ACTOR, StrChars(&CLASS_WORD), 0, 1, 0, 0xA, lbl_803798AC);
    }
    DROP_STRING(&MOTION_WORD, -1);
    DROP_STRING(&CLASS_WORD, -1);
  }
  ANIMATION_OF(OBJECT)->KEY = 0;
  ANIMATION_OF(OBJECT)->MIRROR_ROTATION = MIRROR_ROTATION;
  ANIMATION_OF(OBJECT)->MIRROR_X = MIRROR_X;
  ((AnimationSlots *)OBJECT)->update(1);
}
#else
static void play_camera_key(Widget801CE440 *ANIMATION);

PORT_C_ENTRY void port_camera_select(struct ResIface *RES, const StrRaw *NAME);

void port_camera_play(Widget801CE440 *ANIMATION, s32 INDEX, s8 MIRROR_ROTATION, s8 MIRROR_X, u8 MOTION) {
  if (ANIMATION == NULL || ANIMATION->CAMERA == NULL) {
    return;
  }
  Widget800E9CB0 *CAMERA = static_cast<Widget800E9CB0 *>(ANIMATION->CAMERA);
  if (!CAMERA->ENABLED) {
    port_camera_select(ANIMATION->RES, &CAMERA->Widget800DFFEC::NAME);
  }
  Widget801CE440 *PREVIOUS = CAMERA->ANIMATION;
  if (PREVIOUS != NULL && PREVIOUS->CAMERA != NULL) {
    PREVIOUS->KEY = -1;
    static_cast<Widget800E9CB0 *>(PREVIOUS->CAMERA)->ANIMATION = NULL;
  }
  CAMERA->INDEX = INDEX;
  CAMERA->ANIMATION = ANIMATION;

  const StrRaw *CAPTION = &ANIMATION->CAPTION;
  if (MOTION != 0 && CAPTION->size >= 8) {
    void *ACTOR = SceneCameraGetTargetWidget(CAMERA);
    if (ACTOR != NULL) {
      StrRaw PREFIX;
      StrRaw ACTION;
      StrSubstring(&PREFIX, CAPTION, CAPTION->size - 2, 2);
      StrAppendChars(&PREFIX, (sptr)"_", 1);
      if (compare(&PREFIX, "\221\204_", 3) == 0) {
        StrAssignChars(&PREFIX, (sptr)"sp_", 3);
      }
      StrSubstring(&ACTION, CAPTION, 5, CAPTION->size - 8);
      if (compare(&ACTION, "\210\332\223\256", 4) == 0) {
        StrAssignChars(&ACTION, (sptr)"\221\226\202\350", 4);
      }
      StrAppend(&PREFIX, &ACTION, 0, -1);
      ActorWidgetStartMotion(static_cast<struct Actor800E68A4 *>(ACTOR), PREFIX.data, 0, 1, 0, 0xA, lbl_803798AC);
      port_str_destroy(&ACTION, -1);
      port_str_destroy(&PREFIX, -1);
    }
  }
  ANIMATION->KEY = 0;
  ANIMATION->MIRROR_ROTATION = MIRROR_ROTATION;
  ANIMATION->MIRROR_X = MIRROR_X;
  play_camera_key(ANIMATION);
}

void CameraAnimePlay(u8 *OBJECT, s32 INDEX, s8 MIRROR_ROTATION, s8 MIRROR_X, u8 MOTION) {
  port_camera_play(reinterpret_cast<Widget801CE440 *>(OBJECT), INDEX, MIRROR_ROTATION, MIRROR_X, MOTION);
}
#endif
#pragma force_active off
}
#pragma pop
#pragma pop

/* tu file CameraAnimeFolder */
#pragma push
#ifdef __MWERKS__
void *StrCopy(void *STRING, void *SOURCE);
#endif

#pragma force_active on
// a copy of its folder
#ifdef __MWERKS__
void CameraAnimeFolder(void *OUT, sptr ANIMATION) {
  StrCopy(OUT, &((Widget801CE440 *)ANIMATION)->FOLDER);
}
#else
PORT_C_ENTRY void CameraAnimeFolder(StrRaw *RESULT, const Widget801CE440 *CAMERA) {
  *RESULT = {};
  StrAppend(RESULT, &CAMERA->FOLDER, 0, -1);
}
#endif
#pragma pop

/* tu file CameraAnimeCaption */
#pragma push
#pragma force_active on
// a copy of its caption
#ifdef __MWERKS__
void CameraAnimeCaption(void *OUT, sptr ANIMATION) {
  StrCopy(OUT, &((Widget801CE440 *)ANIMATION)->CAPTION);
}
#else
PORT_C_ENTRY void CameraAnimeCaption(StrRaw *RESULT, const Widget801CE440 *CAMERA) {
  *RESULT = {};
  StrAppend(RESULT, &CAMERA->CAPTION, 0, -1);
}
#endif
#pragma pop

/* tu file CameraAnimeUpdate */
#pragma push
#pragma cplusplus on

struct Direction {
  f32 x;
  f32 y;
  f32 z;
  Direction() {}
  Direction(f32 X, f32 Y, f32 Z) { z = Z; y = Y; x = X; }
  Direction &operator=(const Direction &OTHER) { x = OTHER.x; y = OTHER.y; z = OTHER.z; return *this; }
};

// Key801CE440 and Widget801CE440 with that vector
struct ViewKey {
  Direction OFFSET;
  Direction ROTATION;
  f32 DISTANCE;
  s32 TICKS;
};

struct PlayedAnimation {
  u8 PAD0[0x50];
  ViewKey *KEYS;
  u8 PAD54[0x18];
  void *CAMERA;
  s32 COUNT;
  s32 KEY;
  u8 MIRROR_ROTATION;
  u8 MIRROR_X;
};

extern "C" {
u8 SceneCameraMoves(void *CAMERA);
extern const f32 lbl_803798B0;
extern const f32 lbl_803798B4;
extern const f32 lbl_803798B8;
}

#pragma force_active on
extern "C" {
// a tick of an animation: once the camera has arrived it goes to the next key. it ends when another camera was turned
// on
#ifdef __MWERKS__
void CameraAnimeUpdate(PlayedAnimation *ANIMATION) {
  Direction OFFSET(lbl_803798A8, lbl_803798A8, lbl_803798A8);
  Direction ROTATION(lbl_803798A8, lbl_803798A8, lbl_803798A8);
  ViewKey *KEY;
  f32 DISTANCE;
  s32 TICKS;

  if (ANIMATION->CAMERA != NULL && ANIMATION->KEY >= 0) {
    if (!SceneCameraIsOn(ANIMATION->CAMERA)) {
      ANIMATION->KEY = -1;
      return;
    }
    if (ANIMATION->KEY == 0 || !SceneCameraMoves(ANIMATION->CAMERA)) {
      KEY = &ANIMATION->KEYS[ANIMATION->KEY];
      OFFSET = KEY->OFFSET;
      ROTATION = KEY->ROTATION;
      DISTANCE = KEY->DISTANCE;
      TICKS = KEY->TICKS;
      if (ANIMATION->MIRROR_ROTATION) {
        ROTATION.y = lbl_803798B0 - (ROTATION.y - lbl_803798B4);
      }
      if (ANIMATION->MIRROR_X) {
        OFFSET.x *= lbl_803798B8;
      }
      (*(void (*)(void *CAMERA, Direction OFFSET, Direction ROTATION, f32 DISTANCE, s32 TICKS))&(*(void (*)(void *CAMERA, Direction OFFSET, Direction ROTATION, f32 DISTANCE, s32 TICKS))&SceneCameraMoveTo))(ANIMATION->CAMERA, OFFSET, ROTATION, DISTANCE, TICKS);
      ANIMATION->KEY++;
      if (ANIMATION->KEY >= ANIMATION->COUNT) {
        ANIMATION->KEY = -1;
      }
    }
  }
}
#else
static void play_camera_key(Widget801CE440 *ANIMATION) {
  Widget800E9CB0 *CAMERA = static_cast<Widget800E9CB0 *>(ANIMATION->CAMERA);
  const s32 INDEX = ANIMATION->KEY;
  if (CAMERA == NULL || INDEX < 0) {
    return;
  }
  if (!CAMERA->ENABLED || INDEX >= ANIMATION->NUM || INDEX >= ANIMATION->KEYS.SIZE) {
    ANIMATION->KEY = -1;
    return;
  }
  if (INDEX != 0 && SceneCameraMoves(CAMERA)) {
    return;
  }
  const Key801CE440 *KEY = &ANIMATION->KEYS.DATA[INDEX];
  Vec POSITION;
  POSITION.x = KEY->X;
  POSITION.y = KEY->Y;
  POSITION.z = KEY->Z;
  Vec ROTATION;
  ROTATION.x = KEY->ROTATION_X;
  ROTATION.y = KEY->ROTATION_Y;
  ROTATION.z = KEY->ROTATION_Z;
  if (ANIMATION->MIRROR_ROTATION) {
    ROTATION.y = lbl_803798B0 - (ROTATION.y - lbl_803798B4);
  }
  if (ANIMATION->MIRROR_X) {
    POSITION.x *= lbl_803798B8;
  }
  SceneCameraMoveTo(CAMERA, &POSITION, &ROTATION, KEY->TICKS, KEY->DISTANCE);
  ++ANIMATION->KEY;
  if (ANIMATION->KEY >= ANIMATION->NUM) {
    ANIMATION->KEY = -1;
  }
}

void CameraAnimeUpdate(Widget801CE440 *ANIMATION) {
  play_camera_key(ANIMATION);
}
#endif
#pragma force_active off
}
#pragma pop
#pragma pop

/* tu file CameraAnimeConstruct */
#pragma push
#pragma cplusplus on
#include "game/widget/cfg_val.h"
#include "game/battle/camera_anime_widget.h"
extern "C" {
CfgVal TexDbFind(void *ENTRY, StrRaw *KEY);
s32 TexDbNextRow(void *ENTRY);
CfgVal TexDbGetValue(void *ENTRY);
StrRaw *__ct__3StrFPCcRC5Alloc(StrRaw *STRING, char *TEXT, void *ALLOCATOR);
}

static inline StrRaw *assign(StrRaw *STRING, const char *TEXT) {
  return (StrRaw *)StrAssignChars(STRING, (sptr) TEXT, strlen(TEXT));
}

static inline void init(StrRaw *STRING) {
  STRING->cap = 0;
  STRING->size = 0;
  STRING->data = 0;
  STRING->cap = 0;
}

static inline void init_member(StrRaw *STRING) {
  STRING->size = 0;
  STRING->cap = 0;
  STRING->data = 0;
  STRING->cap = 0;
}

static inline s32 compare(StrRaw *STRING, char *TEXT) {
  u32 LENGTH = strlen(TEXT);
  StrRaw *OTHER = STRING;
  return StrCompare(OTHER, 0, OTHER->size, TEXT, LENGTH);
}

extern "C" {
// reads the four lines of a key: "pos", "rot", "dist" and "time"
static inline void read_key(Widget801CE440 *ANIMATION, void *ENTRY) {
#ifdef __MWERKS__
  extern void CameraKeysInsert(void *KEYS, void *POSITION, u32 COUNT, void *VALUE);
#endif
  Key801CE440 KEY;
  CfgVal VALUE = TexDbGetValue(ENTRY);
  KEY.X = VALUE.fs[0];
  KEY.Y = VALUE.fs[1];
  KEY.Z = VALUE.fs[2];
  TexDbNextRow(ENTRY);
  VALUE = TexDbGetValue(ENTRY);
  KEY.ROTATION_X = VALUE.fs[0];
  KEY.ROTATION_Y = VALUE.fs[1];
  KEY.ROTATION_Z = VALUE.fs[2];
  TexDbNextRow(ENTRY);
  KEY.DISTANCE = TexDbGetValue(ENTRY).fs[0];
  TexDbNextRow(ENTRY);
  KEY.TICKS = TexDbGetValue(ENTRY).w[0];
  TexDbNextRow(ENTRY);
#ifdef __MWERKS__
  CameraKeysInsert(&ANIMATION->KEYS, ANIMATION->KEYS.DATA + ANIMATION->KEYS.SIZE, 1, &KEY);
#else
  CameraKeysInsert(&ANIMATION->KEYS, ANIMATION->KEYS.DATA ? ANIMATION->KEYS.DATA + ANIMATION->KEYS.SIZE : NULL, 1, &KEY);
#endif
}
}

#pragma opt_common_subs off
#pragma opt_propagation off
#pragma force_active on
// the constructor. an animation without a folder takes the first four letters of its caption, the ones in front of "_"
#ifdef __MWERKS__
extern "C" Widget801CE440 *CameraAnimeConstruct(Widget801CE440 *ANIMATION, void *LAYOUT, void *ENTRY) {
  StrRaw CAMERA_NAME;
  s32 i;
  void *SOURCE;

  WidgetCreateFromConfig((Widget800DFFEC *)ANIMATION, (struct ResIface *)LAYOUT, ENTRY);
  ANIMATION->BASE.VT = VTABLE_ADDRESS_8028E1BC(lbl_802A2550);
  SOURCE = LAYOUT;
  ANIMATION->KEYS.CAP = 0;
  ANIMATION->KEYS.SIZE = 0;
  ANIMATION->KEYS.DATA = 0;
  init_member(&ANIMATION->CAPTION);
  init_member(&ANIMATION->FOLDER);
  init(&CAMERA_NAME);
  {
    StrRaw KEY;
    u8 ALLOCATOR[4];
    __ct__3StrFPCcRC5Alloc(&KEY, "caption", ALLOCATOR);
    assign(&ANIMATION->CAPTION, TexDbFind(ENTRY, &KEY).s);
    (*(void (*)(StrRaw *STRING, s32 FLAGS))&__dt__3StrFv)(&KEY, -1);
  }
  {
    StrRaw KEY;
    u8 ALLOCATOR[4];
    __ct__3StrFPCcRC5Alloc(&KEY, "folder", ALLOCATOR);
    assign(&ANIMATION->FOLDER, TexDbFind(ENTRY, &KEY).s);
    (*(void (*)(StrRaw *STRING, s32 FLAGS))&__dt__3StrFv)(&KEY, -1);
  }
  if (compare(&ANIMATION->FOLDER, "") == 0 && *StrGetChar(&ANIMATION->CAPTION, 4) == '_') {
    StrRaw FIRST_FOUR;
    StrSubstring(&FIRST_FOUR, &ANIMATION->CAPTION, 0, 4);
    StrAssign(&ANIMATION->FOLDER, &FIRST_FOUR, 0, -1);
    (*(void (*)(StrRaw *STRING, s32 FLAGS))&__dt__3StrFv)(&FIRST_FOUR, -1);
  }
  {
    StrRaw KEY;
    u8 ALLOCATOR[4];
    __ct__3StrFPCcRC5Alloc(&KEY, "camera", ALLOCATOR);
    assign(&CAMERA_NAME, TexDbFind(ENTRY, &KEY).s);
    (*(void (*)(StrRaw *STRING, s32 FLAGS))&__dt__3StrFv)(&KEY, -1);
  }
  ANIMATION->CAMERA = LayoutFindCamera((Obj_fn_800E87AC *)SOURCE, &CAMERA_NAME);
  {
    StrRaw KEY;
    u8 ALLOCATOR[4];
    __ct__3StrFPCcRC5Alloc(&KEY, "num", ALLOCATOR);
    ANIMATION->NUM = TexDbFind(ENTRY, &KEY).w[0];
    (*(void (*)(StrRaw *STRING, s32 FLAGS))&__dt__3StrFv)(&KEY, -1);
  }
  TexDbNextRow(ENTRY);
  for (i = 0; i < ANIMATION->NUM; i++) {
    read_key(ANIMATION, ENTRY);
  }
  ANIMATION->KEY = -1;
  ANIMATION->MIRROR_ROTATION = 0;
  ANIMATION->MIRROR_X = 0;
  (*(void (*)(StrRaw *STRING, s32 FLAGS))&__dt__3StrFv)(&CAMERA_NAME, -1);
  return ANIMATION;
}
#endif
#include "game/proto/battle_functions.h"
#ifndef __MWERKS__
Widget801CE440::Widget801CE440(ResIface *SOURCE, Rec800C9A50 *CONFIG)
  : Widget800DFFEC(SOURCE, CONFIG), KEYS(), CAPTION(), FOLDER(), CAMERA(NULL), NUM(0), KEY(-1), MIRROR_ROTATION(0), MIRROR_X(0) {
  port_str_init(&CAPTION, port_texdb_value(CONFIG, "caption").s);
  port_str_init(&FOLDER, port_texdb_value(CONFIG, "folder").s);
  if (FOLDER.size == 0 && CAPTION.size > 4 && CAPTION.data[4] == '_') {
    StrAppend(&FOLDER, &CAPTION, 0, 4);
  }
  if (SOURCE != NULL) CAMERA = SOURCE->v2("Camera", port_texdb_value(CONFIG, "camera").s);
  NUM = port_texdb_value(CONFIG, "num").i;
  TexDbNextRow(CONFIG);
  for (s32 i = 0; i < NUM; ++i) read_key(this, CONFIG);
}

Widget801CE440::~Widget801CE440() {
  port_str_destroy(&FOLDER, -1);
  port_str_destroy(&CAPTION, -1);
  CameraKeysDestroy(&KEYS, 0);
}

void Widget801CE440::v0() {
  CameraAnimeUpdate(this);
}

extern "C" Widget801CE440 *CameraAnimeConstruct(Widget801CE440 *WIDGET, void *SOURCE, void *CONFIG) {
  return ::new (WIDGET) Widget801CE440(static_cast<ResIface *>(SOURCE), static_cast<Rec800C9A50 *>(CONFIG));
}
#endif
#pragma pop

/* tu file CameraKeysErase */
#pragma push
static inline void copy_keys(Key801CE440 *FIRST, Key801CE440 *END, Key801CE440 *DEST) {
  for (; FIRST < END; FIRST++, DEST++) {
    DEST->X = FIRST->X;
    DEST->Y = FIRST->Y;
    DEST->Z = FIRST->Z;
    DEST->ROTATION_X = FIRST->ROTATION_X;
    DEST->ROTATION_Y = FIRST->ROTATION_Y;
    DEST->ROTATION_Z = FIRST->ROTATION_Z;
    DEST->DISTANCE = FIRST->DISTANCE;
    DEST->TICKS = FIRST->TICKS;
  }
}

#pragma force_active on
// takes a key out of the array
PORT_C_ENTRY Key801CE440 *CameraKeysErase(Vec801CE440 *KEYS, Key801CE440 *POSITION) {
  Key801CE440 *END = KEYS->DATA + KEYS->SIZE;
  if (END - POSITION - 1 != 0) copy_keys(POSITION + 1, END, POSITION);
  KEYS->SIZE--;
  return POSITION;
}
#pragma pop

/* tu file CameraKeysInsert */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

struct KeyValues {
  f32 X, Y, Z, ROTATION_X, ROTATION_Y, ROTATION_Z, DISTANCE;
  s32 TICKS;
};

struct GrowingKeys {
  u32 CAPACITY;
  u32 SIZE;
  KeyValues *DATA;
  GrowingKeys() : CAPACITY(0), SIZE(0), DATA(0) {}
};

#ifdef __MWERKS__
inline void *operator new(PORT_SIZE_T, void *STORAGE) { return STORAGE; }
#endif

extern "C" {
#ifdef __MWERKS__
void __dl__FPv(void *BLOCK);
#endif
void CameraKeysClear(GrowingKeys *KEYS);
#ifdef PORT_GAME_SDK
void abort(void);
s32 fprintf(void *STREAM, const char *FORMAT, ...);
#include <ansi_files.h>
#endif
}

static inline void construct(KeyValues *DEST, const KeyValues &SOURCE) {
  new (DEST) KeyValues(SOURCE);
}

#pragma force_active on
// puts COUNT copies of a key into the array before POSITION. a full array moves to one of twice the size
#ifdef __MWERKS__
extern "C" void CameraKeysInsert(GrowingKeys *KEYS, KeyValues *POSITION, u32 COUNT, const KeyValues *VALUE) {
  KeyValues *END;
  KeyValues *OLD_END;
  KeyValues *FILL;
  KeyValues *DEST;
  KeyValues *SOURCE;
  KeyValues *STORAGE;
  u32 NEW_SIZE;
  u32 SIZE;
  const KeyValues *COPIED;
  u32 CAPACITY;
  KeyValues *NEW_END;
  KeyValues *MOVED;
  u32 BEHIND;
  KeyValues *TAIL;
  KeyValues *TAIL_DEST;
  KeyValues *GAP;

  if (COUNT == 0) {
    return;
  }
  if (COUNT > 0x07FFFFFF || KEYS->SIZE > 0x07FFFFFF - COUNT) {
    fprintf(PORT_MSL_STREAM(&__files._stderr, stderr), "vector::insert length error\012");
    abort();
  }
  SIZE = KEYS->SIZE;
  NEW_SIZE = SIZE + COUNT;
  if (NEW_SIZE <= KEYS->CAPACITY) {
    END = KEYS->DATA + SIZE;
    COPIED = VALUE;
    BEHIND = END - POSITION;
    if (COUNT > BEHIND) {
      NEW_END = END;
      for (; COUNT > BEHIND; NEW_END++, COUNT--) {
        construct(NEW_END, *VALUE);
        KEYS->SIZE++;
      }
      for (MOVED = POSITION; MOVED < END; MOVED++, NEW_END++) {
        construct(NEW_END, *MOVED);
        KEYS->SIZE++;
      }
    } else {
      TAIL_DEST = END;
      for (TAIL = END - COUNT; TAIL < END; TAIL++, TAIL_DEST++) {
        construct(TAIL_DEST, *TAIL);
        KEYS->SIZE++;
      }
      // the value is one of the keys that move
      if (END - (BEHIND - COUNT) <= VALUE && VALUE < END) {
        COPIED += COUNT;
      }
      GAP = POSITION + (BEHIND - COUNT);
      while (GAP > POSITION) {
        END[-1] = GAP[-1]; END--; GAP--;
      }
    }
    for (FILL = POSITION; COUNT != 0; COUNT--) {
      *FILL++ = *COPIED;
    }
    return;
  }
  {
    GrowingKeys BIGGER;
    u32 HAD;
    HAD = *(volatile u32 *)&KEYS->CAPACITY;
    CAPACITY = HAD != 0 ? HAD : 1;
    while (NEW_SIZE > CAPACITY) {
      if (CAPACITY < 0x03FFFFFF) {
        CAPACITY *= 2;
      } else {
        CAPACITY = 0x07FFFFFF;
      }
    }
    STORAGE = (*(KeyValues *(*)(u32))&__nw__FUl)(CAPACITY * 32);
    if (STORAGE == NULL) {
      fprintf(PORT_MSL_STREAM(&__files._stderr, stderr), "Memory allocation failure");
      abort();
    }
    BIGGER.DATA = STORAGE;
    BIGGER.CAPACITY = CAPACITY;
    DEST = STORAGE;
    SOURCE = KEYS->DATA;
    OLD_END = SOURCE + KEYS->SIZE;
    for (; SOURCE < POSITION; SOURCE++, DEST++) {
      construct(DEST, *SOURCE);
      BIGGER.SIZE++;
    }
    for (BEHIND = COUNT; BEHIND != 0; BEHIND--) {
      construct(DEST, *VALUE);
      DEST++;
      BIGGER.SIZE++;
    }
    for (; SOURCE < OLD_END; SOURCE++, DEST++) {
      construct(DEST, *SOURCE);
      BIGGER.SIZE++;
    }
    // the two swap their storage and the old one is freed
    if (&BIGGER != KEYS) {
      CAPACITY = BIGGER.CAPACITY; BIGGER.CAPACITY = KEYS->CAPACITY; KEYS->CAPACITY = CAPACITY;
      DEST = BIGGER.DATA; BIGGER.DATA = KEYS->DATA; KEYS->DATA = DEST;
      CAPACITY = BIGGER.SIZE; BIGGER.SIZE = KEYS->SIZE; KEYS->SIZE = CAPACITY;
    }
    CameraKeysClear(&BIGGER);
    if (BIGGER.DATA != NULL) {
      __dl__FPv(BIGGER.DATA);
    }
  }
}
#else
extern "C" void CameraKeysInsert(Vec801CE440 *KEYS, Key801CE440 *POSITION, u32 COUNT, const Key801CE440 *VALUE) {
  if (COUNT == 0) {
    return;
  }
  const u32 SIZE = KEYS->SIZE;
  if (COUNT > 0x07FFFFFF || SIZE > 0x07FFFFFF - COUNT) {
    fprintf(PORT_MSL_STREAM(&__files._stderr, stderr), "vector::insert length error\012");
    abort();
  }
  const u32 NEW_SIZE = SIZE + COUNT;
  const u32 INDEX = KEYS->DATA ? POSITION - KEYS->DATA : 0;
  const Key801CE440 KEY = *VALUE;
  if (NEW_SIZE <= (u32)KEYS->CAP) {
    for (u32 i = SIZE; i > INDEX; i--) {
      KEYS->DATA[i + COUNT - 1] = KEYS->DATA[i - 1];
    }
  } else {
    u32 CAPACITY = KEYS->CAP ? KEYS->CAP : 1;
    while (CAPACITY < NEW_SIZE) {
      CAPACITY = CAPACITY < 0x03FFFFFF ? CAPACITY * 2 : 0x07FFFFFF;
    }
    Key801CE440 *DATA = static_cast<Key801CE440 *>(__nw__FUl(CAPACITY * sizeof(Key801CE440)));
    if (DATA == NULL) {
      fprintf(PORT_MSL_STREAM(&__files._stderr, stderr), "Memory allocation failure");
      abort();
    }
    for (u32 i = 0; i < INDEX; i++) {
      DATA[i] = KEYS->DATA[i];
    }
    for (u32 i = INDEX; i < SIZE; i++) {
      DATA[i + COUNT] = KEYS->DATA[i];
    }
    __dl__FPv(KEYS->DATA);
    KEYS->DATA = DATA;
    KEYS->CAP = CAPACITY;
  }
  for (u32 i = 0; i < COUNT; i++) {
    KEYS->DATA[INDEX + i] = KEY;
  }
  KEYS->SIZE = NEW_SIZE;
}
#endif
#pragma pop
