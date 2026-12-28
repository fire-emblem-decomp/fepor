#include "m2c/m2c_prelude.h"
#include "game/byte_pointer_vtbl.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/game_new.h"
#include "game/model/anim_file.h"
#include "game/gfx/light_fog.h"
#include "game/mtx.h"
#include "game/widget/actor_record.h"
#include "game/proto/model_functions.h"
#include "game/proto/scene_actor_functions.h"
#include "game/proto/unit_model_files.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/GActor.h"
#include "game/proto/actor_widget.h"
#include "game/proto/GCamera.h"
#include "game/proto/battle_scene_effects.h"
#ifndef __MWERKS__
#include "game/widget/layer_functions.h"
#include "game/widget/model_widget.h"
#include "game/widget/res_iface.h"
#include "game/proto/scene_model.h"
#ifdef PORT_AURORA
#include <new>
#endif
#endif
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
#pragma auto_inline off
#pragma use_lmw_stmw on
PORT_SECTION(".sdata2") const GXColor lbl_803782C8 = {0x20, 0x20, 0xFF, 0xFF};
// the strings and numbers of this file in the original's order. the functions themselves are stripped
static void tu_pool_lbl_8027B388(const char **P) {
  P[0] = "root";
  P[1] = "";
  P[2] = "TEXT";
  P[3] = "name";
  P[4] = "motion";
  P[5] = "frame";
  P[6] = "model";
  P[7] = "tagFile";
  P[8] = "fogOff";
  P[9] = "loop";
  P[10] = "string compare: pos > len\012";
  P[11] = "basic_string::assign pos out of range";
  P[12] = "string constructor: n > max_size\012";
  P[13] = "vector::insert length error\012";
  P[14] = "Memory allocation failure";
  P[15] = "basic_string::length error.  Resizing out of range\012";
  P[16] = "basic_string::replace pos out of range\012";
  P[17] = "basic_string::length error\012";
}
static void tu_pool_lbl_803782CC(f32 *P, s32 VALUE) {
  P[0] = 0.0f;
  P[1] = 0.025f;
  P[2] = 128.0f;
  P[3] = 255.0f;
  P[4] = VALUE;
}
static void tu_pool_lbl_803782E8(f32 *P) {
  P[0] = 1.0f;
  P[1] = -1000.0f;
  P[2] = 1000.0f;
  P[3] = 0.017453292f;
}

#pragma cplusplus on
#include "game/widget/actor_widget_str.h"
#include "game/widget/texdb_class_views.h"
#include "game/widget/finder_string.h"
#include "game/proto/str_chars.h"
#include "game/proto/widget_functions_apart.h"
#include "game/proto/actor_widget.h"
#ifndef PORT_AURORA
inline void *operator new(PORT_SIZE_T, void *STORAGE) { return STORAGE; }
#endif
#undef NULL
#define NULL 0

// the actors of a layout, "Actor" in its file: a model with its motions, a shadow, an afterimage behind its weapon and a flash

#ifdef __MWERKS__
#define VIRTUALS_0_TO_18 \
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); \
  virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual SceneVec3 v12(u8 FULL); \
  virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
// Actor800E68A4 with its virtual functions, which that has as a c struct
struct Actor {
  u8 WIDGET[0x40];
  VIRTUALS_0_TO_18
  SCENEWIDGET800DC430_OWN
  ACTOR800E68A4_OWN
};
PORT_LAYOUT(ActorSizeCheck, sizeof(Actor) == 0x118 && PORT_OFFSET(Actor, NODE) == 0xE0)
#define MOVE_BY_SPEED(ACTOR) (ACTOR)->v6()

struct Vec_800E56C8 {
  f32 x, y, z;
  Vec_800E56C8() {}
  Vec_800E56C8(f32 X, f32 Y, f32 Z) { x = X; y = Y; z = Z; }
};
// ActorGetJointPosition leaves the place of a joint that isn't there alone, the port starts from 0
#define NO_PLACE
#else
typedef Actor800E68A4 Actor;
#define MOVE_BY_SPEED(ACTOR) (ACTOR)->v6(NULL)
#define NO_PLACE = {}
#endif

#define NO_JOINT -1
// ActorGetJointPosition answers with something far off when it can't tell
#define PLACE_LIMIT 1000.0f
#define FULL_SHADE 128.0f
#define MOTION_ENDINGS (NODE_LOOPS | NODE_PLAYS_ONCE)
#define SHADOW_FLAGS (NODE_DEPTH_NOT_WRITTEN | NODE_NO_BLEND | NODE_WRITES_ALPHA | NODE_DEPTH_ONLY | NODE_NO_TEXTURES | NODE_UNLIT)

// what a "Tag" of an actor says: at FRAME of the motion MOTION something with the name NAME happens
struct Vec800E6DA0;
#ifdef __MWERKS__
#define TAG_VECTOR(ACTOR) ((Vec800E6DA0 *)&(ACTOR)->TAG_CAPACITY)
#endif

