#include "m2c/m2c_prelude.h"
#include "game/model/node_record.h"
#include "game/model/node_names.h"
#include "game/map/map_record.h"
#include "game/gfx/light_fog.h"
#include "game/battle/splash_script.h"
#include "game/battle/battle_sub_work.h"
#include "game/battle/footprints_work.h"
#include "game/battle/splash_work.h"
#include "game/system/proc_record.h"
#include "game/gfx/camera_record.h"
#include "game/game_new.h"
#include "game/gx_batch.h"
#include "game/gx_fifo.h"
#include "game/gxcolor.h"
#include "game/mtx.h"
#include "game/battle/particle_arrays.h"
#include "game/port_interp.h"
#include "game/port_wide.h"
#include "game/vec3.h"
#include "game/proto/debug_functions.h"
#include "game/proto/system_functions.h"
#include "game/proto/map_functions_apart.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/battle_functions.h"
#include "game/proto/proc.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/GActor.h"
#include "game/proto/GCamera.h"
#include "game/proto/gx_cache.h"
#include "game/proto/texture_image.h"
#include "game/proto/arena.h"
#include "game/proto/battle_scene_effects.h"
#ifndef __MWERKS__
#ifdef PORT_AURORA
#include <string.h>
#else
void *memset(void *BLOCK, s32 VALUE, u32 SIZE);
#endif
#include "game/msl_array.h"
#endif
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off

// what the battle scene has beside its actors (E_BattleSubProc): splashes, footprints, blends between two motions, and the light

// the strings of the file and those before it, in the original's order. the function itself is stripped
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
  P[28] = "E_BattleSubProc";
  P[29] = "lfoot";
  P[30] = "rfoot";
  P[31] = "lfoot2";
  P[32] = "rfoot2";
  P[33] = "tail";
  P[34] = "E_LightChangeProc";
  P[35] = "E_FootProc";
  P[36] = "E_SplashProc";
  P[37] = "root";
  P[38] = "map10_sea";
  P[39] = "map13_sea";
  P[40] = "map14_sea";
  P[41] = "map18_swamp";
  P[42] = "map07_river";
  P[43] = "map15_river";
  P[44] = "map25_river";
  P[45] = "%sEID_WATERSPLASH%s";
  P[46] = "zmap/";
  P[47] = ".gs";
  P[48] = ".g";
  P[49] = ".ga";
  P[50] = ".tpl";
  P[51] = "cam";
  P[52] = "";
}

typedef struct FootEffectData {
  Vec ORIGINS[2];
  const char *JOINTS[9];
  Vec DIRECTIONS[2];
} FootEffectData;

PORT_C_BEGIN
extern const FootEffectData lbl_802872F8;
#ifndef PORT_AURORA
extern u32 lbl_80287270[];
#endif
extern Vec lbl_802872E0;
extern Vec lbl_802872EC;
extern ProcWord BattleSubScript[9];
extern ProcWord LightChangeScript[12];
extern ProcWord FootprintsScript[10];
#ifdef __MWERKS__
void *__nw__FUl(u32 SIZE);
void __dl__FPv(void *BLOCK);
void *__construct_new_array(void *BLOCK, void (*CONSTRUCT)(void *), void (*DESTROY)(void *), u32 SIZE, u32 COUNT);
#endif
#ifdef PORT_GAME_SDK
void PSMTXRotRad(Mtx MATRIX, s32 AXIS, f32 ANGLE);
void PSMTXConcat(Mtx LEFT, Mtx RIGHT, Mtx RESULT);
void PSMTXScale(Mtx MATRIX, f32 X, f32 Y, f32 Z);
void PSMTXTrans(Mtx MATRIX, f32 X, f32 Y, f32 Z);
void PSMTXMultVec(Mtx MATRIX, Vec *FROM, Vec *TO);
f32 PSVECDotProduct(Vec *A, Vec *B);
f32 PSVECMag(Vec *VECTOR);
void PSVECNormalize(Vec *FROM, Vec *TO);
void PSVECSubtract(Vec *A, Vec *B, Vec *RESULT);
f64 acos(f64 VALUE);
void DCFlushRange(void *BLOCK, u32 SIZE);
int sprintf(char *TEXT, const char *FORMAT, ...);
int strcmp(const char *A, const char *B);
void GXBegin(s32 TYPE, s32 FORMAT, s32 COUNT);
void GXClearVtxDesc(void);
void GXLoadPosMtxImm(Mtx MATRIX, s32 INDEX);
void GXLoadTexObj(void *TEXTURE, s32 MAP);
void GXSetVtxAttrFmt(s32 FORMAT, s32 ATTRIBUTE, s32 COUNT, s32 TYPE, s32 FRACTION);
void GXSetVtxDesc(s32 ATTRIBUTE, s32 TYPE);
void GXSetCopyClear(GXColor COLOR, u32 DEPTH);
s32 GXGetTexBufferSize(s32 WIDTH, s32 HEIGHT, s32 FORMAT, s32 MIPMAP, s32 LEVELS);
#endif
PORT_C_END

// the colours of the water
extern GXColor lbl_803797EC;
extern GXColor lbl_803797F0;
extern GXColor lbl_803797F4;
extern GXColor lbl_803797F8;
extern GXColor lbl_803797FC;
extern GXColor lbl_80379800;
extern GXColor lbl_80379804;
extern GXColor lbl_80379808;
// the light at 128
extern GXColor lbl_803797E0;
extern GXColor lbl_803797E4;
extern u32 lbl_803797E8;
extern const GXColor lbl_8037AA10;
extern const f32 lbl_80379824;
extern const f32 lbl_80379834;
// half a unit, how far a foot has to come down for a print
extern const f32 lbl_80379848;
extern const f32 lbl_80379864;
extern const f32 lbl_80379868;

#define PARTICLES 16
#define DEGREE 0.0174532924f

// splashes and footprints are kept the same way: the free ones are in ptrs from free on, the others are chained from head to tail
#define TAKE_PARTICLE(POOL, PARTICLE) \
  (PARTICLE) = *(POOL)->free; \
  if ((PARTICLE) == NULL) { \
    return NULL; \
  } \
  (PARTICLE)->prev = (POOL)->tail; \
  (PARTICLE)->next = NULL; \
  if ((POOL)->tail != NULL) { \
    (POOL)->tail->next = (PARTICLE); \
  } \
  if ((POOL)->head == NULL) { \
    (POOL)->head = (PARTICLE); \
  } \
  (POOL)->tail = (PARTICLE); \
  (POOL)->free++; \
  (POOL)->count++; \
  return (PARTICLE);

#define FREE_PARTICLE(POOL, PARTICLE) \
  if ((PARTICLE) != NULL) { \
    if ((PARTICLE)->next != NULL) { \
      (PARTICLE)->next->prev = (PARTICLE)->prev; \
    } \
    if ((PARTICLE)->prev != NULL) { \
      (PARTICLE)->prev->next = (PARTICLE)->next; \
    } \
    if ((PARTICLE) == (POOL)->head) { \
      (POOL)->head = (PARTICLE)->next; \
    } \
    if ((PARTICLE) == (POOL)->tail) { \
      (POOL)->tail = (PARTICLE)->prev; \
    } \
    (POOL)->free--; \
    (POOL)->count--; \
    *(POOL)->free = (PARTICLE); \
  }