extern "C" {
#ifdef PORT_GAME_SDK
void PSMTXIdentity(Mtx OUT);
void PSMTXConcat(Mtx A, Mtx B, Mtx OUT);
void PSMTXCopy(Mtx FROM, Mtx TO);
void PSMTXRotRad(Mtx OUT, s32 AXIS, f32 ANGLE);
void PSMTXScale(Mtx OUT, f32 X, f32 Y, f32 Z);
void PSMTXTrans(Mtx OUT, f32 X, f32 Y, f32 Z);
u32 strlen(const char *TEXT);
#endif
#ifdef __MWERKS__
s32 StrCompare(const void *TEXT, u32 START, u32 COUNT, const char *OTHER, u32 OTHER_COUNT);
void *StrAssignChars(void *TEXT, const char *FROM, u32 LENGTH);
void *StrAssign(void *TEXT, const void *FROM, u32 START, u32 LENGTH);
Str StrCopy(const StrRaw &FROM);
u8 TexDbNextSection(void *DB);
extern u8 ACTOR_WIDGET_VTABLE[];
void *__nw__FUl(u32 SIZE);
void __dl__FPv(void *OBJECT);
Anim8006387C *ModelGetMotion(void *MODEL, const Str &KEY);
SceneVec3 SceneWidgetGetRotation(void *SCENE);
void *SceneWidgetCreateFromConfig(void *SCENE, void *LAYOUT, void *CONFIG);
void *SceneWidgetCreate(void *SCENE, void *LAYOUT, const StrRaw *CLASS, const StrRaw *NAME, const StrRaw *LAYER);
GNode *ModelCreateNode(void *MODEL);
void ModelDeleteNode(void *MODEL, GNode *NODE);
void *LayoutFindModel(void *LAYOUT, const Str *NAME);
void JointUndoOrientation(SkeletonJoint *JOINT, Mtx OUT);
#else
f32 (*JointUndoOrientation(SkeletonJoint *JOINT, Mtx OUT))[4];
#endif

#pragma force_active on

// the matrix that lays something flat on the ground, away from the light
static inline void shadow_matrix(Mtx FLAT) {
  const Light80067370 *LIGHT = (const Light80067370 *)LightsGet();
  f32 Z;
  f32 Y;
  f32 X;

  X = -LIGHT->DIRECTION.x;
  Y = -LIGHT->DIRECTION.y;
  Z = -LIGHT->DIRECTION.z;
  PSMTXIdentity(FLAT);
  FLAT[0][1] = -X / Y;
  FLAT[1][1] = 0.0f;
  FLAT[2][1] = -Z / Y;
  FLAT[1][3] = 0.025f;
}

// puts the model of a shadow flat under NODE
void ShadowFlatten(GNode *SHADOW, GNode *NODE) {
  Mtx OUT;
  Mtx FLAT;

  shadow_matrix(FLAT);
  PSMTXConcat(FLAT, NODE->m10, OUT);
  PSMTXCopy(OUT, SHADOW->m10);
}

void ActorWidgetSetDepthFirst(void *OBJECT) {
  Actor *ACTOR = (Actor *)OBJECT;
  if (ACTOR->RESOURCE != NULL) {
    ACTOR->NODE->flags |= NODE_DEPTH_FIRST;
  }
}

void ActorWidgetSetBrighter(void *OBJECT) {
  Actor *ACTOR = (Actor *)OBJECT;
  if (ACTOR->RESOURCE != NULL) {
    ACTOR->NODE->flags |= NODE_BRIGHTER;
  }
}

// the lights 4 to 7 shine on it too
void ActorWidgetSetExtraLights(void *OBJECT) {
  Actor *ACTOR = (Actor *)OBJECT;
  if (ACTOR->RESOURCE != NULL) {
    ACTOR->NODE->LIGHT_MASK |= 0xF0;
  }
}

// draws it after the others and leaves ALPHA in the picture where it is
void ActorWidgetSetPictureAlpha(void *OBJECT, s32 ALPHA) {
  Actor *ACTOR = (Actor *)OBJECT;
  if (ACTOR->RESOURCE != NULL) {
    ACTOR->NODE->flags |= NODE_WRITES_ALPHA;
    ACTOR->NODE->LAYER = 4;
    ACTOR->NODE->OPAQUE_ALPHA = ALPHA;
  }
}

s32 ActorWidgetGetFlashTicks(void *OBJECT) {
  return ((Actor *)OBJECT)->FLASH_TICKS;
}

// makes it as bright as SHADE for TICKS, STEP is added every tick
void ActorWidgetFlash(void *OBJECT, s32 SHADE, s32 TICKS, f32 STEP) {
  Actor *ACTOR = (Actor *)OBJECT;
  ACTOR->FLASH_SHADE = SHADE;
  ACTOR->FLASH_STEP = STEP;
  ACTOR->FLASH_TICKS = TICKS;
}

// fades it in with a STEP above 0 and out with one below
void ActorWidgetFade(void *OBJECT, f32 STEP) {
  ((Actor *)OBJECT)->FADE_STEP = STEP;
}

// ends the afterimage of its weapon
void ActorWidgetEndTrail(void *OBJECT) {
  Actor *ACTOR = (Actor *)OBJECT;
  if (ACTOR->TRAIL != NULL) {
    TrajectClose(ACTOR->TRAIL);
    ACTOR->TRAIL = NULL;
  }
}

// starts a blue afterimage between the joints FROM and TO
void *ActorWidgetStartTrail(void *OBJECT, void *FROM, void *TO, u8 SHOWN) {
  Actor *ACTOR = (Actor *)OBJECT;

  if (ACTOR->TRAIL != NULL) {
    TrajectEndAll();
    ACTOR->TRAIL = NULL;
  }
  if (FROM == NULL || TO == NULL) {
    ACTOR->TRAIL = NULL;
    return NULL;
  }
  ACTOR->TRAIL = TrajectOpen(ACTOR->NODE, (sptr)FROM, (uptr)TO, 4);
  TrajectSetColor((TrajectProc *)ACTOR->TRAIL, lbl_803782C8);
  if (SHOWN) {
    TrajectSetAfterimages(ACTOR->TRAIL, 1);
  }
  return ACTOR->TRAIL;
}

// how dark a shadow is: the brighter the light and the darker the rest of the map, the darker
static inline s32 shadow_alpha(void) {
  const Light80067370 *LIGHT = (const Light80067370 *)LightGet(0);
  s32 ALPHA = ((LIGHT->DIFFUSE.r + LIGHT->DIFFUSE.g + LIGHT->DIFFUSE.b) / 3) *
    (0xFF - (LIGHT->AMBIENT.r + LIGHT->AMBIENT.g + LIGHT->AMBIENT.b) / 3) / 255;

  if (ALPHA < 0) {
    ALPHA = 0;
  }
  if (ALPHA > 0xC0) {
    ALPHA = 0xC0;
  }
  return ALPHA;
}

// gives it a shadow, the same model in black
void ActorWidgetAddShadow(Actor800E68A4 *OBJECT) {
  Actor *ACTOR = (Actor *)OBJECT;
  if (ACTOR->RESOURCE != NULL) {
    ACTOR->SHADOW = GActorCreate();
    ACTOR->SHADOW->parent = ACTOR->NODE;
    ACTOR->HAS_SHADOW = 1;
    ActorSetColor(ACTOR->SHADOW, 0, 0, 0);
    ActorSetAlpha(ACTOR->SHADOW, shadow_alpha());
    ACTOR->SHADOW->LAYER = 0;
    ACTOR->SHADOW->flags |= SHADOW_FLAGS;
  }
}

void ActorWidgetSetNoMist(void *OBJECT) {
  Actor *ACTOR = (Actor *)OBJECT;
  if (ACTOR->RESOURCE != NULL) {
    ACTOR->NODE->flags |= NODE_NO_MIST;
  }
}

void ActorWidgetSetLit(void *OBJECT) {
  Actor *ACTOR = (Actor *)OBJECT;
  if (ACTOR->RESOURCE != NULL) {
    ACTOR->NODE->flags &= ~NODE_UNLIT;
  }
}

// where a joint of the actor is, 0 0 0 without it
static inline Vec_800E56C8 joint_place(const Actor *ACTOR, s32 JOINT) {
  Vec PLACE NO_PLACE;
  f32 Y;
  f32 Z;
  f32 X;

  ActorGetJointPosition(ACTOR->NODE, JOINT, &PLACE);
  X = PLACE.x;
  if (X > -PLACE_LIMIT && X < PLACE_LIMIT) {
    Y = PLACE.y;
    Z = PLACE.z;
  } else {
    Z = 0.0f;
    Y = Z;
    X = Z;
  }
  return Vec_800E56C8(X, Y, Z);
}

// NAME of a joint
Vec_800E56C8 ActorWidgetGetJointPlace(void *OBJECT, void *NAME) {
  const Actor *ACTOR = (const Actor *)OBJECT;
  return joint_place(ACTOR, ActorFindJoint((u8 *)ACTOR->NODE, (sptr)NAME));
}

s32 ActorWidgetFindJoint(void *OBJECT, const char *NAME) {
  return ActorFindJoint((u8 *)((const Actor *)OBJECT)->NODE, (sptr)NAME);
}

static inline void set_rotation(Actor *ACTOR, const SceneVec3 &ANGLES) {
  f32 X = ANGLES.x;
  f32 Y = ANGLES.y;
  f32 Z = ANGLES.z;
  ACTOR->ROTATION.x = X;
  ACTOR->ROTATION.y = Y;
  ACTOR->ROTATION.z = Z;
}

// lets go of the actor that held it, and stays where the joint was
void ActorWidgetLetGo(Actor800E68A4 *OBJECT) {
  Actor *ACTOR = (Actor *)OBJECT;
  if (ACTOR->HOLDER != NULL) {
    *(Vec_800E56C8 *)&ACTOR->POSITION = joint_place((Actor *)ACTOR->HOLDER, ACTOR->HOLDER_JOINT);
#ifdef __MWERKS__
    set_rotation(ACTOR, SceneWidgetGetRotation(ACTOR->HOLDER));
#else
    ACTOR->ROTATION = ACTOR->HOLDER->ROTATION;
#endif
    ACTOR->HOLDER = NULL;
    ACTOR->HOLDER_JOINT = NO_JOINT;
  }
}

// lets HOLDER hold it at the joint NAME, as a weapon is held
void ActorWidgetAttach(void *OBJECT, void *HOLDER, char *NAME) {
  Actor *ACTOR = (Actor *)OBJECT;
  if (HOLDER != NULL) {
    s32 JOINT = ActorFindJoint((u8 *)((Actor *)HOLDER)->NODE, (sptr)NAME);
    ACTOR->HOLDER = (Actor800E68A4 *)HOLDER;
    ACTOR->HOLDER_JOINT = JOINT;
  }
  ACTOR->VELOCITY.x = 0.0f;
  ACTOR->VELOCITY.y = 0.0f;
  ACTOR->VELOCITY.z = 0.0f;
}

// gives it the textures of the file PATH
void ActorWidgetSetTextures(void *OBJECT, char *PATH) {
  ActorSetTextures(((Actor *)OBJECT)->NODE, PATH);
}

s32 ActorWidgetCountTags(void *OBJECT) {
  return ((Actor *)OBJECT)->TAG_COUNT;
}

void *ActorWidgetGetTag(void *OBJECT, s32 INDEX) {
  Actor *ACTOR = (Actor *)OBJECT;
  if (INDEX < 0 || (u32)INDEX >= ACTOR->TAG_COUNT) {
    return NULL;
  }
  return &ACTOR->TAGS[INDEX];
}

static inline bool same_text(const StrRaw &A, const StrRaw &B) {
  return A.size == B.size && StrCompare(&A, 0, A.size, B.data, B.size) == 0;
}

static inline s32 compare_text(const StrRaw &TEXT, const char *OTHER) {
  u32 LENGTH = strlen(OTHER);
  return StrCompare(&TEXT, 0, TEXT.size, OTHER, LENGTH);
}

static inline void check_text(u8 *SAME, const StrRaw &A, const StrRaw &B) {
  *SAME = 0;
  if (A.size == B.size) {
    if (StrCompare(&A, 0, A.size, B.data, B.size) == 0) {
      *SAME = 1;
    }
  }
}

// the tag of the motion MOTION with the name NAME, any of that motion with ""
#pragma push
#pragma opt_strength_reduction off
ActorTag800E5ABC *ActorWidgetFindTag(Actor *ACTOR, StrRaw *MOTION, StrRaw *NAME) {
  ActorTag800E5ABC *TAG;
  u32 i;
  u8 SAME_NAME;
  u8 SAME_MOTION;

  for (i = 0; i < ACTOR->TAG_COUNT; i++) {
    TAG = &ACTOR->TAGS[i];
    check_text(&SAME_MOTION, TAG->MOTION, *MOTION);
    if (SAME_MOTION) {
      if (compare_text(*NAME, "") != 0) {
        check_text(&SAME_NAME, TAG->NAME, *NAME);
        if (!SAME_NAME) {
          continue;
        }
      }
      return TAG;
    }
  }
  return NULL;
}
#pragma pop

#ifdef __MWERKS__
// the record of a string of the class, and the other way round
static inline const StrRaw &raw(const Str &TEXT) { return (const StrRaw &)TEXT; }
static inline StrRaw *record(const Str &TEXT) { return (StrRaw *)&TEXT; }
static inline Str &text_of(StrRaw &TEXT) { return (Str &)TEXT; }

static inline void set_text(Str &TEXT, const char *FROM) {
  StrAssignChars(&TEXT, FROM, strlen(FROM));
}

static inline void copy_text(Str &TEXT, const Str &FROM) {
  StrAssign(&TEXT, &FROM, 0, -1);
}

// a string that a function gives back is made where its first argument points
#define MAKE_COPY(RESULT, FROM) (*(void (*)(void *, const StrRaw &))&StrCopy)(RESULT, FROM)
#define MAKE_TEXT(RESULT, FROM) __ct__3StrFPCcRC5Alloc(RESULT, FROM, Alloc())
void __ct__3StrFPCcRC5Alloc(void *TEXT, const char *FROM, const Alloc &ALLOCATOR);
#else
static inline void copy_text(StrRaw *TEXT, const StrRaw *FROM) {
  *TEXT = {};
  StrAppend(TEXT, FROM, 0, -1);
}
#define MAKE_COPY(RESULT, FROM) copy_text((StrRaw *)(RESULT), &(FROM))
#define MAKE_TEXT(RESULT, FROM) port_str_init((StrRaw *)(RESULT), FROM)
#endif

// the name of the tag of this very tick, "" without one
void ActorWidgetGetTagName(void *RESULT, void *OBJECT) {
  Actor *ACTOR = (Actor *)OBJECT;
  ActorTag800E5ABC *TAG = ACTOR->CURRENT_TAG;
  if (TAG != NULL && TAG->FRAME == ACTOR->MOTION_TICK) {
    MAKE_COPY(RESULT, TAG->NAME);
  } else {
    MAKE_TEXT(RESULT, "");
  }
}

// the frame of the motion that has MARK, the first one after AFTER if that isn't 0
s32 ActorWidgetFindMark(void *OBJECT, s32 MARK, s32 AFTER) {
  Actor *ACTOR = (Actor *)OBJECT;
  if (AFTER != 0) {
    return ActorFindMarkAfter((u8 *)ACTOR->NODE, AFTER, MARK);
  }
  return ActorFindMark(ACTOR->NODE, (u16)MARK);
}

u8 ActorWidgetHasMark(Actor800E68A4 *OBJECT, s32 MARK) {
  return ActorHasMark(((Actor *)OBJECT)->NODE, MARK);
}
}

// the tags of an actor, the library's vector
struct Tag {
  Str NAME;
  Str MOTION;
  s32 FRAME;
  Tag() {}
  Tag(const Tag &FROM) : NAME(FROM.NAME), MOTION(FROM.MOTION), FRAME(FROM.FRAME) {}
  Tag &operator=(const Tag &FROM) {
    NAME = FROM.NAME;
    MOTION = FROM.MOTION;
    FRAME = FROM.FRAME;
    return *this;
  }
};

template <class T> static inline void swap_values(T &A, T &B) {
  T TEMP = A;
  A = B;
  B = TEMP;
}

struct Vec800E6DA0 {
  u32 CAPACITY;
  u32 COUNT;
  Tag *DATA;
  Vec800E6DA0() : CAPACITY(0), COUNT(0), DATA(0) {}
  ~Vec800E6DA0();
  Tag *end() { return DATA + COUNT; }
  void swap(Vec800E6DA0 &OTHER) {
    if (this != &OTHER) {
      swap_values(CAPACITY, OTHER.CAPACITY);
      swap_values(DATA, OTHER.DATA);
      swap_values(COUNT, OTHER.COUNT);
    }
  }
};
PORT_LAYOUT(TagSizeCheck, sizeof(Tag) == sizeof(ActorTag800E5ABC) && sizeof(Vec800E6DA0) == 0xC)