static inline SplashParticle *take_splash(SplashParticlePool *POOL) {
  SplashParticle *SPLASH;
  TAKE_PARTICLE(POOL, SPLASH)
}

static inline void free_splash(SplashParticlePool *POOL, SplashParticle *SPLASH) {
  FREE_PARTICLE(POOL, SPLASH)
}

static inline SplashParticle *next_splash(SplashParticlePool *POOL, SplashParticle *SPLASH) {
  return SPLASH == NULL ? POOL->head : SPLASH->next;
}

static inline u8 is_moving(GNode *NODE) {
  return ((NODE->flags >> 4) & 1) ^ 1;
}

static inline f32 random_between(f32 LOWEST, f32 HIGHEST) {
  return EaseStraight(LOWEST, HIGHEST, 1000.0f, (f32)(GetVisualRnd() % 1000));
}

// puts a splash near PLACE, on the water, with a size and a direction of its own
static inline void place_splash(GNode *NODE, Vec PLACE) {
  Mtx MOVE;
  Mtx SCALE;
  Mtx TURN;
  Mtx TURNED;
  f32 SHIFT_X = random_between(-0.01f, 0.01f);
  f32 SHIFT_Z = random_between(-0.01f, 0.01f);
  f32 SIZE = random_between(0.2f, 0.3f);
  f32 ANGLE = DEGREE * random_between(0.0f, 360.0f);
  PLACE.x += SHIFT_X;
  PLACE.y = 2.4f;
  PLACE.z += SHIFT_Z;
  PSMTXRotRad(TURN, 'Y', ANGLE);
  PSMTXScale(SCALE, SIZE, SIZE, SIZE);
  PSMTXTrans(MOVE, PLACE.x, PLACE.y, PLACE.z);
  PSMTXConcat(SCALE, TURN, TURNED);
  PSMTXConcat(MOVE, TURNED, NODE->m10);
  ActorSetFrame(NODE, 0.0f);
}

static inline void splash(SplashEffectProc *PROC, Vec PLACE) {
  SplashParticle *SPLASH = take_splash((SplashParticlePool *)PROC->W.POOL);
  if (SPLASH != NULL) {
    place_splash(&SPLASH->body, PLACE);
  }
}

// what is lower than this is in the water
#define WATER_LEVEL 2.69999981f

#pragma use_lmw_stmw on
// every six ticks water splashes at the body, at the feet by turns and at the tail, as far as they are low enough. one that has two
// feet splashes a quarter of the way to its body
void SplashTick(SplashEffectProc *PROC) {
  GNode *NODE;
  Vec ROOT;
  Vec LEFT;
  Vec RIGHT;
  Vec LEFT_BACK;
  Vec RIGHT_BACK;
  Vec TAIL;
  s32 ROOT_JOINT;
  s32 LEFT_JOINT;
  s32 RIGHT_JOINT;
  s32 LEFT_BACK_JOINT;
  s32 RIGHT_BACK_JOINT;
  s32 TAIL_JOINT;
  SplashParticle *SPLASH;

#ifndef __MWERKS__
  if (PROC->W.POOL == NULL || PROC->W.OWNER_MODEL == NULL) {
    return;
  }
#endif
  if (PROC->W.OWNER_MODEL->col.a == 0xFF && PROC->W.FRAME % 6 == 0) {
    ROOT_JOINT = ActorFindJoint((u8 *)PROC->W.OWNER_MODEL, (sptr)"root");
    if (ROOT_JOINT < 0) {
      return;
    }
    ActorGetJointPosition(PROC->W.OWNER_MODEL, ROOT_JOINT, &ROOT);
    if (ROOT.y < WATER_LEVEL) {
      splash(PROC, ROOT);
    }
    LEFT_JOINT = ActorFindJoint((u8 *)PROC->W.OWNER_MODEL, (sptr)"lfoot");
    RIGHT_JOINT = ActorFindJoint((u8 *)PROC->W.OWNER_MODEL, (sptr)"rfoot");
    LEFT_BACK_JOINT = ActorFindJoint((u8 *)PROC->W.OWNER_MODEL, (sptr)"lfoot2");
    RIGHT_BACK_JOINT = ActorFindJoint((u8 *)PROC->W.OWNER_MODEL, (sptr)"rfoot2");
    TAIL_JOINT = ActorFindJoint((u8 *)PROC->W.OWNER_MODEL, (sptr)"tail");
    if (LEFT_JOINT < 0 || RIGHT_JOINT < 0) {
      return;
    }
    ActorGetJointPosition(PROC->W.OWNER_MODEL, LEFT_JOINT, &LEFT);
    ActorGetJointPosition(PROC->W.OWNER_MODEL, RIGHT_JOINT, &RIGHT);
    ActorGetJointPosition(PROC->W.OWNER_MODEL, LEFT_BACK_JOINT, &LEFT_BACK);
    ActorGetJointPosition(PROC->W.OWNER_MODEL, RIGHT_BACK_JOINT, &RIGHT_BACK);
    ActorGetJointPosition(PROC->W.OWNER_MODEL, TAIL_JOINT, &TAIL);
    if (LEFT_BACK_JOINT < 0 || RIGHT_BACK_JOINT < 0) {
      if (PROC->W.STEPS & 1) {
        if (LEFT.y < WATER_LEVEL) {
          LEFT.x = EaseStraight(LEFT.x, ROOT.x, 1.0f, 0.25f);
          LEFT.z = EaseStraight(LEFT.z, ROOT.z, 1.0f, 0.25f);
          splash(PROC, LEFT);
        }
      } else if (RIGHT.y < WATER_LEVEL) {
        RIGHT.x = EaseStraight(RIGHT.x, ROOT.x, 1.0f, 0.25f);
        RIGHT.z = EaseStraight(RIGHT.z, ROOT.z, 1.0f, 0.25f);
        splash(PROC, RIGHT);
      }
    } else if (PROC->W.STEPS & 1) {
      if (LEFT.y < WATER_LEVEL) {
        splash(PROC, LEFT);
      }
      if (RIGHT_BACK.y < WATER_LEVEL) {
        splash(PROC, RIGHT_BACK);
      }
    } else {
      if (RIGHT.y < WATER_LEVEL) {
        splash(PROC, RIGHT);
      }
      if (LEFT_BACK.y < WATER_LEVEL) {
        splash(PROC, LEFT_BACK);
      }
    }
    if (TAIL_JOINT >= 0 && TAIL.y < WATER_LEVEL) {
      splash(PROC, TAIL);
    }
    PROC->W.STEPS++;
  }
  for (SPLASH = NULL; (SPLASH = next_splash((SplashParticlePool *)PROC->W.POOL, SPLASH)) != NULL;) {
    NODE = &SPLASH->body;
    ActorAdvance(NODE);
    ActorUpdateAndDraw(NODE);
    if (!is_moving(NODE)) {
      free_splash((SplashParticlePool *)PROC->W.POOL, SPLASH);
    }
  }
  PROC->W.FRAME++;
}

static inline void set_water_color(SplashEffectProc *PROC, GXColor COLOR) {
  PROC->W.COLOR.r = COLOR.r;
  PROC->W.COLOR.g = COLOR.g;
  PROC->W.COLOR.b = COLOR.b;
  PROC->W.COLOR.a = COLOR.a;
}