extern "C" {
void TagVectorInsert(Vec800E6DA0 *VECTOR, Tag *PLACE, u32 COUNT, const Tag &VALUE);
void TagVectorClear(Vec800E6DA0 *VECTOR);

// without the mark for the destructor of Tag, which the linker drops
#pragma force_active off
// says that at FRAME of the motion MOTION something with the name NAME happens. true if the motion had a tag before, that is the one
// that changes then
#ifdef __MWERKS__
s32 ActorWidgetSetTag(Actor *ACTOR, const Str &NAME, const Str &MOTION, s32 FRAME) {
  Tag NEW_TAG;
  s32 FOUND = 0;
  Tag *TAG;

  TAG = (Tag *)ActorWidgetFindTag(ACTOR, record(StrCopy(raw(MOTION))), record(Str("")));
  if (TAG != NULL) {
    copy_text(TAG->NAME, NAME);
    copy_text(TAG->MOTION, MOTION);
    TAG->FRAME = FRAME;
    FOUND = 1;
  } else {
    copy_text(NEW_TAG.NAME, NAME);
    copy_text(NEW_TAG.MOTION, MOTION);
    NEW_TAG.FRAME = FRAME;
    TagVectorInsert(TAG_VECTOR(ACTOR), TAG_VECTOR(ACTOR)->end(), 1, NEW_TAG);
    TAG = &TAG_VECTOR(ACTOR)->DATA[TAG_VECTOR(ACTOR)->COUNT - 1];
  }
  if (same_text(ACTOR->MOTION, raw(MOTION))) {
    ACTOR->CURRENT_TAG = (ActorTag800E5ABC *)TAG;
  }
  return FOUND;
}
#else
s32 ActorWidgetSetTag(Actor800E68A4 *ACTOR, const StrRaw *NAME, const StrRaw *MOTION, s32 FRAME) {
  for (u32 i = 0; i < ACTOR->TAG_COUNT; ++i) {
    ActorTag800E5ABC *TAG = &ACTOR->TAGS[i];
    if (same_text(TAG->MOTION, *MOTION)) {
      if (&TAG->NAME != NAME) {
        StrAssignChars(&TAG->NAME, (sptr)NAME->data, NAME->size);
      }
      TAG->FRAME = FRAME;
      if (same_text(ACTOR->MOTION, *MOTION)) ACTOR->CURRENT_TAG = TAG;
      return 1;
    }
  }
  if (ACTOR->TAG_COUNT == ACTOR->TAG_CAPACITY) {
    const u32 LIMIT = 0xFFFFFFFFu / (u32)sizeof(ActorTag800E5ABC);
    if (ACTOR->TAG_CAPACITY >= LIMIT) abort();
    const u32 CAPACITY = ACTOR->TAG_CAPACITY < LIMIT / 2 ? ACTOR->TAG_CAPACITY * 2 + 1 : LIMIT;
    const sptr CURRENT = ACTOR->CURRENT_TAG != NULL ? ACTOR->CURRENT_TAG - ACTOR->TAGS : -1;
    ActorTag800E5ABC *TAGS = (ActorTag800E5ABC *)__nw__FUl(CAPACITY * sizeof(*TAGS));
    if (TAGS == NULL) abort();
    for (u32 i = 0; i < ACTOR->TAG_COUNT; ++i) TAGS[i] = ACTOR->TAGS[i];
    __dl__FPv(ACTOR->TAGS);
    ACTOR->TAGS = TAGS;
    ACTOR->TAG_CAPACITY = CAPACITY;
    ACTOR->CURRENT_TAG = CURRENT >= 0 ? &TAGS[CURRENT] : NULL;
  }
  ActorTag800E5ABC *TAG = &ACTOR->TAGS[ACTOR->TAG_COUNT++];
  copy_text(&TAG->NAME, NAME);
  copy_text(&TAG->MOTION, MOTION);
  TAG->FRAME = FRAME;
  if (same_text(ACTOR->MOTION, *MOTION)) ACTOR->CURRENT_TAG = TAG;
  return 0;
}
#endif

// reads the tags of an actor from a text file
#ifdef __MWERKS__
#define NEW_OBJECT(P, SIZE, CREATE) ((P = __nw__FUl(SIZE)) ? (P = CREATE) : P, P)
void *__ct__6TTexDbFRC3StrRC3Str(void *DB, const Str &PATH, const Str &TYPE);

void ActorWidgetReadTags(Actor *ACTOR, const Str &PATH) {
  void *P;
  void *DB = NEW_OBJECT(P, 0x60, __ct__6TTexDbFRC3StrRC3Str(P, PATH, Str("TEXT")));
  Str NAME;
  Str MOTION;

  do {
    set_text(NAME, TexDbFind(DB, Str("name")).s);
    set_text(MOTION, TexDbFind(DB, Str("motion")).s);
    s32 FRAME = TexDbFind(DB, Str("frame")).i;
    ActorWidgetSetTag(ACTOR, StrCopy(raw(NAME)), StrCopy(raw(MOTION)), FRAME);
  } while (TexDbNextSection(DB));
  TexDbDestroy(DB, 1);
}
#else
void ActorWidgetReadTags(Actor800E68A4 *ACTOR, const StrRaw *PATH) {
  Rec800C9A50 DB;
  port_texdb_init(&DB, PATH->data);
  if (DB.CUR != NULL) {
    do {
      CfgVal NAME = port_texdb_value(&DB, "name");
      CfgVal MOTION = port_texdb_value(&DB, "motion");
      StrRaw NAME_TEXT = {(u32)strlen(NAME.s), (u32)strlen(NAME.s), NAME.s};
      StrRaw MOTION_TEXT = {(u32)strlen(MOTION.s), (u32)strlen(MOTION.s), MOTION.s};
      ActorWidgetSetTag(ACTOR, &NAME_TEXT, &MOTION_TEXT, port_texdb_value(&DB, "frame").i);
    } while (TexDbNextSection(&DB));
  }
  port_texdb_release(&DB);
}
#endif

#pragma force_active on

// goes to TICK of its motion, STOPS leaves it there
void ActorWidgetSetTick(void *OBJECT, s32 TICK, u8 STOPS) {
  Actor *ACTOR = (Actor *)OBJECT;
  if (ACTOR->NODE->ANIMATION != NULL) {
    if (STOPS) {
      ACTOR->PLAYING = 0;
    }
    if (TICK >= ACTOR->MOTION_TICKS) {
      TICK = ACTOR->MOTION_TICKS;
    }
    ACTOR->MOTION_TICK = TICK;
    ActorSetFrame(ACTOR->NODE, TICK);
  }
}

// how long its motion is, 0 while none plays
s32 ActorWidgetGetMotionTicks(void *OBJECT) {
  Actor *ACTOR = (Actor *)OBJECT;
  return ACTOR->PLAYING ? ACTOR->MOTION_TICKS : 0;
}

s32 ActorWidgetGetTick(void *OBJECT) {
  return ((Actor *)OBJECT)->MOTION_TICK;
}

// the name of its model
void ActorWidgetGetModelName(void *RESULT, u8 *OBJECT) {
  MAKE_COPY(RESULT, ((Actor *)OBJECT)->MODEL_NAME);
}

GNode *ActorWidgetGetNode(void *OBJECT) {
  return ((Actor *)OBJECT)->NODE;
}

u8 ActorWidgetIsPlaying(void *OBJECT) {
  return ((Actor *)OBJECT)->PLAYING;
}

void ActorWidgetStop(void *OBJECT) {
  ((Actor *)OBJECT)->PLAYING = 0;
}

// goes on with its motion where it was
void ActorWidgetResume(void *OBJECT, s32 LOOPS) {
  Actor *ACTOR = (Actor *)OBJECT;
  if (ACTOR->NODE->ANIMATION != NULL) {
    ActorSetFrame(ACTOR->NODE, ACTOR->MOTION_TICK);
    ACTOR->PLAYING = 1;
    ACTOR->LOOPS = LOOPS;
  }
}

// moves the actor so that its root is where it was with the motion before
static inline void keep_root(Actor *ACTOR, const Vec &BEFORE, s32 ROOT) {
  Vec AFTER NO_PLACE;
  ActorGetJointPosition(ACTOR->NODE, ROOT, &AFTER);
  ACTOR->POSITION.x = BEFORE.x + ACTOR->POSITION.x - AFTER.x;
  ACTOR->POSITION.z = BEFORE.z + ACTOR->POSITION.z - AFTER.z;
  ACTOR->v1();
}

// starts the motion NAME of its model. with BLEND it goes over from the last one within TICKS. KEEP leaves the root of the model where it is
void ActorWidgetStartMotion(Actor *ACTOR, const char *NAME, u8 LOOP, u8 KEEP, u8 BLEND, s32 TICKS, f32 SPEED) {
  Anim8006387C *MOTION;

  if (compare_text(ACTOR->MOTION, "") != 0 && NAME == NULL) {
    return;
  }
#ifdef __MWERKS__
  MOTION = ModelGetMotion(ACTOR->RESOURCE, Str(NAME));
#else
  StrRaw KEY;
  port_str_init(&KEY, NAME);
  MOTION = static_cast<Anim8006387C *>(ModelGetMotion(ACTOR->RESOURCE, &KEY));
#endif
  Vec OFFSET;
  if (ACTOR->NODE->ANIMATION != NULL && BLEND && (u8)BattleBlendStart(ACTOR->NODE, MOTION, TICKS, &OFFSET, 0)) {
    ACTOR->POSITION.x += OFFSET.x;
    ACTOR->POSITION.z += OFFSET.z;
    ACTOR->v1();
  } else {
    BattleBlendEnd(ACTOR->NODE);
    Vec BEFORE NO_PLACE;
    ActorGetJointPosition(ACTOR->NODE, ActorFindJoint((u8 *)ACTOR->NODE, (sptr)"root"), &BEFORE);
    ACTOR->NODE->ANIMATION = MOTION;
    ACTOR->NODE->SPEED = SPEED;
    ActorSetFrame(ACTOR->NODE, 0.0f);
    if (KEEP) {
      ActorUpdateMatrices(ACTOR->NODE);
      s32 ROOT = ActorFindJoint((u8 *)ACTOR->NODE, (sptr)"root");
      if (ROOT != NO_JOINT) {
        keep_root(ACTOR, BEFORE, ROOT);
      }
    }
  }
  if (MOTION != NULL) {
    ActorSetFrame(ACTOR->NODE, 0.0f);
#ifdef __MWERKS__
    set_text(text_of(ACTOR->MOTION), NAME);
#else
    StrAssignChars(&ACTOR->MOTION, (sptr)KEY.data, KEY.size);
#endif
    ACTOR->MOTION_TICKS = MOTION->LAST_FRAME;
    ACTOR->MOTION_TICK = 0;
    ACTOR->PLAYING = 1;
    ACTOR->LOOPS = LOOP;
    ACTOR->NODE->flags &= ~MOTION_ENDINGS;
    if (LOOP) {
      ACTOR->NODE->flags |= NODE_LOOPS;
    } else {
      ACTOR->NODE->flags |= NODE_PLAYS_ONCE;
    }
  }
#ifndef __MWERKS__
  port_str_destroy(&KEY, -1);
#endif
}

// its motion goes on by a tick (slot 18)
void ActorWidgetAdvance(void *OBJECT) {
  Actor *ACTOR = (Actor *)OBJECT;
  if (ACTOR->PLAYING) {
    if (ACTOR->MOTION_TICK >= ACTOR->MOTION_TICKS) {
      if (ACTOR->LOOPS == 0) {
        ACTOR->PLAYING = 0;
      } else {
        ACTOR->MOTION_TICK = 0;
        ActorAdvance(ACTOR->NODE);
      }
    } else {
      ActorAdvance(ACTOR->NODE);
    }
    ACTOR->MOTION_TICK = ACTOR->NODE->FRAME;
  }
}

// draws it and its shadow, which fades with it (slot 3)
void ActorWidgetDraw(u8 *OBJECT) {
  Actor *ACTOR = (Actor *)OBJECT;
  if (ACTOR->NODE != NULL) {
    ActorUpdate(ACTOR->NODE);
    ActorAddDraw(ACTOR->NODE);
  }
  if (ACTOR->SHADOW != NULL) {
    u8 ALPHA = ACTOR->NODE->col.a;
    ActorSetAlpha(ACTOR->SHADOW, ALPHA * (u8)shadow_alpha() / 255);
    ActorAddDraw(ACTOR->SHADOW);
  }
}

// puts an actor that is held where the joint is that holds it, and lays its shadow on the ground (slot 2)
#ifdef __MWERKS__
void ActorWidgetPlaceHeld(Actor *ACTOR) {
  Mtx PLACE;
  Mtx JOINT_PLACE;
  Mtx FLAT;
  Mtx OUT;
  s32 JOINT;
  Mtx *MATRICES;
  GNode *SHADOW;
  GNode *NODE;
  Actor800E68A4 *HOLDER;

  if (ACTOR->RESOURCE != NULL) {
    HOLDER = ACTOR->HOLDER;
    if (HOLDER != NULL) {
      JOINT = ACTOR->HOLDER_JOINT;
      MATRICES = (Mtx *)ActorGetMatrices(HOLDER->NODE);
      JointUndoOrientation(&PORT_PTR(SkeletonJoint, ActorGetSkeleton(HOLDER->NODE)->JOINTS)[JOINT], JOINT_PLACE);
      PSMTXConcat(MATRICES[JOINT], JOINT_PLACE, JOINT_PLACE);
      PSMTXConcat(ACTOR->HOLDER->NODE->m10, JOINT_PLACE, PLACE);
      PSMTXConcat(PLACE, ACTOR->NODE->m10, ACTOR->NODE->m10);
      PSMTXConcat(ACTOR->SHADOW->m10, PLACE, ACTOR->SHADOW->m10);
    }
  }
  if (ACTOR->RESOURCE != NULL && ACTOR->HAS_SHADOW) {
    NODE = ACTOR->NODE;
    SHADOW = ACTOR->SHADOW;
    shadow_matrix(FLAT);
    PSMTXConcat(FLAT, NODE->m10, OUT);
    PSMTXCopy(OUT, SHADOW->m10);
  }
}
#else
void ActorWidgetPlaceHeld(Actor *ACTOR) {
  ACTOR->Actor800E68A4::v2();
}
#endif

#define RADIANS 0.017453292f

// puts the model in its place (slot 1)
void ActorWidgetPlace(u8 *OBJECT) {
  Actor *ACTOR = (Actor *)OBJECT;
  Mtx PLACE;
  Mtx SCALE;
  Mtx MOVE;
  Mtx TURN_X;
  Mtx TURN_Y;
  Mtx TURN_Z;

  if (ACTOR->RESOURCE != NULL) {
    PSMTXTrans(MOVE, ACTOR->POSITION.x, ACTOR->POSITION.y, ACTOR->POSITION.z);
    PSMTXScale(SCALE, ACTOR->SCALE.x, ACTOR->SCALE.y, ACTOR->SCALE.z);
    PSMTXRotRad(TURN_X, 'X', RADIANS * ACTOR->ROTATION.x);
    PSMTXRotRad(TURN_Y, 'Y', RADIANS * ACTOR->ROTATION.y);
    PSMTXRotRad(TURN_Z, 'Z', RADIANS * ACTOR->ROTATION.z);
    PSMTXConcat(TURN_Z, TURN_X, PLACE);
    PSMTXConcat(TURN_Y, PLACE, PLACE);
    PSMTXConcat(SCALE, PLACE, PLACE);
    PSMTXConcat(MOVE, PLACE, PLACE);
    PSMTXCopy(PLACE, ACTOR->NODE->m10);
  }
}

// a tick of an actor: its fade, its flash, its motion and its move (slot 0)
void ActorWidgetUpdate(void *OBJECT) {
  Actor *ACTOR = (Actor *)OBJECT;
  s32 COLOUR[3];

  if (ACTOR->RESOURCE != NULL) {
    if (ACTOR->FADE_STEP != 0.0f) {
      ACTOR->FADE += ACTOR->FADE_STEP;
      if (ACTOR->FADE >= 1.0f) {
        ACTOR->FADE = 1.0f;
        ACTOR->FADE_STEP = 0.0f;
      }
      if (ACTOR->FADE <= 0.0f) {
        ACTOR->FADE = 0.0f;
        ACTOR->FADE_STEP = 0.0f;
      }
      ActorSetAlpha(ACTOR->NODE, (s32)(255.0f * ACTOR->FADE));
    }
    if (ACTOR->FLASH_TICKS != 0) {
      COLOUR[0] = COLOUR[1] = COLOUR[2] = ACTOR->FLASH_SHADE;
      ACTOR->FLASH_SHADE += ACTOR->FLASH_STEP;
      if (ACTOR->FLASH_SHADE < FULL_SHADE) {
        ACTOR->FLASH_SHADE = FULL_SHADE;
      }
      if (ACTOR->FLASH_SHADE > 255.0f) {
        ACTOR->FLASH_SHADE = 255.0f;
      }
      if (--ACTOR->FLASH_TICKS <= 0) {
        COLOUR[0] = COLOUR[1] = COLOUR[2] = FULL_SHADE;
      }
      ActorSetColor(ACTOR->NODE, (u8)COLOUR[0], (u8)COLOUR[1], (u8)COLOUR[2]);
    }
    if (ACTOR->NODE != NULL) {
      const SceneVec3 &PLACE = ACTOR->v12(0);
      AnimPlayNodeSounds(ACTOR->NODE, PLACE.x, PLACE.y, PLACE.z);
    }
    ACTOR->v18();
    MOVE_BY_SPEED(ACTOR);
  }
}

// destroys an actor, FLAGS above 0 frees its memory too
#ifdef __MWERKS__
void __dt__11Vec800E6DA0Fv(void *VECTOR, s32 FLAGS);

u8 *ActorWidgetDestroy(u8 *OBJECT, s32 FLAGS) {
  Actor800E68A4 *ACTOR = (Actor800E68A4 *)OBJECT;
  if (OBJECT != NULL) {
    ACTOR->SCENE.WIDGET.VT = VTABLE_ADDRESS_8028EBE0(ACTOR_WIDGET_VTABLE);
    if (ACTOR->NODE != NULL) {
      ModelDeleteNode(ACTOR->RESOURCE, ACTOR->NODE);
    }
    if (ACTOR->SHADOW != NULL) {
      ModelDeleteNode(ACTOR->RESOURCE, ACTOR->SHADOW);
    }
    if (&ACTOR->TAG_CAPACITY != NULL) {
      if (&ACTOR->TAG_CAPACITY != NULL) {
        __dt__11Vec800E6DA0Fv(&ACTOR->TAG_CAPACITY, 0);
      }
    }
    text_of(ACTOR->MOTION).~Str();
    text_of(ACTOR->MODEL_NAME).~Str();
    if (OBJECT != NULL) {
      ACTOR->SCENE.WIDGET.VT = STATIC_VTABLE(SCENE_WIDGET_VTABLE);
      WidgetDestroy(OBJECT, 0);
    }
    if ((s16)FLAGS > 0) {
      __dl__FPv(OBJECT);
    }
  }
  return OBJECT;
}
#else
u8 *ActorWidgetDestroy(u8 *OBJECT, s32 FLAGS) {
  Actor *ACTOR = static_cast<Actor *>(static_cast<void *>(OBJECT));
  if ((s16)FLAGS > 0) {
    delete ACTOR;
  } else if (ACTOR != NULL) {
    ACTOR->Actor800E68A4::~Actor800E68A4();
  }
  return OBJECT;
}
#endif

#define START_BLEND_TICKS 10

#ifdef __MWERKS__
static inline void clear_text(StrRaw *TEXT) {
  TEXT->size = 0;
  TEXT->cap = 0;
  TEXT->data = NULL;
  TEXT->cap = 0;
}

// makes an actor from its entry in a layout file
void *ActorWidgetCreate(Actor800E68A4 *ACTOR, void *LAYOUT, void *CONFIG) {
  s32 FOG_OFF;

  SceneWidgetCreateFromConfig(ACTOR, LAYOUT, CONFIG);
  ACTOR->SCENE.WIDGET.VT = VTABLE_ADDRESS_8028EBE0(ACTOR_WIDGET_VTABLE);
  clear_text(&ACTOR->MODEL_NAME);
  clear_text(&ACTOR->MOTION);
  ACTOR->TAG_CAPACITY = 0;
  ACTOR->TAG_COUNT = 0;
  ACTOR->TAGS = NULL;
  {
    Str MODEL;
    Str MOTION;
    Str TAG_FILE;
    ACTOR->FAC = LAYOUT;
    set_text(MODEL, TexDbFind(CONFIG, Str("model")).s);
    set_text(MOTION, TexDbFind(CONFIG, Str("motion")).s);
    set_text(TAG_FILE, TexDbFind(CONFIG, Str("tagFile")).s);
    FOG_OFF = TexDbFind(CONFIG, Str("fogOff")).i;
    copy_text(text_of(ACTOR->MODEL_NAME), MODEL);
    ACTOR->MOTION_TICK = 0;
    ACTOR->PLAYING = 0;
    ACTOR->LOOPS = TexDbFind(CONFIG, Str("loop")).i != 0;
    ACTOR->HAS_SHADOW = 0;
    ACTOR->CURRENT_TAG = NULL;
    ACTOR->RESOURCE = (Widget800DE674 *)LayoutFindModel(LAYOUT, &MODEL);
    if (ACTOR->RESOURCE != NULL) {
      ACTOR->NODE = ModelCreateNode(ACTOR->RESOURCE);
      if (compare_text(raw(MOTION), "") != 0) {
        ActorWidgetStartMotion((Actor *)ACTOR, StrChars(&raw(MOTION)), ACTOR->LOOPS, 1, 0, START_BLEND_TICKS, 1.0f);
      }
    } else {
      ACTOR->NODE = NULL;
    }
    ACTOR->SHADOW = NULL;
    ACTOR->TRAIL = NULL;
    if (compare_text(raw(TAG_FILE), "") != 0) {
      ActorWidgetReadTags((Actor *)ACTOR, StrCopy(raw(TAG_FILE)));
    }
    ACTOR->HOLDER = NULL;
    ACTOR->HOLDER_JOINT = NO_JOINT;
    if (FOG_OFF != 0) {
      ACTOR->NODE->flags |= NODE_NO_MIST;
    }
    ACTOR->FADE_STEP = 0.0f;
    ACTOR->FADE = 1.0f;
    ACTOR->FLASH_SHADE = 0.0f;
    ACTOR->FLASH_STEP = 0.0f;
    ACTOR->FLASH_TICKS = 0;
  }
  return ACTOR;
}

// makes an actor from the names of its model and its layer
void *ActorWidgetCreateNamed(Actor800E68A4 *ACTOR, void *LAYOUT, const StrRaw *CLASS, const StrRaw *NAME, const Str *MODEL, const StrRaw *LAYER) {
  SceneWidgetCreate(ACTOR, LAYOUT, CLASS, NAME, LAYER);
  ACTOR->SCENE.WIDGET.VT = VTABLE_ADDRESS_8028EBE0(ACTOR_WIDGET_VTABLE);
  clear_text(&ACTOR->MODEL_NAME);
  clear_text(&ACTOR->MOTION);
  ACTOR->TAG_CAPACITY = 0;
  ACTOR->TAG_COUNT = 0;
  ACTOR->TAGS = NULL;
  ACTOR->FAC = LAYOUT;
  copy_text(text_of(ACTOR->MODEL_NAME), *MODEL);
  set_text(text_of(ACTOR->MOTION), "");
  ACTOR->RESOURCE = (Widget800DE674 *)LayoutFindModel(LAYOUT, MODEL);
  ACTOR->MOTION_TICK = 0;
  ACTOR->PLAYING = 0;
  ACTOR->LOOPS = 0;
  ACTOR->HAS_SHADOW = 0;
  ACTOR->SCENE.MOVE_TICKS = 0;
  ACTOR->CURRENT_TAG = NULL;
  ACTOR->NODE = ModelCreateNode(ACTOR->RESOURCE);
  ACTOR->NODE->ANIMATION = NULL;
  ACTOR->SHADOW = NULL;
  ACTOR->TRAIL = NULL;
  ACTOR->HOLDER = NULL;
  ACTOR->HOLDER_JOINT = NO_JOINT;
  ACTOR->FADE_STEP = 0.0f;
  ACTOR->FADE = 1.0f;
  ACTOR->FLASH_SHADE = 0.0f;
  ACTOR->FLASH_STEP = 0.0f;
  ACTOR->FLASH_TICKS = 0;
  return ACTOR;
}
#else
Actor800E68A4 *ActorWidgetCreate(Actor800E68A4 *ACTOR, ResIface *LAYOUT, void *CONFIG) {
  return ::new (ACTOR) Actor800E68A4(LAYOUT, static_cast<Rec800C9A50 *>(CONFIG));
}

Actor800E68A4 *ActorWidgetCreateNamed(Actor800E68A4 *ACTOR, ResIface *LAYOUT, const StrRaw *CLASS, const StrRaw *NAME, const StrRaw *MODEL,
    const StrRaw *LAYER) {
  return ::new (ACTOR) Actor800E68A4(LAYOUT, *CLASS, *NAME, *MODEL, *LAYER);
}
#endif
}
#pragma force_active off

inline Vec800E6DA0::~Vec800E6DA0() {
  TagVectorClear(this);
  if (DATA != NULL) {
    __dl__FPv(DATA);
  }
}

// so many tags fit into 256 megabytes
#define MOST_TAGS 0x09249249

static inline Tag *allocate_tags(u32 COUNT) {
  Tag *RESULT = (Tag *)__nw__FUl(COUNT * sizeof(Tag));
  if (RESULT == NULL) {
    fprintf(STDERR_FILE, "Memory allocation failure");
    abort();
  }
  return RESULT;
}

static inline void fill_n(Tag *FIRST, u32 COUNT, const Tag &VALUE) {
  while (COUNT != 0) {
    *FIRST = VALUE;
    --COUNT;
    ++FIRST;
  }
}

template <class T, bool TRIVIAL> struct CopyBackward;
template <class T> struct CopyBackward<T, false> {
  static T *run(T *FIRST, T *LAST, T *DLAST) {
    while (LAST > FIRST) {
      --DLAST;
      --LAST;
      *DLAST = *LAST;
    }
    return DLAST;
  }
};
template <class T> static inline T *copy_backward(T *FIRST, T *LAST, T *DLAST) {
  return CopyBackward<T, false>::run(FIRST, LAST, DLAST);
}

static inline u32 initial_capacity(const Vec800E6DA0 *VECTOR) {
  if (VECTOR->CAPACITY != 0) {
    return VECTOR->CAPACITY;
  }
  return 1;
}