// what the constructor of a pool does, then its particles are made, all of them free
#ifdef __MWERKS__
#define INIT_POOL(POOL) \
  if ((POOL) != NULL) { \
    (POOL)->arr = NULL; \
    (POOL)->ptrs = NULL; \
    (POOL)->free = NULL; \
    (POOL)->count = 0; \
    (POOL)->head = NULL; \
    (POOL)->tail = NULL; \
  }

static inline void make_splashes(SplashParticlePool *POOL, s32 WANTED, s32 *COUNT) {
  u32 SIZE;
  s32 i;

  POOL->capacity = WANTED;
  *COUNT = POOL->capacity;
  SIZE = *COUNT * sizeof(SplashParticle);
  POOL->arr = (SplashParticle *)__construct_new_array(ArenaAllocPlain(SIZE + 0x10), SplashParticleConstruct, 0, sizeof(SplashParticle), *COUNT);
  POOL->ptrs = (SplashParticle **)ArenaAllocPlain((POOL->capacity + 1) << 2);
  DCFlushRange(POOL->arr, SIZE);
  DCFlushRange(POOL->ptrs, (POOL->capacity + 1) << 2);
  for (POOL->count = i = 0; i < POOL->capacity; i++) {
    POOL->ptrs[i] = &POOL->arr[i];
  }
  POOL->ptrs[POOL->capacity] = NULL;
  POOL->free = POOL->ptrs;
  POOL->head = NULL;
  POOL->tail = NULL;
}
#else
static void construct_splash_particle(void *OBJECT, s32 FLAGS) {
  (void)FLAGS;
  SplashParticleConstruct((SplashParticle *)OBJECT);
}

static int make_splashes(SplashParticlePool *POOL, s32 COUNT) {
  s32 SIZE = COUNT * sizeof(*POOL->arr);
  void *BLOCK = ArenaAllocPlain(SIZE + PORT_ARRAY_HEADER_SIZE);
  if (!BLOCK) {
    return 0;
  }
  POOL->ptrs = ArenaAllocPlain((COUNT + 1) * sizeof(*POOL->ptrs));
  if (!POOL->ptrs) {
    ArenaFreeTagged(BLOCK);
    return 0;
  }
  POOL->arr = __construct_new_array(BLOCK, construct_splash_particle, NULL, sizeof(*POOL->arr), COUNT);
  POOL->capacity = COUNT;
  POOL->free = POOL->ptrs;
  POOL->head = POOL->tail = NULL;
  POOL->count = 0;
  for (s32 i = 0; i < COUNT; ++i) {
    POOL->ptrs[i] = &POOL->arr[i];
  }
  POOL->ptrs[COUNT] = NULL;
  DCFlushRange(POOL->arr, SIZE);
  DCFlushRange(POOL->ptrs, (COUNT + 1) * sizeof(*POOL->ptrs));
  return 1;
}
#endif