// puts COUNT copies of VALUE in front of PLACE
#pragma push
#pragma force_active on
extern "C" void TagVectorInsert(Vec800E6DA0 *VECTOR, Tag *PLACE, u32 COUNT, const Tag &VALUE) {
  u32 WANTED;

  if (COUNT == 0) {
    return;
  }
  if (COUNT > MOST_TAGS || VECTOR->COUNT > MOST_TAGS - COUNT) {
    fprintf(STDERR_FILE, "vector::insert length error\n");
    abort();
  }
  WANTED = VECTOR->COUNT + COUNT;
  if (WANTED <= VECTOR->CAPACITY) {
    const Tag *FROM = &VALUE;

    Tag *END = VECTOR->end();
    u32 BEHIND = END - PLACE;
    if (COUNT > BEHIND) {
      Tag *TO = END;
      Tag *OLD_TAG;
      while (COUNT > BEHIND) {
        new (TO) Tag(*FROM);
        TO++;
        COUNT--;
        VECTOR->COUNT++;
      }
      for (OLD_TAG = PLACE; OLD_TAG < END; OLD_TAG++, TO++) {
        new (TO) Tag(*OLD_TAG);
        VECTOR->COUNT++;
      }
    } else {
      Tag *OLD_TAG;
      Tag *TO = END;
      for (OLD_TAG = END - COUNT; OLD_TAG < END; OLD_TAG++, TO++) {
        new (TO) Tag(*OLD_TAG);
        VECTOR->COUNT++;
      }
      if (END - (BEHIND - COUNT) <= FROM && FROM < END) {
        FROM += COUNT;
      }
      copy_backward(PLACE, PLACE + (BEHIND - COUNT), END);
    }
    fill_n(PLACE, COUNT, *FROM);
    return;
  }
  {
    Vec800E6DA0 GROWN;
    Tag *TO;
    Tag *OLD_TAG;
    Tag *END;
    Tag *FIRST_OLD;
    u32 CAPACITY;
    CAPACITY = initial_capacity(VECTOR);
    while (WANTED > CAPACITY) {
      if (CAPACITY < (MOST_TAGS / 2)) {
        CAPACITY *= 2;
      } else {
        CAPACITY = MOST_TAGS;
      }
    }
    GROWN.DATA = allocate_tags(CAPACITY);
    TO = GROWN.DATA;
    GROWN.CAPACITY = CAPACITY;
    FIRST_OLD = VECTOR->DATA;
    END = FIRST_OLD + VECTOR->COUNT;
    for (OLD_TAG = FIRST_OLD; OLD_TAG < PLACE; OLD_TAG++, TO++) {
      new (TO) Tag(*OLD_TAG);
      GROWN.COUNT++;
    }
    for (; COUNT != 0; TO++, COUNT--) {
      new (TO) Tag(VALUE);
      GROWN.COUNT++;
    }
    for (; OLD_TAG < END; OLD_TAG++, TO++) {
      new (TO) Tag(*OLD_TAG);
      GROWN.COUNT++;
    }
    GROWN.swap(*VECTOR);
  }
}
#pragma pop
// a declaration after the last function makes the compiler instantiate its templates before the c++ part ends
struct Flush800E6DA0;

// destroys the tags of a vector, the last one first
#pragma push
#pragma force_active on
#ifdef __MWERKS__
extern "C" void TagVectorClear(Vec800E6DA0 *VECTOR) {
  Tag *FIRST = VECTOR->DATA;
  Tag *TAG = FIRST + VECTOR->COUNT;
  while (TAG > FIRST) {
    TAG--;
    if (TAG != NULL) {
      if (&TAG->MOTION != NULL) {
        if (TAG->MOTION.p != NULL) {
          __dl__FPv(TAG->MOTION.p);
        }
      }
      if (TAG != NULL) {
        if (TAG->NAME.p != NULL) {
          __dl__FPv(TAG->NAME.p);
        }
      }
    }
  }
  VECTOR->COUNT = 0;
}
#else
extern "C" void TagVectorClear(Vec800E6DA0 *VECTOR) {
  Tag *TAG = VECTOR->end();
  while (TAG != VECTOR->DATA) {
    (--TAG)->~Tag();
  }
  VECTOR->COUNT = 0;
}
#endif
#pragma pop

#ifndef __MWERKS__
Actor800E68A4::Actor800E68A4(ResIface *SOURCE, Rec800C9A50 *DB)
  : SceneWidget800DC430(SOURCE, DB) {
  FAC = SOURCE;
  port_str_init(&MODEL_NAME, port_texdb_value(DB, "model").s);
  MOTION = {};
  MOTION_TICKS = 0;
  MOTION_TICK = 0;
  PLAYING = 0;
  LOOPS = port_texdb_value(DB, "loop").i != 0;
  FD2 = HAS_SHADOW = 0;
  TAG_CAPACITY = TAG_COUNT = 0;
  TAGS = CURRENT_TAG = NULL;
  RESOURCE = static_cast<Widget800DE674 *>(RES->v3("Model", port_str_data(MODEL_NAME.data)));
  NODE = RESOURCE != NULL ? port_model_create_node(RESOURCE) : NULL;
  SHADOW = NULL;
  TRAIL = NULL;
  HOLDER = NULL;
  HOLDER_JOINT = NO_JOINT;
  FADE_STEP = FLASH_SHADE = FLASH_STEP = 0.0f;
  FADE = 1.0f;
  FLASH_TICKS = 0;
  if (NODE != NULL) {
    const CfgVal MOTION = port_texdb_value(DB, "motion");
    if (MOTION.s[0] != 0) {
      ActorWidgetStartMotion(this, MOTION.s, LOOPS, 1, 0, START_BLEND_TICKS, 1.0f);
    }
    if (port_texdb_value(DB, "fogOff").i != 0) {
      NODE->flags |= NODE_NO_MIST;
    }
  }
  const CfgVal TAG = port_texdb_value(DB, "tagFile");
  if (TAG.s[0] != 0) {
    StrRaw PATH;
    port_str_init(&PATH, TAG.s);
    ActorWidgetReadTags(this, &PATH);
    port_str_destroy(&PATH, -1);
  }
}