#pragma push
#pragma opt_common_subs off
// takes the colour of the water from the map, and loads the splash
void SplashInit(SplashEffectProc *PROC) {
  char FILE[0x40];
  SplashParticlePool *POOL;
  Map_800416DC *MAP;
  char *NAME;
#ifdef __MWERKS__
  s32 COUNT;
  u32 OFFSET;
#endif
  GNode *NODE;
  s32 i;

  set_water_color(PROC, lbl_803797EC);
  MAP = MapGetCurrent();
  if (MAP != NULL) {
    NAME = MAP->NAME;
    if (strcmp(NAME, "map10_sea") == 0) {
      set_water_color(PROC, lbl_803797F0);
    } else if (strcmp(NAME, "map13_sea") == 0) {
      set_water_color(PROC, lbl_803797F4);
    } else if (strcmp(NAME, "map14_sea") == 0) {
      set_water_color(PROC, lbl_803797F8);
    } else if (strcmp(NAME, "map18_swamp") == 0) {
      set_water_color(PROC, lbl_803797FC);
    } else if (strcmp(NAME, "map07_river") == 0) {
      set_water_color(PROC, lbl_80379800);
    } else if (strcmp(NAME, "map15_river") == 0) {
      set_water_color(PROC, lbl_80379804);
    } else if (strcmp(NAME, "map25_river") == 0) {
      set_water_color(PROC, lbl_80379808);
    } else {
      ConsoleSetHidden(0);
    }
  }
  POOL = __nw__FUl(sizeof(*POOL));
#ifdef __MWERKS__
  INIT_POOL(POOL)
  PROC->W.POOL = POOL;
  make_splashes(PROC->W.POOL, PARTICLES, &COUNT);
#else
  if (POOL == NULL) {
    return;
  }
  if (!make_splashes(POOL, PARTICLES)) {
    __dl__FPv(POOL);
    return;
  }
  PROC->W.POOL = POOL;
#endif
  PROC->W.FRAME = 0;
  PROC->W.STEPS = 0;
  PROC->W.RENDER_MODEL = GActorCreate();
#ifndef __MWERKS__
  if (PROC->W.RENDER_MODEL == NULL) {
    ArenaFreeTagged(port_destroy_new_array(POOL->arr, NULL));
    ArenaFreeTagged(POOL->ptrs);
    __dl__FPv(POOL);
    PROC->W.POOL = NULL;
    return;
  }
#endif
  sprintf(FILE, "%sEID_WATERSPLASH%s", "zmap/", ".gs");
  ActorSetModel(PROC->W.RENDER_MODEL, FILE);
  sprintf(FILE, "%sEID_WATERSPLASH%s", "zmap/", ".g");
  ActorSetSkeleton(PROC->W.RENDER_MODEL, FILE);
  sprintf(FILE, "%sEID_WATERSPLASH%s", "zmap/", ".ga");
  ActorSetAnimation(PROC->W.RENDER_MODEL, FILE);
  sprintf(FILE, "%sEID_WATERSPLASH%s", "zmap/", ".tpl");
  ActorSetTextures(PROC->W.RENDER_MODEL, FILE);
  ActorPrepare(PROC->W.RENDER_MODEL);
#ifdef __MWERKS__
  for (i = 0, OFFSET = 0; i < PARTICLES; i++, OFFSET += sizeof(SplashParticle)) {
    NODE = (GNode *)((u8 *)((SplashParticlePool *)PROC->W.POOL)->arr + OFFSET + 8);
#else
  for (i = 0; i < PARTICLES; i++) {
    NODE = &POOL->arr[i].body;
#endif
    ActorInit(NODE);
    NODE->parent = PROC->W.RENDER_MODEL;
    NODE->col.r = PROC->W.COLOR.r;
    NODE->col.g = PROC->W.COLOR.g;
    NODE->col.b = PROC->W.COLOR.b;
    NODE->col.a = PROC->W.COLOR.a;
    NODE->LAYER = 3;
    ActorPrepare(NODE);
  }
}
#pragma pop

// leaves footprints of an actor from now on
void FootprintsOpen(sptr MODEL) {
  PROC_VIEW_OF(FootEffectProc, ProcStart(FootprintsScript, (void *)4))->W.MODEL = (GNode *)MODEL;
}

void FootprintsClose(FootEffectProc *PROC) {
  PartPool *POOL = PROC->W.POOL;
  if (POOL != NULL) {
#ifdef __MWERKS__
    if (POOL->arr != NULL) {
      if (POOL->arr != NULL) {
        // rule: bytes the array allocation cookie sits 0x10 below the elements
        ArenaFreeTagged((u8 *)POOL->arr - 0x10);
      }
      POOL->arr = NULL;
    }
    if (POOL->ptrs != NULL) {
      ArenaFreeTagged(POOL->ptrs);
      POOL->ptrs = NULL;
    }
#else
    ArenaFreeTagged(port_destroy_new_array(POOL->arr, NULL));
    ArenaFreeTagged(POOL->ptrs);
#endif
    __dl__FPv(POOL);
  }
  PROC->W.POOL = NULL;
}

void FootprintsTick(FootEffectProc *PROC);

void FootprintsUpdate(FootEffectProc *PROC) {
  FootprintsTick(PROC);
}

#ifdef __MWERKS__
static inline void make_prints(FootEffectProc *PROC, s32 WANTED) {
  s32 COUNT;
  s32 i;
  PartPool *POOL;
  s32 SIZE;

  POOL = PROC->W.POOL;
  POOL->capacity = WANTED;
  COUNT = POOL->capacity;
  SIZE = COUNT * sizeof(Part);
  POOL->arr = __construct_new_array(ArenaAllocPlain(SIZE + 0x10), FootprintConstruct, NULL, sizeof(Part), COUNT);
  POOL->ptrs = ArenaAllocPlain((POOL->capacity + 1) * 4);
  DCFlushRange(POOL->arr, SIZE);
  DCFlushRange(POOL->ptrs, (POOL->capacity + 1) * 4);
  POOL->count = 0;
  for (i = 0; i < POOL->capacity; i++) {
    POOL->ptrs[i] = &POOL->arr[i];
  }
  POOL->ptrs[POOL->capacity] = NULL;
  POOL->free = POOL->ptrs;
  POOL->head = NULL;
  POOL->tail = NULL;
}
#else
static void construct_foot_particle(void *OBJECT, s32 FLAGS) {
  (void)FLAGS;
  FootprintConstruct((Part *)OBJECT);
}

static PartPool *new_foot_pool(s32 COUNT) {
  PartPool *POOL = __nw__FUl(sizeof(*POOL));
  if (!POOL) {
    return NULL;
  }
  s32 SIZE = COUNT * sizeof(*POOL->arr);
  void *BLOCK = ArenaAllocPlain(SIZE + PORT_ARRAY_HEADER_SIZE);
  if (!BLOCK) {
    __dl__FPv(POOL);
    return NULL;
  }
  POOL->ptrs = ArenaAllocPlain((COUNT + 1) * sizeof(*POOL->ptrs));
  if (!POOL->ptrs) {
    ArenaFreeTagged(BLOCK);
    __dl__FPv(POOL);
    return NULL;
  }
  POOL->arr = __construct_new_array(BLOCK, construct_foot_particle, NULL, sizeof(*POOL->arr), COUNT);
  POOL->free = POOL->ptrs;
  POOL->head = POOL->tail = NULL;
  POOL->count = 0;
  for (s32 i = 0; i < COUNT; ++i) {
    POOL->ptrs[i] = &POOL->arr[i];
  }
  POOL->ptrs[COUNT] = NULL;
  DCFlushRange(POOL->arr, SIZE);
  DCFlushRange(POOL->ptrs, (COUNT + 1) * sizeof(*POOL->ptrs));
  return POOL;
}
#endif

void FootprintsBegin(FootEffectProc *PROC) {
#ifdef __MWERKS__
  PartPool *POOL;

  POOL = __nw__FUl(sizeof(*POOL));
  INIT_POOL(POOL)
  PROC->W.POOL = POOL;
  make_prints(PROC, PARTICLES);
#else
  PROC->W.POOL = new_foot_pool(PARTICLES);
#endif
  PROC->W.HEIGHTS[0] = 0.0f;
  PROC->W.HEIGHTS[1] = 0.0f;
  PROC->W.HEIGHTS[2] = 0.0f;
  PROC->W.HEIGHTS[3] = 0.0f;
}

static inline Part *take_print(PartPool *POOL) {
  Part *PRINT;
  TAKE_PARTICLE(POOL, PRINT)
}

static inline void free_print(PartPool *POOL, Part *PRINT) {
  FREE_PARTICLE(POOL, PRINT)
}

static inline Part *next_print(PartPool *POOL, Part *PRINT) {
  if (PRINT == NULL) {
    return POOL->head;
  }
  return PRINT->next;
}

// how long a print stays, and how high above the ground it lies
#define PRINT_TICKS 180
#define PRINT_HEIGHT 0.01f

static inline void place_print(Part *PRINT, Vec PLACE, f32 ANGLE) {
  PRINT->STATE.life = PRINT_TICKS;
  PRINT->STATE.pos.x = PLACE.x;
  PRINT->STATE.pos.y = PLACE.y;
  PRINT->STATE.pos.z = PLACE.z;
  PRINT->STATE.ang = ANGLE;
  PRINT->STATE.pos.y = PRINT_HEIGHT;
}

void FootprintDraw(PartState *PRINT);

static inline u8 show_print(Part *PRINT) {
  // the state view keeps position setup before the lifetime load
  PartState *STATE = &PRINT->STATE;

  STATE->life--;
  if (STATE->life <= 0) {
    return 0;
  }
  CameraAddDrawAt(PASS_TRANSLUCENT, 1, FootprintDraw, (sptr)&STATE->pos);
  return 1;
}

// the predicate keeps the iterator result in its input register
static inline int has_print(Part *PRINT) { return PRINT != NULL; }

typedef struct FootJoints {
  const char *NAMES[4];
} FootJoints;

// a foot that has come down from half a unit higher leaves a print, turned the way the foot points
void FootprintsTick(FootEffectProc *PROC) {
  FootJoints JOINTS;
  Vec FOOT;
  Vec FORWARD;
  Vec WAY;
  Vec PLACE;
  s32 JOINT;
  f32 ANGLE;
  f32 COSINE;
  Mtx TURN;
  s32 i;
  Part *PRINT;
  Part *NEW_PRINT;
#ifdef PORT_AURORA
  const FootEffectData *DATA = &lbl_802872F8;
#else
  // the original finds them from the start of the strings before them
  typedef struct FootEffectTable80287270 {
    u8 PAD0[0xB4];
    FootJoints JOINTS;
    Vec FORWARD;
    Vec WAY;
  } FootEffectTable80287270;
  const FootEffectTable80287270 *BASE = (const FootEffectTable80287270 *)&lbl_80287270;
#endif
#ifndef __MWERKS__
  if (PROC->W.POOL == NULL || PROC->W.MODEL == NULL) {
    return;
  }
  if (PROC->W.MODEL->col.a == 0xFF && PROC->W.MODEL->MATRICES != NULL) {
#else
  if (PROC->W.MODEL->col.a == 0xFF) {
#endif
#ifdef PORT_AURORA
    memcpy(JOINTS.NAMES, DATA->JOINTS + 5, sizeof(JOINTS.NAMES));
#else
    JOINTS = BASE->JOINTS;
#endif
    for (i = 0; i < 4; i++) {
      JOINT = ActorFindJoint((u8 *)PROC->W.MODEL, (sptr)JOINTS.NAMES[i]);
      if (JOINT >= 0) {
        ActorGetJointPosition(PROC->W.MODEL, JOINT, &FOOT);
        if (PROC->W.HEIGHTS[i] > FOOT.y + lbl_80379848 && FOOT.y < 1.5f) {
#ifdef PORT_AURORA
          FORWARD = DATA->DIRECTIONS[0];
          WAY = DATA->DIRECTIONS[1];
#else
          FORWARD = BASE->FORWARD;
          WAY = BASE->WAY;
#endif
          ANGLE = 0.0f;
          PSMTXConcat(PROC->W.MODEL->m10, PROC->W.MODEL->MATRICES[JOINT], TURN);
          TURN[0][3] = 0.0f;
          TURN[1][3] = 0.0f;
          TURN[2][3] = 0.0f;
          PSMTXMultVec(TURN, &WAY, &WAY);
          WAY.y = 0.0f;
          if (PSVECMag(&WAY) > 0.0f) {
            PSVECNormalize(&WAY, &WAY);
            COSINE = PSVECDotProduct(&FORWARD, &WAY);
            if (COSINE >= 1.0f) {
              ANGLE = 0.0f;
            } else if (COSINE <= -1.0f) {
              ANGLE = 180.0f;
            } else {
              ANGLE = 57.2957802f * (f32)acos(COSINE);
            }
            if (WAY.x < 0.0f) {
              ANGLE = 360.0f - ANGLE;
            }
          }
          PLACE = FOOT;
          PLACE.y = PRINT_HEIGHT;
          NEW_PRINT = take_print(PROC->W.POOL);
          if (NEW_PRINT != NULL) {
            place_print(NEW_PRINT, PLACE, ANGLE);
          }
          PROC->W.HEIGHTS[i] = FOOT.y;
        }
        if (FOOT.y > PROC->W.HEIGHTS[i]) {
          PROC->W.HEIGHTS[i] = FOOT.y;
        }
      }
    }
  }
  PRINT = NULL;
  while (has_print(PRINT = next_print(PROC->W.POOL, PRINT))) {
    if (!show_print(PRINT)) {
      free_print(PROC->W.POOL, PRINT);
    }
  }
}

// draws a print, picture 9 of the map's own textures. it fades out in its last second
void FootprintDraw(PartState *PRINT) {
  Mtx MOVE;
  Mtx TURN;
  Mtx VIEW;
#ifdef PORT_GAME_SDK
  u8 TEXTURE[0x20];
#else
  GXTexObj TEXTURE[1];
#endif
  Vec PLACE;
  Obj8037554C *MAP;
  f32 ANGLE;
  u8 ALPHA;
  f32 NEAR_Z;
  f32 MIDDLE;
  f32 RIGHT;
  f32 LEFT;
  f32 FAR_Z;

  MAP = PORT_CAST(Obj8037554C *, MapGetCurrent());
  if (MAP != NULL) {
    PLACE = PRINT->pos;
    ANGLE = PRINT->ang;
    PSMTXTrans(MOVE, PLACE.x, PLACE.y, PLACE.z);
    PSMTXRotRad(TURN, 'y', DEGREE * ANGLE);
    PSMTXConcat(MOVE, TURN, VIEW);
    PSMTXConcat(*CameraGetView(), VIEW, VIEW);
    PORT_INTERP_GROUP(PRINT, NULL, 0, 0.0f, 0);
    GXLoadPosMtxImm(VIEW, 0);
    GXCacheCurrentMtx(0);
    TexturesInitTexObj((void *)MAP->TEXTURES, TEXTURE, 9);
    GXLoadTexObj(TEXTURE, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxDesc(0xD, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    GXCacheCullMode(2);
    GXCacheNumChans(1);
    GXCacheChanCtrl(4, 0, 1, 1, 0, 0, 2);
    GXCacheNumTexGens(1);
    GXCacheNumTevStages(1);
    GXCacheTevOrder(0, 0, 0, 4);
    GXCacheTexCoordGen(0, 1, 4, 0x3C);
    GXCacheBlendMode(1, 4, 5, 7);
    GXCacheTevOp(0, 0);
    ALPHA = 0xFF;
    if (PRINT->life < 60) {
      ALPHA = EaseStraight(0.0f, 255.0f, 60.0f, PRINT->life);
    }
    PORT_INTERP_MEMBER(0, -PRINT->life);
    GXBegin(0x98, 0, 4);
    // 1, 0, 1.125 and 0.125
    RIGHT = lbl_80379834;
    MIDDLE = lbl_80379824;
    LEFT = -RIGHT;
    NEAR_Z = lbl_80379864;
    FAR_Z = LEFT + lbl_80379868;
    GXPosition3f32(RIGHT, MIDDLE, NEAR_Z);
    GXColor4u8(0xFF, 0xFF, 0xFF, ALPHA);
    GXTexCoord2f32(MIDDLE, MIDDLE);
    GXPosition3f32(LEFT, MIDDLE, NEAR_Z);
    GXColor4u8(0xFF, 0xFF, 0xFF, ALPHA);
    GXTexCoord2f32(RIGHT, MIDDLE);
    GXPosition3f32(RIGHT, MIDDLE, FAR_Z);
    GXColor4u8(0xFF, 0xFF, 0xFF, ALPHA);
    GXTexCoord2f32(MIDDLE, RIGHT);
    GXPosition3f32(LEFT, MIDDLE, FAR_Z);
    GXColor4u8(0xFF, 0xFF, 0xFF, ALPHA);
    GXTexCoord2f32(RIGHT, RIGHT);
    GX_BATCH_END();
    CameraSetPass(PASS_CURRENT);
  }
}

static inline BattleSubState *battle_sub_state(void) {
  BattleSubProc *PROC = PROC_VIEW_OF(BattleSubProc, ProcFind(BattleSubScript));
  if (PROC == NULL) {
    return NULL;
  }
  return PROC->W.TABLE;
}

static inline void end_blend(BattleBlend *BLEND) {
  GNode **NODE = &BLEND->NODE;
  if (*NODE != NULL) {
    GActorBlendDelete(*NODE, NULL);
    *NODE = NULL;
  }
}

static inline BattleBlend *find_blend(BattleSubState *STATE, GNode *NODE) {
  s32 i;
  for (i = 0; i < BATTLE_BLENDS; i++) {
    if (STATE->BLENDS[i].NODE == NODE) return &STATE->BLENDS[i];
  }
  return NULL;
}

static inline void delete_blend(BattleSubState *STATE, GNode *NODE) {
  s32 i;
  for (i = 0; i < BATTLE_BLENDS; i++) {
    if (STATE->BLENDS[i].NODE == NODE) {
      end_blend(&STATE->BLENDS[i]);
      return;
    }
  }
}

// ends the blend of a model
void BattleBlendEnd(void *NODE) {
  BattleSubState *STATE = battle_sub_state();
  if (STATE != NULL) {
    delete_blend(STATE, NODE);
  }
}

// a tick of a blend, 0 when it is over
static inline u8 advance_blend(BattleBlend *BLEND) {
  Mtx MOVE;
  Vec SHIFT;
  f32 WEIGHT;

  BLEND->TICKS++;
  if (BLEND->TICKS >= BLEND->LENGTH) {
    BLEND->TICKS = BLEND->LENGTH;
    return 0;
  }
  SHIFT = lbl_802872F8.ORIGINS[0];
  WEIGHT = EaseOut(2, 0.0f, 1.0f, BLEND->LENGTH, BLEND->TICKS);
  SHIFT.x = -EaseStraight(BLEND->X, 0.0f, 1.0f, WEIGHT);
  SHIFT.z = -EaseStraight(BLEND->Z, 0.0f, 1.0f, WEIGHT);
  BLEND->NODE->WEIGHT = WEIGHT;
  PSMTXTrans(MOVE, SHIFT.x, SHIFT.y, SHIFT.z);
  PSMTXConcat(MOVE, BLEND->NODE->m10, BLEND->NODE->m10);
  return 1;
}

// goes on with the blend of a model, in every tick after its matrix is made
void BattleBlendUpdate(Rec801C998C *NODE) {
  BattleSubState *STATE;
  BattleBlend *BLEND;

  STATE = battle_sub_state();
  if (STATE != NULL) {
    BLEND = find_blend(STATE, NODE);
    if (BLEND != NULL) {
      if (!advance_blend(BLEND)) {
        delete_blend(STATE, NODE);
      }
    }
  }
}

Vec BattleBlendCreate(BattleBlend *BLEND, GNode *NODE, struct Anim8006387C *ANIMATION, s32 FRAMES, u8 CAMERA);

// starts a blend into ANIMATION. OFFSET is how far the actor has to move for that. 0 when it can't
s32 BattleBlendStart(GNode *NODE, struct Anim8006387C *ANIMATION, s32 FRAMES, Vec *OFFSET, s32 CAMERA) {
  BattleSubState *STATE;
  BattleBlend *BLEND;
  Vec SHIFT;

  if (FRAMES == 0) {
    return 0;
  }
  STATE = battle_sub_state();
  if (STATE == NULL) {
    return 0;
  }
  BLEND = find_blend(STATE, NODE);
  if (BLEND == NULL) {
    BLEND = find_blend(STATE, NULL);
    if (BLEND == NULL) {
      return 0;
    }
  }
  SHIFT = BattleBlendCreate(BLEND, NODE, ANIMATION, FRAMES, CAMERA);
  OFFSET->x = SHIFT.x;
  OFFSET->y = SHIFT.y;
  OFFSET->z = SHIFT.z;
  return 1;
}

static inline void set_level(BattleSubState *STATE, GXColor LEVEL) {
  STATE->LIGHT.FROM.r = STATE->LIGHT.TO.r;
  STATE->LIGHT.FROM.g = STATE->LIGHT.TO.g;
  STATE->LIGHT.FROM.b = STATE->LIGHT.TO.b;
  STATE->LIGHT.FROM.a = STATE->LIGHT.TO.a;
  STATE->LIGHT.TO.r = LEVEL.r;
  STATE->LIGHT.TO.g = LEVEL.g;
  STATE->LIGHT.TO.b = LEVEL.b;
  STATE->LIGHT.TO.a = LEVEL.a;
}

// changes the light of the scene to LEVEL. while another change is on its way only one with the same or a lower PRIORITY can
void BattleLightChange(GXColor LEVEL, s32 TICKS, Proc802B0BB8 *PARENT, s32 PRIORITY) {
  LightChangeProc *CHANGE;
  BattleSubProc *PROC;
  BattleSubState *STATE;
  GXColor NEW_LEVEL;

  CHANGE = (LightChangeProc *)ProcFind(LightChangeScript);
  if (CHANGE != NULL) {
    if (CHANGE->W.PRIORITY < PRIORITY) {
      return;
    }
    ProcGoto(PROC_OF(CHANGE), 0);
  } else {
    CHANGE = (LightChangeProc *)ProcStart(LightChangeScript, PARENT);
  }
  NEW_LEVEL = LEVEL;
  CHANGE->W.ELAPSED = 0;
  CHANGE->W.DURATION = TICKS;
  CHANGE->W.PRIORITY = PRIORITY;
  PROC = (BattleSubProc *)ProcFind(BattleSubScript);
  STATE = PROC == NULL ? NULL : PROC->W.TABLE;
  if (STATE != NULL) {
    set_level(STATE, NEW_LEVEL);
  }
}

static inline void remove_lit_actor(BattleSubState *STATE, void *ACTOR) {
  s32 i;
  for (i = 0; i < LIT_ACTORS; i++) {
    if (STATE->LIGHT.ACTORS[i] == ACTOR) {
      STATE->LIGHT.ACTORS[i] = NULL;
      ActorSetLight(ACTOR, 0, 1);
    }
  }
}

// an actor gets the light of the scene again
void BattleLightRemoveActor(void *ACTOR) {
  BattleSubState *STATE = battle_sub_state();
  if (STATE != NULL && ACTOR != NULL) {
    remove_lit_actor(STATE, ACTOR);
  }
}

static inline void add_lit_actor(BattleSubState *STATE, void *ACTOR) {
  s32 i;
  for (i = 0; i < LIT_ACTORS; i++) {
    if (STATE->LIGHT.ACTORS[i] == ACTOR) {
      return;
    }
  }
  for (i = 0; i < LIT_ACTORS; i++) {
    if (STATE->LIGHT.ACTORS[i] == NULL) {
      STATE->LIGHT.ACTORS[i] = ACTOR;
      ActorSetLight(ACTOR, 1, 1);
      return;
    }
  }
}
// an actor keeps the light of the map while the scene around it gets darker
void BattleLightAddActor(void *ACTOR) {
  BattleSubState *STATE = battle_sub_state();
  if (STATE != NULL && ACTOR != NULL) {
    add_lit_actor(STATE, ACTOR);
  }
}

void BattleLightTick(LightChangeProc *PROC);

void BattleLightUpdate(LightChangeProc *PROC) {
  BattleLightTick(PROC);
}

// the lights of the map: 0 is what the scene draws with and 1 the map's own, the same for 2 and 3
static inline void restore_light(BattleSubFog *LIGHT) {
  BattleSubFog **SOURCE;
  s32 i;
  Fog80067510 *MIST;
  LightCopy(LightGet(1), LightGet(0));
  LightCopy(LightGet(3), LightGet(2));
  for (i = 0; i < LIT_ACTORS; i++) {
    void *ACTOR = LIGHT->ACTORS[i];
    if (ACTOR != NULL) {
      ActorSetLight(ACTOR, 0, 1);
    }
  }
  // taking the parameter's address preserves its saved register
  SOURCE = &LIGHT;
  MIST = FogGet();
  MIST->COLOUR.r = (*SOURCE)->MIST.r;
  MIST->COLOUR.g = (*SOURCE)->MIST.g;
  MIST->COLOUR.b = (*SOURCE)->MIST.b;
}

// the light of the map comes back
void BattleLightRestore(void) {
  BattleSubState *STATE = battle_sub_state();
  BattleSubFog *LIGHT;
  if (STATE != NULL) {
    LIGHT = &STATE->LIGHT;
    restore_light(LIGHT);
  }
}

static inline void keep_light(BattleSubState *STATE) {
  BattleSubFog *LIGHT;
  Fog80067510 *MIST;
  u32 i;
  GXColor FROM;
  GXColor TO;

  LIGHT = &STATE->LIGHT;
  LightCopy(LightGet(0), LightGet(1));
  LightCopy(LightGet(2), LightGet(3));
  FROM = lbl_803797E0;
  LIGHT->FROM.r = FROM.r;
  LIGHT->FROM.g = FROM.g;
  LIGHT->FROM.b = FROM.b;
  LIGHT->FROM.a = FROM.a;
  TO = lbl_803797E4;
  LIGHT->TO.r = TO.r;
  LIGHT->TO.g = TO.g;
  LIGHT->TO.b = TO.b;
  LIGHT->TO.a = TO.a;
  MIST = FogGet();
  LIGHT->MIST.r = MIST->COLOUR.r;
  LIGHT->MIST.g = MIST->COLOUR.g;
  LIGHT->MIST.b = MIST->COLOUR.b;
  for (i = 0; i < LIT_ACTORS; i++) {
    LIGHT->ACTORS[i] = NULL;
  }
}

// keeps the light of the map, with which every change starts
void BattleLightBegin(void) {
  BattleSubState *STATE;

  STATE = battle_sub_state();
  if (STATE != NULL) {
    keep_light(STATE);
  }
}

static inline s32 at_level(s32 VALUE, s32 LEVEL) {
  s32 RESULT = VALUE * LEVEL / 128;
  if (RESULT > 0xFF) {
    RESULT = 0xFF;
  }
  return RESULT;
}

// a tick of a change: the two lights and the mist are the map's own at the level between the two. all three parts go by the red, which
// is the original's mistake, but every level is grey. the change stays until the light is back at 128
void BattleLightTick(LightChangeProc *PROC) {
  GXColor FROM;
  GXColor TO;
  GXColor MIST;
  BattleSubState *STATE;
  s32 RED;
  s32 GREEN;
  s32 BLUE;
  Light80067370 *MAP_LIGHT;
  Light80067370 *LIGHT;
  Light80067370 *SECOND;
  s32 VALUE;
  Fog80067510 *FOG;

  STATE = battle_sub_state();
  if (STATE == NULL) {
    ProcEnd(PROC_OF(PROC));
  }
  FROM = STATE->LIGHT.FROM;
  TO = STATE->LIGHT.TO;
  MIST = STATE->LIGHT.MIST;
  PROC->W.ELAPSED++;
  MAP_LIGHT = LightGet(1);
  LIGHT = LightGet(0);
  SECOND = LightGet(2);
  RED = EaseOut(2, FROM.r, TO.r, PROC->W.DURATION, PROC->W.ELAPSED);
  GREEN = EaseOut(2, FROM.r, TO.r, PROC->W.DURATION, PROC->W.ELAPSED);
  BLUE = EaseOut(2, FROM.r, TO.r, PROC->W.DURATION, PROC->W.ELAPSED);
  VALUE = at_level(MAP_LIGHT->DIFFUSE.r, RED);
  LIGHT->DIFFUSE.r = VALUE;
  SECOND->DIFFUSE.r = VALUE;
  VALUE = at_level(MAP_LIGHT->DIFFUSE.g, GREEN);
  LIGHT->DIFFUSE.g = VALUE;
  SECOND->DIFFUSE.g = VALUE;
  VALUE = at_level(MAP_LIGHT->DIFFUSE.b, BLUE);
  LIGHT->DIFFUSE.b = VALUE;
  SECOND->DIFFUSE.b = VALUE;
  VALUE = at_level(MAP_LIGHT->AMBIENT.r, RED);
  LIGHT->AMBIENT.r = VALUE;
  SECOND->AMBIENT.r = VALUE;
  VALUE = at_level(MAP_LIGHT->AMBIENT.g, GREEN);
  LIGHT->AMBIENT.g = VALUE;
  SECOND->AMBIENT.g = VALUE;
  VALUE = at_level(MAP_LIGHT->AMBIENT.b, BLUE);
  LIGHT->AMBIENT.b = VALUE;
  SECOND->AMBIENT.b = VALUE;
  FOG = FogGet();
  FOG->COLOUR.r = at_level(MIST.r, RED);
  FOG->COLOUR.g = at_level(MIST.g, GREEN);
  FOG->COLOUR.b = at_level(MIST.b, BLUE);
  if (PROC->W.ELAPSED >= PROC->W.DURATION) {
    PROC->W.DURATION = 0;
    if (RED == 128 && GREEN == 128 && BLUE == 128) {
      ProcEnd(PROC_OF(PROC));
    } else {
      ProcWake(PROC_OF(PROC));
    }
  }
}

// the background is cleared in the colour of the mist
void BattleClearColorSet(void) {
  Fog80067510 *MIST;
  GXColor COLOR;

  MIST = FogGet();
  if (MIST != NULL && MIST->KIND != 0) {
    COLOR = lbl_8037AA10;
    COLOR.r = MIST->COLOUR.r;
    COLOR.g = MIST->COLOUR.g;
    COLOR.b = MIST->COLOUR.b;
    GXSetCopyClear(COLOR, 0xFFFFFF);
  }
}

// darkens the picture where its alpha says so
void BattleDrawShadows(void) {
  CameraSetFlat(0);
  GfxDarkenByAlpha(0, 0, PORT_SCREEN_W(0x260), 0x1C0);
  CameraRestore(0);
}

// draws the outlines of what is opaque
void BattleDrawOutlines(sptr OUTLINES) {
  s32 STRENGTH;

  STRENGTH = (s32)lbl_803797E8;
  CameraSetFlat(0);
  if (DebugFlagIsSet(0x80) == 0U) {
    GfxCopyAlpha(0, 0, PORT_SCREEN_W(0x260), 0x1C0, (void *)OUTLINES);
    GfxDrawAlphaOutline(0, 0, PORT_SCREEN_W(0x260), 0x1C0, 1, (sptr)&STRENGTH, (void *)OUTLINES, 0.0f);
  }
  GfxFillAlpha(0, 0, PORT_SCREEN_W(0x260), 0x1C0, 0);
  CameraRestore(0);
}

// queues the three for a picture of the scene
void BattleQueueScreenPasses(void) {
  BattleSubState *STATE = battle_sub_state();
  if (STATE != NULL) {
    CameraAddDrawAt(PASS_FIRST, 0, BattleClearColorSet, 0);
    CameraAddDrawAt(PASS_CUTOUT, 4, BattleDrawOutlines, (sptr)STATE->OUTLINES);
    CameraAddDrawAt(PASS_TRANSLUCENT, 0, BattleDrawShadows, 0);
  }
}

void BattleSubClose(void *UNUSED) {
  ProcEndScript(BattleSubScript);
}

void BattleSubOpen(void) {
  ProcStart(BattleSubScript, (Proc802B0BB8 *)4U);
}

void MuEffectsEnd(void);

static inline void delete_state(BattleSubProc *PROC) {
  BattleSubState *STATE;
  s32 i;

  STATE = PROC->W.TABLE;
  if (STATE != NULL) {
    ArenaFree(STATE->OUTLINES);
    STATE->OUTLINES = NULL;
    STATE->OUTLINES = NULL;
    for (i = 0; i < BATTLE_BLENDS; i++) {
      end_blend(&STATE->BLENDS[i]);
    }
    __dl__FPv(STATE);
  }
  PROC->W.TABLE = NULL;
}

// the end of the scene, also for its splashes, prints and trails
void BattleSubEnd(BattleSubProc *PROC) {
#ifdef __MWERKS__
  // the scripts are found from the first of the four
  ProcWord *SCRIPTS = (*(ProcWord (*)[])&BattleSubScript);

  ProcEndScript(SCRIPTS + 21);
  ProcEndScript(SCRIPTS + 31);
  TrajectEndAll();
  ProcEndScript(SCRIPTS + 9);
  MuEffectsEnd();
#else
  ProcEndScript(FootprintsScript);
  ProcEndScript(SplashScript);
  TrajectEndAll();
  ProcEndScript(LightChangeScript);
  MuEffectsEnd();
#endif
  delete_state(PROC);
}

void BattleSubBegin(BattleSubProc *PROC) {
  BattleSubState *STATE;
  u32 i;

  STATE = (BattleSubState *)__nw__FUl(sizeof(BattleSubState));
  if (STATE != NULL) {
#ifndef __MWERKS__
    memset(STATE, 0, sizeof(*STATE));
#endif
    for (i = 0; i < BATTLE_BLENDS; ++i) {
      STATE->BLENDS[i].NODE = NULL;
    }
    STATE->OUTLINES = ArenaAllocForFile(GXGetTexBufferSize(PORT_SCREEN_W(0x260), 0x1C0, 0x27, 0, 0), "", 0);
  }
  PROC->W.TABLE = STATE;
  MuEffectsEnd();
}

// blends a model into ANIMATION, which starts from where the model is. gives back how far the model has to move for that
Vec BattleBlendCreate(BattleBlend *BLEND, GNode *NODE, Anim8006387C *ANIMATION, s32 FRAMES, u8 CAMERA) {
  Vec MOVE;
  Vec LEFT;
  Vec BEFORE;
  Vec NOW;
  Vec AFTER;
  s32 ROOT;
  s32 CAMERA_JOINT;
  s32 COUNT;
  f32 WEIGHT;
  GInfo *SKELETON;

  BLEND->NODE = NODE;
  BLEND->LENGTH = FRAMES;
  BLEND->TICKS = 0;
  MOVE = lbl_802872E0;
  LEFT = lbl_802872EC;
  ROOT = ActorFindJoint((u8 *)NODE, (sptr)"root");
  CAMERA_JOINT = ActorFindJoint((u8 *)NODE, (sptr)"cam");
  if (ROOT != -1) {
    COUNT = ActorCountAnimations((u8 *)NODE);
    if (COUNT == 4) {
      // too many motions at once, the oldest go
      GActorBlendDelete(NODE, NULL);
      ActorUpdateMatrices(NODE);
      ActorGetJointPosition(NODE, ROOT, &NOW);
      BEFORE.x = NOW.x;
      BEFORE.y = NOW.y;
      BEFORE.z = NOW.z;
    } else if (COUNT > 1) {
      // where the motion before would be without the blend that isn't over yet
      ActorGetJointPosition(NODE, ROOT, &NOW);
      WEIGHT = NODE->WEIGHT;
      NODE->WEIGHT = 1.0f;
      ActorUpdateMatrices(NODE);
      NODE->WEIGHT = WEIGHT;
      ActorGetJointPosition(NODE, ROOT, &BEFORE);
    } else {
      ActorGetJointPosition(NODE, ROOT, &NOW);
      BEFORE.x = NOW.x;
      BEFORE.y = NOW.y;
      BEFORE.z = NOW.z;
    }
    if (CAMERA_JOINT != -1) {
      SKELETON = ActorGetSkeleton(NODE);
      if (CAMERA) {
        PORT_PTR(SkeletonJoint, SKELETON->JOINTS)[CAMERA_JOINT].FLAGS |= JOINT_NOT_BLENDED;
      } else {
        PORT_PTR(SkeletonJoint, SKELETON->JOINTS)[CAMERA_JOINT].FLAGS &= ~JOINT_NOT_BLENDED;
      }
    }
    GActorBlendCreate(NODE, ANIMATION, 0);
    ActorSetFrame(NODE, 0.0f);
    NODE->WEIGHT = 1.0f;
    ActorUpdateMatrices(NODE);
    NODE->WEIGHT = 0.0f;
    ActorGetJointPosition(NODE, ROOT, &AFTER);
    PSVECSubtract(&BEFORE, &AFTER, &MOVE);
    PSVECSubtract(&NOW, &AFTER, &LEFT);
    LEFT.y = 0.0f;
    MOVE.y = 0.0f;
    BLEND->X = LEFT.x;
    BLEND->Y = LEFT.y;
    BLEND->Z = LEFT.z;
  }
  return MOVE;
}

// names nothing in this file reads
#ifdef PORT_AURORA
const char *const lbl_80287270[28] = {
  "-", "C", "B", "A", "\202\310\202\265", "\203v\203\214\203C\203\204\201[", "\202b\202o",
  "Terminate", "Skip", "Opened", "Mine", "Fragile", "Unused", "Torch",
  "Shooter", "Unused2", "Pit", "Rock", "Tmp", "DoorOpened", "RoofOpened",
  "TBoxOpened", "VillageVisited", "VillageDestroyed", "FalledPit", "FalledRock", "Animated", "Hide"
};
#else
PORT_SECTION(".rodata") u32 lbl_80287270[28] = {
  (u32)"-", (u32)"C", (u32)"B", (u32)"A", (u32)"\202\310\202\265", (u32)"\203v\203\214\203C\203\204\201[", (u32)"\202b\202o",
  (u32)"Terminate", (u32)"Skip", (u32)"Opened", (u32)"Mine", (u32)"Fragile", (u32)"Unused", (u32)"Torch",
  (u32)"Shooter", (u32)"Unused2", (u32)"Pit", (u32)"Rock", (u32)"Tmp", (u32)"DoorOpened", (u32)"RoofOpened",
  (u32)"TBoxOpened", (u32)"VillageVisited", (u32)"VillageDestroyed", (u32)"FalledPit", (u32)"FalledRock", (u32)"Animated", (u32)"Hide"
};
#endif
PORT_SECTION(".rodata") Vec lbl_802872E0 = {0.0f, 0.0f, 0.0f};
PORT_SECTION(".rodata") Vec lbl_802872EC = {0.0f, 0.0f, 0.0f};
PORT_SECTION(".rodata") const FootEffectData lbl_802872F8 = {
  {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}},
  {"lfoot", "rfoot", "lfoot2", "rfoot2", "tail", "lfoot", "rfoot", "lfoot2", "rfoot2"},
  {{0.0f, 0.0f, 1.0f}, {0.0f, 0.0f, 1.0f}},
};

PORT_SECTION(".data") ProcWord BattleSubScript[9] = {
  0x00001008,
  0x00002003, (ProcWord)"E_BattleSubProc",
  0x0000200F, (ProcWord)&BattleSubBegin,
  0x00002004, (ProcWord)&BattleSubEnd,
  0x0000100B,
  0x00000000
};

PORT_SECTION(".data") ProcWord LightChangeScript[12] = {
  0x00002003, (ProcWord)"E_LightChangeProc",
  0x0000200F, (ProcWord)&BattleLightBegin,
  0x00002004, (ProcWord)&BattleLightRestore,
  0x0000100A,
  0x00001001,
  0x0000201A, (ProcWord)&BattleLightUpdate,
  0x0000100B,
  0x00000000
};

PORT_SECTION(".data") ProcWord FootprintsScript[10] = {
  0x00002003, (ProcWord)"E_FootProc",
  0x0000100A,
  0x0000200F, (ProcWord)&FootprintsBegin,
  0x00002004, (ProcWord)&FootprintsClose,
  0x0000201A, (ProcWord)&FootprintsUpdate,
  0x00000000
};

PORT_SECTION(".data") ProcWord SplashScript[11] = {
  0x00002003, (ProcWord)"E_SplashProc",
  0x0000100A,
  0x0000200F, (ProcWord)&SplashBegin,
  0x00002004, (ProcWord)&SplashClose,
  0x0000201A, (ProcWord)&SplashUpdate,
  0x00000000,
  0x00000000
};