Actor800E68A4::Actor800E68A4(ResIface *SOURCE, const StrRaw &KIND, const StrRaw &LABEL,
    const StrRaw &MODEL, const StrRaw &LAYER_LABEL)
  : SceneWidget800DC430(SOURCE, KIND, LABEL, LAYER_LABEL),
    FAC(SOURCE), MODEL_NAME(), MOTION(), MOTION_TICKS(0), MOTION_TICK(0), PLAYING(0), LOOPS(0), FD2(0), HAS_SHADOW(0),
    RESOURCE(NULL), NODE(NULL), SHADOW(NULL), TRAIL(NULL), HOLDER(NULL), HOLDER_JOINT(NO_JOINT),
    TAG_CAPACITY(0), TAG_COUNT(0), TAGS(NULL), CURRENT_TAG(NULL),
    FADE_STEP(0.0f), FADE(1.0f), FLASH_SHADE(0.0f), FLASH_STEP(0.0f), FLASH_TICKS(0) {
  StrAppend(&MODEL_NAME, &MODEL, 0, -1);
  RESOURCE = static_cast<Widget800DE674 *>(RES->v3("Model", port_str_data(MODEL_NAME.data)));
  if (RESOURCE != NULL) {
    NODE = port_model_create_node(RESOURCE);
    if (NODE != NULL) NODE->ANIMATION = NULL;
  }
}

Actor800E68A4::~Actor800E68A4() {
  if (SHADOW != NULL) ModelDeleteNode(RESOURCE, SHADOW);
  if (NODE != NULL) ModelDeleteNode(RESOURCE, NODE);
  for (u32 i = 0; i < TAG_COUNT; ++i) {
    port_str_destroy(&TAGS[i].MOTION, -1);
    port_str_destroy(&TAGS[i].NAME, -1);
  }
  __dl__FPv(TAGS);
  port_str_destroy(&MOTION, -1);
  port_str_destroy(&MODEL_NAME, -1);
}

// starts the motion an actor of the port begins with
PORT_C_ENTRY void port_actor_initial_motion(Actor800E68A4 *ACTOR, const char *MOTION, f32 SPEED, u8 LOOP) {
  GNode *NODE = ACTOR->NODE;
  if (NODE == NULL || ACTOR->RESOURCE == NULL) return;
  StrRaw KEY;
  port_str_init(&KEY, MOTION);
  Anim8006387C *ANIMATION = static_cast<Anim8006387C *>(
    ModelGetMotion(ACTOR->RESOURCE, &KEY));
  NODE->ANIMATION = ANIMATION;
  NODE->SPEED = SPEED;
  if (ANIMATION != NULL) {
    StrAppend(&ACTOR->MOTION, &KEY, 0, -1);
    ACTOR->MOTION_TICKS = ANIMATION->LAST_FRAME;
    ACTOR->MOTION_TICK = 0;
    ACTOR->PLAYING = 1;
    ACTOR->LOOPS = LOOP;
    port_gnode_set_frame(NODE, 0.0f);
    NODE->flags = (NODE->flags & ~MOTION_ENDINGS) | (LOOP ? NODE_LOOPS : NODE_PLAYS_ONCE);
  }
  port_str_destroy(&KEY, -1);
}

void Actor800E68A4::v0() {
  ActorWidgetUpdate(this);
}

void Actor800E68A4::v1() {
  ActorWidgetPlace(reinterpret_cast<u8 *>(this));
}

void Actor800E68A4::v2() {
  if (RESOURCE == NULL || NODE == NULL || SHADOW == NULL) return;
  if (HOLDER != NULL && HOLDER->NODE != NULL && HOLDER_JOINT >= 0) {
    Mtx LOCAL;
    Mtx PARENT_MTX;
    GNode *ANCHOR = HOLDER->NODE;
    Mtx *MATRICES = static_cast<Mtx *>(ActorGetMatrices(ANCHOR));
    GInfo *SKELETON = ActorGetSkeleton(ANCHOR);
    if (MATRICES != NULL && SKELETON != NULL && HOLDER_JOINT < SKELETON->COUNT) {
      JointUndoOrientation(PORT_PTR(SkeletonJoint, SKELETON->JOINTS) + HOLDER_JOINT, LOCAL);
      PSMTXConcat(MATRICES[HOLDER_JOINT], LOCAL, LOCAL);
      PSMTXConcat(ANCHOR->m10, LOCAL, PARENT_MTX);
      PSMTXConcat(PARENT_MTX, NODE->m10, NODE->m10);
      PSMTXConcat(SHADOW->m10, PARENT_MTX, SHADOW->m10);
    }
  }
  if (HAS_SHADOW) {
    ShadowFlatten(SHADOW, NODE);
  }
}

void Actor800E68A4::v3(void *) {
  ActorWidgetDraw(reinterpret_cast<u8 *>(this));
}

void Actor800E68A4::v18() {
  ActorWidgetAdvance(this);
}
#endif

#include "game/proto/list_box_and_window_slots.h"
