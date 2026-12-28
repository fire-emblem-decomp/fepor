#include "m2c/m2c_prelude.h"
#include "game/port_float.h"
#include "game/proto/map_functions_apart.h"
#include "game/map/map_camera_lock.h"
#include "game/map/map_look.h"
#include "game/system/proc_record.h"
#ifndef __MWERKS__
#include "game/gfx/camera_record.h"
#include "game/map/map_camera_pointer.h"
#endif
#include "game/map/map_record.h"
#include "game/map/map_weather_work.h"
#include "game/map/event_camera_work.h"
PORT_C_BEGIN
void EventCameraShowTime(EventCameraProc *PROC, f32 TIME);
void EventCameraTakeOver(EventCameraProc *PROC, u8 EASING);
void EventCameraHandBack(EventCameraProc *PROC);
void EventCameraSortKeys(EventCameraProc *PROC);
PORT_C_END
#include "game/proto/proc.h"
#include "game/proto/Prim2D.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/GCamera.h"
#include "game/proto/arena.h"
#include "game/proto/sound_manager.h"
#include "game/system/sound_thread_flag.h"
#include "game/map/map_grids.h"
#include "game/map/game_state.h"
#include "game/system/pad_record.h"
#include "game/system/game_flags.h"
#include "game/port_wide.h"
#include "game/port_fast_waits.h"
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
  P[7] = "E_EC";
  P[8] = "E_ScreenShot";
  P[9] = "E_MovieRec";
  P[10] = "c:\134rec\134m%05d.bmp";
  P[11] = "wb";
  P[12] = "";
  P[13] = "C:\134GCN_FE8_%04d%02d%02d_%02d%02d%02d.bmp";
  P[14] = "FIO\203T\201[\203o\202\306\202\314\222\312\220M\202\311\216\270\224s\202\265\202\334\202\265\202\275";
  P[15] = "\203z\203X\203g\202\306\203^\201[\203Q\203b\203g\202\314\220\332\221\261\202\360\212m\224F\202\265\202\304\202\255\202\276\202\263\202\242";
  P[16] = "FIO\203T\201[\203o\202\252\203z\203X\203g\217\343\202\305\223\256\215\354\202\265\202\304\202\242\202\351\202\251";
  P[17] = "\212m\224F\202\265\202\304\202\255\202\276\202\263\202\242";
  P[18] = "\203X\203N\203\212\201[\203\223\203V\203\207\203b\203g\202\360\225\333\221\266\202\265\202\334\202\265\202\275";
  P[19] = "\203X\203N\203\212\201[\203\223\203V\203\207\203b\203g\202\360\203z\203X\203g\202\326\223]\221\227\202\265\202\304\202\242\202\334\202\267";
  P[20] = "\202\265\202\316\202\347\202\255\202\250\221\322\202\277\202\255\202\276\202\263\202\242";
  P[21] = "\203t\203@\203C\203\213\223]\221\227\222\206...";
  P[22] = "\203z\203X\203g\202\306\202\314\220\332\221\261\202\360\212m\227\247\202\265\202\304\202\242\202\334\202\267";
  P[23] = "SFX_SYS_CAMERA_ROTATE1";
  P[24] = " \203C\203x\203\223\203g\203J\203\201\203\211";
  P[25] = " \226{\223\372\202\314\203J\203\201\203\211";
  P[26] = "\203f\203o\203b\203O\203J\203\201\203\211";
  P[27] = " \203Q\201[\203\200\203J\203\201\203\211";
}
extern ProcWord lbl_8028E0C8[];
extern u32 lbl_80271040[];
extern u32 lbl_80271090[];
extern u32 lbl_8027109C[];
static void tu_pool_lbl_802710A8(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\202\310\202\265";
  P[5] = "\203v\203\214\203C\203\204\201[";
  P[6] = "\202b\202o";
}

#pragma push
#pragma force_active on
PORT_SECTION(".rodata") u32 lbl_80271040[12] = {0xBF800000, 0xBF800000, 0x00000000, 0x3F800000, 0xBF800000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0xBF800000, 0x3F800000, 0x00000000};
#pragma pop

/* tu file v0__9V8028E10CFv */
/* tu file v0__9V8028E124Fv */
/* tu file v0__9V8028E13CFv */
/* tu file v0__9V8028E154Fv */
/* tu file v1__9V8028E10CFv */
/* tu file v1__9V8028E124Fv */
/* tu file v1__9V8028E13CFv */
/* tu file v1__9V8028E154Fv */
/* tu file v2__9V8028E10CFlf */
/* tu file v2__9V8028E124Flf */
/* tu file v2__9V8028E13CFlf */
/* tu file v2__9V8028E154Flf */
/* tu file v3__9V8028E10CFv */
#pragma push
// tu gap rodata
// class bodies define the methods the vtables name, which mwcc emits after the static initialiser
// tu hoist fns: v0__9V8028E10CFv v1__9V8028E10CFv v2__9V8028E10CFlf v3__9V8028E10CFv v0__9V8028E124Fv v1__9V8028E124Fv v2__9V8028E124Flf v0__9V8028E13CFv v1__9V8028E13CFv v2__9V8028E13CFlf v0__9V8028E154Fv v1__9V8028E154Fv v2__9V8028E154Flf
#pragma cplusplus on

// .sdata2 is seeded in address order. pad functions make the literal entries and the three
// objects between them are the ones the methods read without the compiler seeing their value
void tu_pool_a(f32 *P, f64 *Q) {
  P[0] = 0.0f;
}
extern const u32 lbl_80376F9C = 0x3F800000;
void tu_pool_b(f32 *P, f64 *Q) {
  P[0] = 20.0f;
  P[1] = 16.666666f;
  Q[0] = 4503601774854144.0;
  P[2] = -1000.0f;
}
extern const u32 lbl_80376FB4 = 0x3F000000;
void tu_pool_c(f32 *P, f64 *Q) {
  P[0] = 3.0f;
  P[1] = 0.100000001f;
  P[2] = 10.0f;
  P[3] = 2.0f;
  P[4] = 16.0f;
  P[5] = 14.0f;
  P[6] = -1.0f;
  P[7] = 0.0174532924f;
  P[8] = 40.0f;
  P[9] = 7.0f;
  P[10] = 0.125f;
  P[11] = 13.0f;
  P[12] = 23.0f;
  P[13] = 6.0f;
  P[14] = 11.0f;
  P[15] = 1000.0f;
  P[16] = 17.0f;
  P[17] = 48.0f;
  P[18] = 50.0f;
  P[19] = -45.0f;
  P[20] = 45.0f;
  P[21] = -5.0f;
  P[22] = 5.0f;
  P[23] = 0.899999976f;
  P[24] = 10000.0f;
}
extern const u32 lbl_8037701C = 0x3D000000;
void tu_pool_e(f32 *P, f64 *Q) {
  P[0] = 80.0f;
  Q[0] = 4503599627370496.0;
  P[1] = -22.5f;
  P[2] = 22.5f;
  P[3] = 255.0f;
  P[4] = 1.70000005f;
}

#include "game/map/map_camera_record.h"
#include "game/proto/map_camera.h"

static inline void reset_render_offsets(V8028E0F4 *CAMERA) {
  CAMERA->PROJECTED_MIN.x = -1000.0f;
  CAMERA->PROJECTED_MAX.x = -1000.0f;
  CAMERA->OFFSET.x = 0.0f;
  CAMERA->OFFSET.y = 0.0f;
  CAMERA->OFFSET.z = 0.0f;
  CAMERA->PULL.x = 0.0f;
  CAMERA->PULL.y = 0.0f;
  CAMERA->PULL.z = 0.0f;
  CAMERA->UNUSED = 0;
  CAMERA->WEIGHT = (*(const f32 *)&lbl_80376F9C);
}

// one-argument view of virtual slot 2, as the callers in the original pass no float
struct ZoomSlot {
  u8 PAD0[0x74];
  virtual void s0();
  virtual void s1();
  virtual f32 distance(s32 ZOOM);
};

// the game camera
struct V8028E154 : V8028E0F4 {
  virtual char *v0() { return " \203Q\201[\203\200\203J\203\201\203\211"; }
  virtual void v1();
  virtual f32 v2(s32 ZOOM, f32 UNUSED) {
    f32 DISTANCES[4] = { 14.0f, 22.0f, 30.0f, 22.0f };
    return DISTANCES[ZOOM];
  }
};
// the debug camera
struct V8028E13C : V8028E0F4 {
  virtual char *v0() { return "\203f\203o\203b\203O\203J\203\201\203\211"; }
  virtual f32 v2(s32 ZOOM, f32 UNUSED) { return (17.0f); }
  virtual void v1();
};
// the "camera of the day", which nothing selects
struct V8028E124 : V8028E0F4 {
  virtual char *v0() { return " \226{\223\372\202\314\203J\203\201\203\211"; }
  virtual void v1();
  virtual f32 v2(s32 ZOOM, f32 UNUSED) {
    f32 DISTANCES[4] = { 17.0f, 28.0f, 17.0f, 28.0f };
    return DISTANCES[ZOOM];
  }
  s32 EXTRA;
};
// the event camera, its keys move it and it follows at once
struct V8028E10C : V8028E0F4 {
  virtual char *v0() { return " \203C\203x\203\223\203g\203J\203\201\203\211"; }
  virtual void v1() {}
  virtual void v3() {
    DISTANCE = TARGET_DISTANCE;
    YAW = TARGET_YAW;
    PITCH = TARGET_PITCH;
  }
  virtual f32 v2(s32 ZOOM, f32 UNUSED) { return (17.0f); }
  s32 EXTRA;
};

#pragma push
#pragma opt_propagation off
// L goes through the distances, the c stick turns the camera by 45 degrees to either side and tilts it, and the right
// trigger fades the 2d layer out
inline void V8028E154::v1() {
  s32 PRESSED;
  s32 TURN;

  if (PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held) & PAD_KEY_L) {
    ZOOM = (ZOOM + 1) & 3;
#ifdef __MWERKS__
    TARGET_DISTANCE = ((ZoomSlot *)this)->distance(ZOOM);
#else
    TARGET_DISTANCE = v2(ZOOM, 0.0f);
#endif
  }
  PRESSED = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
  TURN = PRESSED;
  // left and right are swapped
  if (lbl_8033A708.OPT.F.CAMERA_LEFT_RIGHT_SWAPPED) {
    if (PRESSED & PAD_C_LEFT) {
      TURN = PRESSED & ~PAD_C_LEFT;
      TURN |= PAD_C_RIGHT;
    } else if (PRESSED & PAD_C_RIGHT) {
      TURN = PRESSED & ~PAD_C_RIGHT;
      TURN |= PAD_C_LEFT;
    }
  }
  if (TURN & PAD_C_LEFT) {
    if (TARGET_YAW < (45.0f)) {
      TARGET_YAW += (45.0f);
      SFXPlay("SFX_SYS_CAMERA_ROTATE1", 0x64);
    }
  }
  if (TURN & PAD_C_RIGHT) {
    if (TARGET_YAW > (-45.0f)) {
      TARGET_YAW = TARGET_YAW - (45.0f);
      SFXPlay("SFX_SYS_CAMERA_ROTATE1", 0x64);
    }
  }
  {
    f32 YAW_NOW = TARGET_YAW;
    if (YAW_NOW > (45.0f)) {
      TARGET_YAW = (45.0f);
    }
  }
  {
    f32 YAW_NOW = TARGET_YAW;
    if (YAW_NOW < (-45.0f)) {
      TARGET_YAW = (-45.0f);
    }
  }
  if ((-22.5f) < TARGET_YAW && TARGET_YAW < (22.5f)) {
    TARGET_YAW = (0.0f);
  }
  // up and down are swapped
  if (lbl_8033A708.OPT.F.CAMERA_UP_DOWN_SWAPPED) {
    TARGET_PITCH = PORT_FMADDS((f32)PLAYER_PAD->status->substickY, (*(const f32 *)&lbl_8037701C), TARGET_PITCH);
  } else {
    TARGET_PITCH = PORT_FNMSUBS((f32)PLAYER_PAD->status->substickY, (*(const f32 *)&lbl_8037701C), TARGET_PITCH);
  }
  // past 0 or 50 degrees it springs back by half each tick
  if (TARGET_PITCH < (0.0f)) {
    TARGET_PITCH = TARGET_PITCH * (*(const f32 *)&lbl_80376FB4);
  }
  {
    f32 TILT = TARGET_PITCH;
    if (TILT > (50.0f)) {
      f32 SUM = (50.0f) + TILT;
      TARGET_PITCH = SUM * (*(const f32 *)&lbl_80376FB4);
    }
  }
  Gfx2DSetFade((255.0f) - (1.70000005f) * (f32)PLAYER_PAD->status->triggerRight);
}
#pragma pop

#pragma push
#pragma opt_common_subs off
// the c stick turns it freely and the triggers move it closer and away, with B up and down. B and Y put the height back
inline void V8028E13C::v1() {
  if (PLAYER_PAD->held & PAD_KEY_B) {
    OFFSET.z += PLAYER_PAD->status->triggerRight / (1000.0f);
    OFFSET.z += -PLAYER_PAD->status->triggerLeft / (1000.0f);
    {
      u32 HELD = PLAYER_PAD->held;
      if (HELD & (PLAYER_PAD->prev ^ HELD) & PAD_KEY_Y) {
        OFFSET.z = (0.0f);
      }
    }
  } else {
    f32 FACTOR = (*(const f32 *)&lbl_80376F9C);
    FACTOR -= PLAYER_PAD->status->triggerRight / (10000.0f);
    FACTOR += PLAYER_PAD->status->triggerLeft / (10000.0f);
    DISTANCE *= FACTOR;
  }
  PITCH = PORT_FNMSUBS(PLAYER_PAD->status->substickY, (*(const f32 *)&lbl_8037701C), PITCH);
  if (PITCH < (0.0f)) {
    PITCH *= (*(const f32 *)&lbl_80376FB4);
  }
  {
    f32 TILT = PITCH;
    if (TILT > (80.0f)) {
      TILT = (80.0f) + TILT;
      PITCH = TILT * (*(const f32 *)&lbl_80376FB4);
    }
  }
  YAW = PORT_FNMSUBS(PLAYER_PAD->status->substickX, (*(const f32 *)&lbl_8037701C), YAW);
  TARGET_DISTANCE = DISTANCE;
  TARGET_PITCH = PITCH;
  TARGET_YAW = YAW;
  UNUSED = 0xFF;
}
#pragma pop

// L goes through the distances, the c stick turns it up to 45 degrees and tilts it. close to straight it snaps back
inline void V8028E124::v1() {
  if (PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held) & PAD_KEY_L) {
    ZOOM = (ZOOM + 1) & 3;
#ifdef __MWERKS__
    TARGET_DISTANCE = ((ZoomSlot *)this)->distance(ZOOM);
#else
    TARGET_DISTANCE = v2(ZOOM, 0.0f);
#endif
  }
  TARGET_PITCH -= PLAYER_PAD->status->substickY / (48.0f);
  if (TARGET_PITCH < (0.0f)) {
    TARGET_PITCH *= (*(const f32 *)&lbl_80376FB4);
  }
  if (TARGET_PITCH > 5e+01f) {
    TARGET_PITCH = (5e+01f + TARGET_PITCH) * (*(const f32 *)&lbl_80376FB4);
  }
  TARGET_YAW -= PLAYER_PAD->status->substickX / (48.0f);
  if (TARGET_YAW < (-45.0f)) {
    TARGET_YAW = (TARGET_YAW - 45.0f) * (*(const f32 *)&lbl_80376FB4);
  }
  if (TARGET_YAW > 45.0f) {
    TARGET_YAW = (45.0f + TARGET_YAW) * (*(const f32 *)&lbl_80376FB4);
  }
  if (PLAYER_PAD->status->substickX == 0 && TARGET_YAW >= (-5.0f) && TARGET_YAW <= (5.0f)) {
    TARGET_YAW *= (0.899999976f);
  }
}

#ifdef __MWERKS__
extern "C" {
V8028E154 lbl_802D47A8;
V8028E13C lbl_802D4820;
V8028E124 lbl_802D4898;
V8028E10C lbl_802D4914;
}
#else
template<typename T>
static T &boot_camera() {
  static T CAMERA;
  return CAMERA;
}

#define lbl_802D47A8 (boot_camera<V8028E154>())
#define lbl_802D4820 (boot_camera<V8028E13C>())
#define lbl_802D4898 (boot_camera<V8028E124>())
#define lbl_802D4914 (boot_camera<V8028E10C>())

extern "C" void __sinit_map_camera_c(void) {
  boot_camera<V8028E154>();
  boot_camera<V8028E13C>();
  boot_camera<V8028E124>();
  boot_camera<V8028E10C>();
}
#endif
#include "game/map/map_camera_pointer.h"
#pragma pop

/* tu file EventCameraMoves */
#pragma push
#pragma force_active on
// whether the event camera still moves
u8 EventCameraMoves(void) {
  EventCameraProc *PROC = (EventCameraProc *)ProcFind(lbl_8028E0C8);
  if (PROC != NULL && PROC->W.FINISHED == 0) {
    return 1;
  }
  return 0;
}
#pragma pop

/* tu file EventCameraDelete */
#pragma push
#pragma force_active on
// script call DeleteEventCamera
void EventCameraDelete(void) {
  ProcEndScript(lbl_8028E0C8);
}
#pragma pop

/* tu file EventCameraStart */
#pragma push
#pragma force_active on
// script call StartEventCamera
void EventCameraStart(s32 EASING) {
  void *PROC = ProcFind(lbl_8028E0C8);
  if (PROC) {
    EventCameraTakeOver((EventCameraProc *)PROC, (u8)EASING);
  }
}
#pragma pop

/* tu file EventCameraCreate */
#pragma push
#pragma force_active on
// script call CreateEventCamera. there is room for 256 keys
void EventCameraCreate(Proc802B0BB8 *PARENT) {
  EventCameraProc *PROC;

  PROC = (EventCameraProc *)ProcStart(lbl_8028E0C8, PARENT);
  PROC->W.KEYS = (CameraKey *)ArenaAlloc(0x1400, "", 0);
  PROC->W.KEY_COUNT = 0;
  PROC->W.FINISHED = 0;
}
#pragma pop

/* tu file EventCameraAddKey */
#pragma push
#include "game/vec3.h"
#ifdef __MWERKS__
// the keys with a type that has a sign
typedef struct { s8 TYPE; s32 TIME; Vec POSITION; } AddedKey;
typedef struct {
  u8 PAD[PORT_OFFSET(EventCameraProc, W.KEYS)];
  AddedKey *KEYS;
  u8 COUNT;
} CameraKeyInputProc;
#endif
#include "game/gfx/display_flags.h"

static inline u8 runs_at_50_hz(void) {
  u8 RUNS = 0;
  if ((lbl_80376554 & 0x60000) != 0 && (lbl_80376554 & 0x40000) == 0) RUNS = 1;
  return RUNS;
}
static inline void set_point(Vec *DEST, Vec *SOURCE) { DEST->x = SOURCE->x; DEST->y = SOURCE->y; DEST->z = SOURCE->z; }

#pragma force_active on
// adds a key to the event camera, script calls SetEventCameraAt and SetEventCameraRot. the time is in milliseconds
#ifdef __MWERKS__
void EventCameraAddKey(s8 TYPE, s32 TIME, f32 X, f32 Y, f32 Z) {
  CameraKeyInputProc *PROC;
  Vec POSITION;
  Vec POINT;
  f32 TICK;

  PROC = (CameraKeyInputProc *)ProcFind(lbl_8028E0C8);
  if (PROC != NULL) {
    POINT = (*(Vec (*))&(*(Vec (*))&lbl_8027109C));
    POINT.x = X;
    POINT.y = Y;
    POINT.z = Z;
    POSITION = POINT;
    if (runs_at_50_hz()) TICK = (20.0f);
    else TICK = (16.666666f);
    PROC->KEYS[PROC->COUNT].TYPE = TYPE;
    PROC->KEYS[PROC->COUNT].TIME = TIME / TICK;
    set_point(&PROC->KEYS[PROC->COUNT].POSITION, &POSITION);
    PROC->COUNT++;
  }
}
#else
void EventCameraAddKey(s8 TYPE, s32 TIME, f32 X, f32 Y, f32 Z) {
  EventCameraProc *PROC;
  Vec POSITION;
  Vec POINT;
  f32 TICK;

  PROC = (EventCameraProc *)ProcFind(lbl_8028E0C8);
  if (PROC != NULL) {
    POINT = (*(Vec (*))&(*(Vec (*))&lbl_8027109C));
    POINT.x = X;
    POINT.y = Y;
    POINT.z = Z;
    POSITION = POINT;
    if (runs_at_50_hz()) TICK = (20.0f);
    else TICK = (16.666666f);
    PROC->W.KEYS[PROC->W.KEY_COUNT].TYPE = TYPE;
    PROC->W.KEYS[PROC->W.KEY_COUNT].TIME = TIME / TICK;
    set_point(&PROC->W.KEYS[PROC->W.KEY_COUNT].POSITION.VECTOR, &POSITION);
    PROC->W.KEY_COUNT++;
  }
}
#endif
#pragma pop

/* tu file EventCameraUpdate */
#pragma push
#pragma force_active on
// a tick of the event camera. a skipped event goes to its end at once
void EventCameraUpdate(EventCameraProc *PROC) {
  f32 TIME;
  s32 ELAPSED;
  s32 HALF;
  s32 DURATION;

  PROC->W.ELAPSED = PROC->W.ELAPSED + 1;
  PORT_EVENT_CAMERA_AHEAD(PROC->W.ELAPSED);
  if (lbl_803753B0 & 1) {
    PROC->W.ELAPSED = PROC->W.DURATION;
  }
  if (PROC->W.ELAPSED >= PROC->W.DURATION) {
    PROC->W.ELAPSED = PROC->W.DURATION;
    ProcWake(PROC_OF(PROC));
    PROC->W.FINISHED = 1;
  }
  TIME = (0.0f);
  switch (PROC->W.EASING) {
  case 0:
    TIME = EaseStraight(TIME, (f32) PROC->W.DURATION, (f32) PROC->W.DURATION, (f32) PROC->W.ELAPSED);
    break;
  case 1:
    TIME = EaseIn(2, TIME, (f32) PROC->W.DURATION, (f32) PROC->W.DURATION, (f32) PROC->W.ELAPSED);
    break;
  case 2:
    TIME = EaseOut(2, TIME, (f32) PROC->W.DURATION, (f32) PROC->W.DURATION, (f32) PROC->W.ELAPSED);
    break;
  case 3:
    DURATION = PROC->W.DURATION;
    ELAPSED = PROC->W.ELAPSED;
    HALF = DURATION / 2;
    if (ELAPSED < HALF) {
      TIME = EaseIn(2, TIME, (f32) HALF, (f32) HALF, (f32) ELAPSED);
    } else {
      TIME = EaseOut(2, (f32) HALF, (f32) DURATION, (f32) HALF, (f32) (ELAPSED - HALF));
    }
    break;
  }
  EventCameraShowTime(PROC, TIME);
}
#pragma pop

/* tu file EventCameraKill */
#pragma push
#pragma force_active on
// the event camera is taken away
void EventCameraKill(void *PROC) {
    EventCameraHandBack((EventCameraProc *)PROC);
}
#pragma pop

/* tu file EventCameraShowTime */
#pragma push
#pragma use_lmw_stmw on

static inline u8 has_keys(u8 COUNT) { return COUNT != 0; }

static inline void copy_point(Vec *DEST, Vec SOURCE) {
  DEST->x = SOURCE.x;
  DEST->y = SOURCE.y;
  DEST->z = SOURCE.z;
}

// where a track is at a time, on a spline through its keys
static inline Vec track_at(CameraKey **TRACK, int COUNT, f32 TIME) {
  // set like the two below it, nothing reads it
  Vec ORIGIN;
  Vec POINT;
  Vec NOTHING;
  CameraKey *KEY;
  CameraKey *BEFORE;
  CameraKey *AFTER;
  s32 i;
  f32 LENGTH;
  f32 SHARE;
  f32 PASSED;

  ORIGIN = (*(const Vec (*))&(*(const Vec (*))&lbl_80271090));
  NOTHING = (*(const Vec (*))&(*(const Vec (*))&lbl_80271090));
  POINT = (*(const Vec (*))&(*(const Vec (*))&lbl_80271090));
  if (COUNT == 0) {
    return NOTHING;
  }
  KEY = *TRACK;
  for (i = 0; i < COUNT; i++, KEY++) {
    if ((f32)KEY->TIME >= TIME) {
      if (i == 0) {
        POINT.x = KEY->POSITION.VECTOR.x;
        POINT.y = KEY->POSITION.VECTOR.y;
        POINT.z = KEY->POSITION.VECTOR.z;
      } else {
        LENGTH = (f32)(KEY->TIME - KEY[-1].TIME);
        PASSED = TIME - (f32)KEY[-1].TIME;
        if ((0.0f) == LENGTH) {
          SHARE = (*(const f32 *)&lbl_80376F9C);
        } else {
          SHARE = PASSED / LENGTH;
        }
        BEFORE = i >= 2 ? KEY - 2 : KEY - 1;
        AFTER = i < COUNT - 1 ? KEY + 1 : KEY;
        POINT.x = SplineBetween(BEFORE->POSITION.VECTOR.x, KEY[-1].POSITION.VECTOR.x, KEY->POSITION.VECTOR.x, AFTER->POSITION.VECTOR.x, SHARE);
        POINT.y = SplineBetween(BEFORE->POSITION.VECTOR.y, KEY[-1].POSITION.VECTOR.y, KEY->POSITION.VECTOR.y, AFTER->POSITION.VECTOR.y, SHARE);
        POINT.z = SplineBetween(BEFORE->POSITION.VECTOR.z, KEY[-1].POSITION.VECTOR.z, KEY->POSITION.VECTOR.z, AFTER->POSITION.VECTOR.z, SHARE);
      }
      return POINT;
    }
  }
  {
    Vec *LAST = &KEY[COUNT - 1].POSITION.VECTOR;
    POINT.x = LAST->x;
    POINT.y = LAST->y;
    POINT.z = LAST->z;
  }
  return POINT;
}

#pragma force_active on
// puts the camera where the keys want it at a time
PORT_C_ENTRY void EventCameraShowTime(EventCameraProc *PROC, f32 TIME) {
  V8028E0F4 *CAMERA = lbl_80375464;
  if (has_keys(PROC->W.TRACK_COUNT[CAMERA_KEY_FOCUS]) != 0) {
    {
      Vec POINT = track_at(&PROC->W.TRACK_START[CAMERA_KEY_FOCUS], PROC->W.TRACK_COUNT[CAMERA_KEY_FOCUS], TIME);
      copy_point(&CAMERA->TARGET_FOCUS, POINT);
    }
    CAMERA->FOCUS.x = CAMERA->TARGET_FOCUS.x;
    CAMERA->FOCUS.y = CAMERA->TARGET_FOCUS.y;
    CAMERA->FOCUS.z = CAMERA->TARGET_FOCUS.z;
  }
  if (has_keys(PROC->W.TRACK_COUNT[CAMERA_KEY_VIEW]) != 0) {
    {
      // copy_point would change the order of the copies on the stack
      Vec VIEW = track_at(&PROC->W.TRACK_START[CAMERA_KEY_VIEW], PROC->W.TRACK_COUNT[CAMERA_KEY_VIEW], TIME);
      CAMERA->TARGET_YAW = VIEW.x;
      CAMERA->TARGET_PITCH = VIEW.y;
      CAMERA->TARGET_DISTANCE = VIEW.z;
    }
  }
}
#pragma pop

/* tu file EventCameraTakeOver */
#pragma push
PORT_C_BEGIN
// the camera in use: 0 game, 1 debug, 2 the one of the day, 3 event
extern u8 lbl_80375468;
PORT_C_END

static inline u8 has_key_at(CameraKey **TRACK, s32 COUNT, f32 TIME) {
  CameraKey *KEY;
  s32 i;
  if (COUNT == 0) {
    return 0;
  }
  KEY = *TRACK;
  for (i = 0; i < COUNT; i++, KEY++) {
    if (KEY->TIME == TIME) {
      return 1;
    }
  }
  return 0;
}

static inline void add_first_key(EventCameraProc *PROC, u8 TYPE, Vec VALUE) {
  PROC->W.KEYS[PROC->W.KEY_COUNT].TYPE = TYPE;
  PROC->W.KEYS[PROC->W.KEY_COUNT].TIME = 0;
  {
    Vec *POSITION = &PROC->W.KEYS[PROC->W.KEY_COUNT].POSITION.VECTOR;
    POSITION->x = VALUE.x;
    POSITION->y = VALUE.y;
    POSITION->z = VALUE.z;
  }
  PROC->W.KEY_COUNT++;
}

#pragma force_active on
// the event camera takes over from the one in use. what has no key stays, and a track without a key at 0 starts from
// there
PORT_C_ENTRY void EventCameraTakeOver(EventCameraProc *PROC, u8 EASING) {
  V8028E0F4 *BEFORE;
  Vec VIEW;
  Vec FOCUS;

  BEFORE = lbl_80375464;
  PROC->W.EASING = EASING;
  EventCameraSortKeys(PROC);
  reset_render_offsets(&lbl_802D4914);
  if (has_keys(PROC->W.TRACK_COUNT[CAMERA_KEY_FOCUS]) == 0) {
    FOCUS = BEFORE->FOCUS;
    lbl_802D4914.TARGET_FOCUS.x = FOCUS.x;
    lbl_802D4914.TARGET_FOCUS.y = FOCUS.y;
    lbl_802D4914.TARGET_FOCUS.z = FOCUS.z;
    lbl_802D4914.FOCUS.x = lbl_802D4914.TARGET_FOCUS.x;
    lbl_802D4914.FOCUS.y = lbl_802D4914.TARGET_FOCUS.y;
    lbl_802D4914.FOCUS.z = lbl_802D4914.TARGET_FOCUS.z;
  } else if (!has_key_at(&PROC->W.TRACK_START[CAMERA_KEY_FOCUS], PROC->W.TRACK_COUNT[CAMERA_KEY_FOCUS], 0.0f)) {
    add_first_key(PROC, CAMERA_KEY_FOCUS, BEFORE->FOCUS);
  }
  if (has_keys(PROC->W.TRACK_COUNT[CAMERA_KEY_VIEW]) == 0) {
    lbl_802D4914.YAW = lbl_802D4914.TARGET_YAW = BEFORE->TARGET_YAW;
    lbl_802D4914.PITCH = lbl_802D4914.TARGET_PITCH = BEFORE->TARGET_PITCH;
    lbl_802D4914.DISTANCE = lbl_802D4914.TARGET_DISTANCE = BEFORE->TARGET_DISTANCE;
  } else if (!has_key_at(&PROC->W.TRACK_START[CAMERA_KEY_VIEW], PROC->W.TRACK_COUNT[CAMERA_KEY_VIEW], 0.0f)) {
    VIEW.x = BEFORE->TARGET_YAW;
    VIEW.y = BEFORE->TARGET_PITCH;
    VIEW.z = BEFORE->TARGET_DISTANCE;
    add_first_key(PROC, CAMERA_KEY_VIEW, VIEW);
  }
  EventCameraSortKeys(PROC);
  lbl_80375468 = 3;
  lbl_80375464 = &lbl_802D4914;
  EventCameraShowTime(PROC, 0.0f);
  ProcGoto(PROC_OF(PROC), 0);
}
#pragma pop

/* tu file EventCameraHandBack */
#pragma push
#ifdef __MWERKS__
void BMSetCursor(Glb8033A708 *STATE, f32 X, f32 Y);
#endif

static inline void set_floats(f32 *DEST, f32 X, f32 Y, f32 Z) { DEST[0] = X; DEST[1] = Y; DEST[2] = Z; }

#pragma opt_common_subs off
#pragma force_active on
// back to the game camera, which starts from where the event camera is. the cursor goes to that place, and the camera
// follows it slowly at first. after a skipped event it is there at once
PORT_C_ENTRY void EventCameraHandBack(EventCameraProc *PROC) {
  V8028E0F4 *SOURCE;
  Vec PLACE;
  Vec FOCUS;

  SOURCE = lbl_80375464;
  PLACE = SOURCE->FOCUS;
  BMSetCursor(&lbl_8033A708, PLACE.x - (*(const f32 *)&lbl_80376FB4), PLACE.y - (*(const f32 *)&lbl_80376FB4));
  lbl_802D47A8.PROJECTED_MIN.x = (-1000.0f);
  lbl_802D47A8.PROJECTED_MAX.x = (-1000.0f);
  lbl_802D47A8.OFFSET.x = (0.0f);
  lbl_802D47A8.OFFSET.y = (0.0f);
  lbl_802D47A8.OFFSET.z = (0.0f);
  lbl_802D47A8.PULL.x = (0.0f);
  lbl_802D47A8.PULL.y = (0.0f);
  lbl_802D47A8.PULL.z = (0.0f);
  lbl_802D47A8.UNUSED = 0;
  lbl_802D47A8.WEIGHT = (*(const f32 *)&lbl_80376F9C);
  FOCUS = SOURCE->FOCUS;
  set_floats(&lbl_802D47A8.TARGET_FOCUS.x, FOCUS.x, FOCUS.y, FOCUS.z);
  set_floats(&lbl_802D47A8.FOCUS.x, FOCUS.x, FOCUS.y, FOCUS.z);
  lbl_802D47A8.DISTANCE = lbl_802D47A8.TARGET_DISTANCE = SOURCE->DISTANCE;
  lbl_802D47A8.YAW = lbl_802D47A8.TARGET_YAW = SOURCE->YAW;
  lbl_802D47A8.PITCH = lbl_802D47A8.TARGET_PITCH = SOURCE->PITCH;
  lbl_802D47A8.WEIGHT = (3.0f);
  if (lbl_803753B0 & 1) {
    lbl_802D47A8.YAW = lbl_802D47A8.TARGET_YAW;
    set_floats(&lbl_802D47A8.TARGET_FOCUS.x, lbl_8033A708.PLANE_X, lbl_8033A708.PLANE_Y, lbl_8033A708.PLANE_Z);
    set_floats(&lbl_802D47A8.FOCUS.x, lbl_8033A708.PLANE_X, lbl_8033A708.PLANE_Y, lbl_8033A708.PLANE_Z);
    lbl_802D47A8.PITCH = lbl_802D47A8.TARGET_PITCH;
    lbl_802D47A8.DISTANCE = lbl_802D47A8.TARGET_DISTANCE;
  }
  lbl_80375468 = 0;
  lbl_80375464 = &lbl_802D47A8;
  PROC->W.FINISHED = 1;
  ArenaFree((u8 *)PROC->W.KEYS);
  PROC->W.KEYS = NULL;
}
#pragma pop

/* tu file EventCameraSortKeys */
#pragma push
static inline void copy_key(CameraKey *DEST, CameraKey *SOURCE) {
  DEST->TYPE = SOURCE->TYPE;
  DEST->TIME = SOURCE->TIME;
  DEST->POSITION.WORDS.XY = SOURCE->POSITION.WORDS.XY;
  DEST->POSITION.WORDS.Z = SOURCE->POSITION.WORDS.Z;
}

static inline void swap_keys(CameraKey *KEY, EventCameraProc *PROC, s32 OTHER) {
  CameraKey HELD = *KEY;
  copy_key(KEY, &PROC->W.KEYS[OTHER]);
  copy_key(&PROC->W.KEYS[OTHER], &HELD);
}

#pragma force_active on
// sorts the keys by type and time, and finds the tracks and the length
PORT_C_ENTRY void EventCameraSortKeys(EventCameraProc *PROC) {
  s32 i;
  s32 j;
  CameraKey *KEY;
  s32 TYPE;

  PROC->W.TRACK_COUNT[0] = 0;
  PROC->W.TRACK_START[0] = NULL;
  PROC->W.TRACK_COUNT[1] = 0;
  PROC->W.TRACK_START[1] = NULL;
  PROC->W.TRACK_COUNT[2] = 0;
  PROC->W.TRACK_START[2] = NULL;
  PROC->W.ELAPSED = 0;
  PROC->W.DURATION = 0;
  for (i = 0; i < PROC->W.KEY_COUNT; i++) {
    for (j = 0; j < PROC->W.KEY_COUNT - 1 - i; j++) {
      if (PROC->W.KEYS[j].TIME > PROC->W.KEYS[j + 1].TIME) {
        swap_keys(&PROC->W.KEYS[j], PROC, j + 1);
      }
    }
  }
  for (i = 0; i < PROC->W.KEY_COUNT; i++) {
    for (j = 0; j < PROC->W.KEY_COUNT - 1 - i; j++) {
      if (PROC->W.KEYS[j].TYPE > PROC->W.KEYS[j + 1].TYPE) {
        swap_keys(&PROC->W.KEYS[j], PROC, j + 1);
      }
    }
  }
  for (i = 0; i < PROC->W.KEY_COUNT; i++) {
    KEY = &PROC->W.KEYS[i];
    TYPE = KEY->TYPE;
    if (PROC->W.TRACK_START[TYPE] == NULL) {
      PROC->W.TRACK_START[TYPE] = KEY;
    }
    PROC->W.TRACK_COUNT[TYPE]++;
    if (PROC->W.KEYS[i].TIME > PROC->W.DURATION) {
      PROC->W.DURATION = PROC->W.KEYS[i].TIME;
    }
  }
}
#pragma pop

/* tu file MapCameraJumpAndTurn */
#pragma push
#pragma force_active on
// the camera is where it wants to be at once: over the cursor, and turned and zoomed
void MapCameraJumpAndTurn(void) {
  V8028E0F4 *CAMERA = lbl_80375464;
  if (CAMERA) {
    CAMERA->TARGET_FOCUS.x = lbl_8033A708.PLANE_X;
    CAMERA->TARGET_FOCUS.y = lbl_8033A708.PLANE_Y;
    CAMERA->TARGET_FOCUS.z = lbl_8033A708.PLANE_Z;
    CAMERA->FOCUS.x = CAMERA->TARGET_FOCUS.x;
    CAMERA->FOCUS.y = CAMERA->TARGET_FOCUS.y;
    CAMERA->FOCUS.z = CAMERA->TARGET_FOCUS.z;
  }
  CAMERA = lbl_80375464;
  if (CAMERA) {
    CAMERA->YAW = CAMERA->TARGET_YAW;
    CAMERA->PITCH = CAMERA->TARGET_PITCH;
    CAMERA->DISTANCE = CAMERA->TARGET_DISTANCE;
  }
}
#pragma pop

/* tu file MapCameraJump */
#pragma push
#pragma cplusplus on
#pragma force_active on
// the same for the place alone
extern "C" void MapCameraJump(void) {
  V8028E0F4 *CAMERA = lbl_80375464;
  if (CAMERA == NULL) {
    return;
  }
  CAMERA->TARGET_FOCUS.x = lbl_8033A708.PLANE_X;
  CAMERA->TARGET_FOCUS.y = lbl_8033A708.PLANE_Y;
  CAMERA->TARGET_FOCUS.z = lbl_8033A708.PLANE_Z;
  CAMERA->FOCUS.x = CAMERA->TARGET_FOCUS.x;
  CAMERA->FOCUS.y = CAMERA->TARGET_FOCUS.y;
  CAMERA->FOCUS.z = CAMERA->TARGET_FOCUS.z;
}
#pragma pop

/* tu file MapCameraIsMovingOrTurning */
#pragma push
static inline u8 is_moving(u8 EXACT) {
  f32 SLACK;
  V8028E0F4 *CAMERA = lbl_80375464;
  if (CAMERA == NULL) {
    return 0;
  }
  if (lbl_80375468 == 0) {
    CAMERA->TARGET_FOCUS.x = lbl_8033A708.PLANE_X;
    CAMERA->TARGET_FOCUS.y = lbl_8033A708.PLANE_Y;
    CAMERA->TARGET_FOCUS.z = lbl_8033A708.PLANE_Z;
  }
  CAMERA = lbl_80375464;
  SLACK = (*(const f32 *)&lbl_80376F9C);
  if (EXACT) {
    SLACK = (0.100000001f);
  }
  if ((f32)__fabs(CAMERA->TARGET_FOCUS.x - CAMERA->FOCUS.x) > SLACK) {
    return 1;
  }
  if ((f32)__fabs(CAMERA->TARGET_FOCUS.y - CAMERA->FOCUS.y) > SLACK) {
    return 1;
  }
  return 0;
}

static inline u8 is_turning(u8 EXACT) {
  f32 SLACK;
  V8028E0F4 *CAMERA = lbl_80375464;
  if (CAMERA == NULL) {
    return 0;
  }
  SLACK = (10.0f);
  if (EXACT) {
    SLACK = (*(const f32 *)&lbl_80376F9C);
  }
  if ((f32)__fabs(CAMERA->TARGET_YAW - CAMERA->YAW) > SLACK) {
    return 1;
  }
  if ((f32)__fabs(CAMERA->TARGET_PITCH - CAMERA->PITCH) > SLACK) {
    return 1;
  }
  if ((f32)__fabs(CAMERA->TARGET_DISTANCE - CAMERA->DISTANCE) > SLACK) {
    return 1;
  }
  return 0;
}

static inline s32 is_moving_or_turning(u8 EXACT) {
  if (is_moving(EXACT) == 1) {
    return 1;
  }
  if (is_turning(EXACT) == 1) {
    return 1;
  }
  return 0;
}
#pragma force_active on
// whether the camera is still on its way to the cursor, or still turns or zooms. EXACT waits until it is closer
s32 MapCameraIsMovingOrTurning(u8 EXACT) {
  return is_moving_or_turning(EXACT);
}
#pragma pop

/* tu file MapCameraIsMoving */
#pragma push
typedef enum { ARRIVED, MOVING } Arrival;
#pragma force_active on
// the same for the place alone
s32 MapCameraIsMoving(u8 EXACT) {
  f32 SLACK;
  V8028E0F4 *CAMERA = lbl_80375464;
  if (CAMERA == NULL) {
    return 0;
  }
  if (lbl_80375468 == 0) {
    CAMERA->TARGET_FOCUS.x = lbl_8033A708.PLANE_X;
    CAMERA->TARGET_FOCUS.y = lbl_8033A708.PLANE_Y;
    CAMERA->TARGET_FOCUS.z = lbl_8033A708.PLANE_Z;
  }
  CAMERA = lbl_80375464;
  SLACK = (*(const f32 *)&lbl_80376F9C);
  if (EXACT) {
    SLACK = (0.100000001f);
  }
  if ((f32)__fabs(CAMERA->TARGET_FOCUS.x - CAMERA->FOCUS.x) > SLACK) {
    return 1;
  }
  return (f32)__fabs(CAMERA->TARGET_FOCUS.y - CAMERA->FOCUS.y) > SLACK ? MOVING : ARRIVED;
}
#pragma pop

/* tu file MapCameraName */
#pragma push
#pragma cplusplus on
extern "C" {
#pragma push
#pragma force_active on
// the name of the camera in use
char *MapCameraName(void) {
  return lbl_80375464->v0();
}
#pragma pop
}
#pragma pop

/* tu file MapCameraGet */
#pragma push
#pragma force_active on
// the camera in use
V8028E0F4 *MapCameraGet(void) {
    return lbl_80375464;
}
#pragma pop

/* tu file MapCameraUnlock */
#pragma push
#pragma force_active on
// the player can move the camera again
void MapCameraUnlock(void) {
    lbl_80375460 -= 1;
}
#pragma pop

/* tu file MapCameraLock */
#pragma push
#pragma force_active on
// the player can not move the camera, until MapCameraUnlock as many times
void MapCameraLock(void) {
    lbl_80375460 += 1;
}
#pragma pop

/* tu file MapCameraRestoreLock */
#pragma push
PORT_C_BEGIN
// lbl_80375460 as MapCameraKeepLock kept it, over the save and load of a chapter
extern u8 lbl_80375050;
PORT_C_END

#pragma force_active on
void MapCameraRestoreLock(void) {
    lbl_80375460 = lbl_80375050;
    lbl_80375050 = 0xFF;
}
#pragma pop

/* tu file MapCameraKeepLock */
#pragma push
#pragma force_active on
// keeps the count of the locks over the save and load of a chapter
void MapCameraKeepLock(void) {
    lbl_80375050 = lbl_80375460;
}
#pragma pop

/* tu file MapCameraUpdate */
#pragma push
#pragma cplusplus on

#include "game/mtx.h"

extern "C" {
#ifdef PORT_GAME_SDK
void PSMTXRotRad(Mtx MATRIX, char AXIS, f32 ANGLE);
#endif
void MapCameraMeasureOrigin(void *CAMERA);
#ifdef PORT_GAME_SDK
void PSMTXConcat(const Mtx LEFT, const Mtx RIGHT, Mtx PRODUCT);
void PSMTXMultVec(const Mtx MATRIX, const void *SOURCE, void *DEST);
#endif

#pragma push
#pragma force_active on
// a tick of the map camera, and hands its view to the camera of the scene
void MapCameraUpdate(void) {
  Mtx TURN;
  Mtx TILT;
  f32 PULL;
  f32 HALF_WIDTH;
  f32 HALF_HEIGHT;
  V8028E0F4 *MAP_CAMERA;
  Cam80375590 *CAMERA;

  lbl_80375464->v3();
  PORT_CAMERA_CATCH_UP();
  MAP_CAMERA = lbl_80375464;
  // the further away it is, the more it looks at the middle of the map. script call SetPullCursor turns it off
  if (lbl_8037552B & 1) {
    MAP_CAMERA->PULL.x = 0.0f;
    MAP_CAMERA->PULL.y = 0.0f;
  } else {
    HALF_HEIGHT = (*(const f32 *)&lbl_80376FB4) * (f32)lbl_802D49F8.H;
    HALF_WIDTH = (*(const f32 *)&lbl_80376FB4) * (f32)lbl_802D49F8.W;
    PULL = EaseStraight(0.0f, 2.0f, 16.0f, MAP_CAMERA->DISTANCE - 14.0f);
    if (PULL < 0.0f) {
      PULL = 0.0f;
    }
    if (PULL > 2.0f) {
      PULL = 2.0f;
    }
    MAP_CAMERA->PULL.x = -EaseStraight(0.0f, PULL, HALF_WIDTH, MAP_CAMERA->FOCUS.x - HALF_WIDTH);
    MAP_CAMERA->PULL.y = -EaseStraight(0.0f, PULL, HALF_HEIGHT, MAP_CAMERA->FOCUS.y - HALF_HEIGHT);
  }
  MAP_CAMERA->CAMERA->fF8 = MAP_CAMERA->DISTANCE;
  MAP_CAMERA->CAMERA->fFC.x = MAP_CAMERA->YAW;
  MAP_CAMERA->CAMERA->fFC.y = MAP_CAMERA->PITCH;
  MAP_CAMERA->CAMERA->at.x = MAP_CAMERA->PULL.x + (MAP_CAMERA->FOCUS.x + MAP_CAMERA->OFFSET.x);
  MAP_CAMERA->CAMERA->at.y = MAP_CAMERA->PULL.y + (MAP_CAMERA->FOCUS.y + MAP_CAMERA->OFFSET.y);
  {
    const Map_800416DC *MAP = static_cast<Map_800416DC *>(MapGetCurrent());
    const MapWeatherProc *WEATHER = reinterpret_cast<const MapWeatherProc *>(MAP->WEATHER);
    MAP_CAMERA->CAMERA->at.z = (MAP_CAMERA->FOCUS.z + MAP_CAMERA->OFFSET.z) - WEATHER->W.WAVE_HEIGHT;
  }
  MAP_CAMERA->CAMERA->up.x = 0.0f;
  MAP_CAMERA->CAMERA->up.y = -1.0f;
  MAP_CAMERA->CAMERA->up.z = 0.0f;
  MAP_CAMERA->CAMERA->pos.x = 0.0f;
  MAP_CAMERA->CAMERA->pos.y = 0.0f;
  CAMERA = MAP_CAMERA->CAMERA;
  CAMERA->pos.z = -CAMERA->fF8;
  PSMTXRotRad(TILT, 'X', 0.017453292f * MAP_CAMERA->CAMERA->fFC.y);
  PSMTXRotRad(TURN, 'Z', 0.017453292f * MAP_CAMERA->CAMERA->fFC.x);
  PSMTXConcat(TURN, TILT, TURN);
  PSMTXMultVec(TURN, &MAP_CAMERA->CAMERA->pos, &MAP_CAMERA->CAMERA->pos);
  PSMTXMultVec(TURN, &MAP_CAMERA->CAMERA->up, &MAP_CAMERA->CAMERA->up);
  CAMERA = MAP_CAMERA->CAMERA;
  CAMERA->pos.x = CAMERA->pos.x + CAMERA->at.x;
  CAMERA = MAP_CAMERA->CAMERA;
  CAMERA->pos.y = CAMERA->pos.y + CAMERA->at.y;
  CAMERA = MAP_CAMERA->CAMERA;
  CAMERA->pos.z = CAMERA->pos.z + CAMERA->at.z;
  CAMERA = MAP_CAMERA->CAMERA;
  PORT_WIDE_MAP_CLAMP(CAMERA, (f32)lbl_802D49F8.W, (f32)lbl_802D49F8.H);
  CameraLookAt(&CAMERA->pos, &CAMERA->up, &CAMERA->at);
  CameraAddDraw(0, (void *)MapCameraMeasureOrigin, MAP_CAMERA);
}
#pragma pop
}
#pragma pop

/* tu file MapCameraSwitch */
/* tu file MapCameraResetOffsets */
/* tu file MapCameraInit */
/* tu file v3__9V8028E0F4Fv */
/* tu file MapCameraSetZoom */
/* tu file MapCameraSetDistance */

/* tu file MapCameraMeasureOrigin */
#pragma push
#pragma force_active on
// the event camera
PORT_SECTION(".data") ProcWord lbl_8028E0C8[11] = {0x00001008, 0x00002003, (ProcWord)"E_EC", 0x00002004, (ProcWord)&EventCameraKill, 0x0000100B, 0x00001001, 0x0000201A, (ProcWord)&EventCameraUpdate, 0x0000100B, 0x00000000};
#pragma pop

/* tu file __sinit_map_camera_c */
#pragma push
#pragma cplusplus on

extern "C" {
#ifdef __MWERKS__
Cam80375590 *CameraGet(void);
#endif
}

static inline void reset(V8028E0F4 *CAMERA) {
  CAMERA->FOCUS.x = (0.0f);
  CAMERA->TARGET_FOCUS.x = (0.0f);
  CAMERA->FOCUS.y = (0.0f);
  CAMERA->TARGET_FOCUS.y = (0.0f);
  CAMERA->FOCUS.z = (0.0f);
  CAMERA->TARGET_FOCUS.z = (0.0f);
  CAMERA->PROJECTED_MIN.x = (-1000.0f);
  CAMERA->PROJECTED_MAX.x = (-1000.0f);
  CAMERA->OFFSET.x = (0.0f);
  CAMERA->OFFSET.y = (0.0f);
  CAMERA->OFFSET.z = (0.0f);
  CAMERA->PULL.x = (0.0f);
  CAMERA->PULL.y = (0.0f);
  CAMERA->PULL.z = (0.0f);
  CAMERA->UNUSED = 0;
  CAMERA->WEIGHT = (*(const f32 *)&lbl_80376F9C);
}

static inline void setup(V8028E0F4 *CAMERA) {
  f32 START;
  CAMERA->YAW = (0.0f);
  CAMERA->TARGET_YAW = (0.0f);
  CAMERA->PITCH = (40.0f);
  CAMERA->TARGET_PITCH = (40.0f);
  START = CAMERA->v2(CAMERA->ZOOM, (0.0f));
  CAMERA->DISTANCE = START;
  CAMERA->TARGET_DISTANCE = START;
  CAMERA->UNUSED24 = 1;
  lbl_80375460 = 0;
  MapCursorIsFast = 0;
  reset(CAMERA);
}

static inline void init(V8028E0F4 *CAMERA) {
  CAMERA->ZOOM = 0;
  CAMERA->CAMERA = CameraGet();
  setup(CAMERA);
}

extern "C" {
#pragma push
#pragma force_active on
// between the game camera and the debug camera
void MapCameraSwitch(void) {
  s32 NEXT;

  if (lbl_80375460 == 0) {
    NEXT = (lbl_80375468 + 1) % 2;
    lbl_80375468 = NEXT;
    switch (NEXT) {
    case 0:
      lbl_80375464 = &lbl_802D47A8;
      break;
    case 1:
      lbl_80375464 = &lbl_802D4820;
      break;
    case 2:
      lbl_80375464 = &lbl_802D4898;
      break;
    case 3:
      lbl_80375464 = &lbl_802D4914;
      break;
    }
    SFXPlay("SFX_SYS_CAMERA_ROTATE1", 100);
  }
}
#pragma pop

#pragma push
#pragma force_active on
// the camera forgets quakes and the rest that moves its view
void MapCameraResetOffsets(void) {
  V8028E0F4 *CAMERA = lbl_80375464;
  if (CAMERA == NULL) {
    return;
  }
  CAMERA->PROJECTED_MIN.x = (-1000.0f);
  CAMERA->PROJECTED_MAX.x = (-1000.0f);
  CAMERA->OFFSET.x = (0.0f);
  CAMERA->OFFSET.y = (0.0f);
  CAMERA->OFFSET.z = (0.0f);
  CAMERA->PULL.x = (0.0f);
  CAMERA->PULL.y = (0.0f);
  CAMERA->PULL.z = (0.0f);
  CAMERA->UNUSED = 0;
  CAMERA->WEIGHT = (*(const f32 *)&lbl_80376F9C);
}
#pragma pop
}

#pragma push
#pragma optimization_level 2
#pragma force_active on
// sets up the four cameras, a map starts with the game camera
extern "C" void MapCameraInit(void) {
  init(&lbl_802D47A8);
  init(&lbl_802D4820);
  init(&lbl_802D4898);
  init(&lbl_802D4914);
  lbl_80375468 = 0;
  lbl_80375464 = &lbl_802D47A8;
}
#pragma pop

#pragma cplusplus on

extern "C" {
// goes a part of the way to TARGET, faster while the cursor moves on
static inline void approach(Vec *PLACE, Vec TARGET, f32 WEIGHT) {
  Vec FROM = *PLACE;
  f32 HEIGHT_WEIGHT;
  f32 SIDE_WEIGHT;
  SIDE_WEIGHT = (13.0f) * WEIGHT;
  HEIGHT_WEIGHT = (23.0f) * WEIGHT;
  if (MapCursorIsFast) {
    SIDE_WEIGHT = (6.0f) * WEIGHT;
    HEIGHT_WEIGHT = (11.0f) * WEIGHT;
  }
  PLACE->x = PORT_FMADDS(FROM.x, SIDE_WEIGHT, TARGET.x) / ((*(const f32 *)&lbl_80376F9C) + SIDE_WEIGHT);
  PLACE->y = PORT_FMADDS(FROM.y, SIDE_WEIGHT, TARGET.y) / ((*(const f32 *)&lbl_80376F9C) + SIDE_WEIGHT);
  PLACE->z = PORT_FMADDS(FROM.z, HEIGHT_WEIGHT, TARGET.z) / ((*(const f32 *)&lbl_80376F9C) + HEIGHT_WEIGHT);
}
}

// a tick: the input, unless something or script call SetCamSuspend locks the camera, then a part of the way to where it
// wants to be. WEIGHT goes back to 1 by an eighth each tick
void V8028E0F4::v3() {
  f32 PART;

  if (lbl_80375460 == 0 && !(lbl_8037552B & 4)) {
    v1();
  }
  f32 SUM = PORT_FMADDS((7.0f), WEIGHT, (*(const f32 *)&lbl_80376F9C));
  f32 EIGHTH = (0.125f);
  WEIGHT = SUM * EIGHTH;
  PART = (7.0f) * WEIGHT;
  DISTANCE = PORT_FMADDS(DISTANCE, PART, TARGET_DISTANCE) / ((*(const f32 *)&lbl_80376F9C) + PART);
  YAW = PORT_FMADDS(YAW, PART, TARGET_YAW) / ((*(const f32 *)&lbl_80376F9C) + PART);
  PITCH = PORT_FMADDS(PITCH, PART, TARGET_PITCH) / ((*(const f32 *)&lbl_80376F9C) + PART);
  TARGET_FOCUS.x = lbl_8033A708.PLANE_X;
  TARGET_FOCUS.y = lbl_8033A708.PLANE_Y;
  TARGET_FOCUS.z = lbl_8033A708.PLANE_Z;
  approach(&FOCUS, TARGET_FOCUS, WEIGHT);
}

#pragma cplusplus on

extern "C" {
extern "C" {
#pragma push
#pragma force_active on
// one of the four steps of the distance
void MapCameraSetZoom(V8028E0F4 *CAMERA, s32 ZOOM) {
  CAMERA->ZOOM = ZOOM & 3;
#ifdef __MWERKS__
  CAMERA->TARGET_DISTANCE = ((ZoomSlot *)CAMERA)->distance(CAMERA->ZOOM);
#else
  CAMERA->TARGET_DISTANCE = CAMERA->v2(CAMERA->ZOOM, 0.0f);
#endif
}
#pragma pop
}

#pragma push
#pragma force_active on
// puts the camera at a distance at once
void MapCameraSetDistance(void *OBJECT, f32 DISTANCE) {
    V8028E0F4 *CAMERA = static_cast<V8028E0F4 *>(OBJECT);
    CAMERA->TARGET_DISTANCE = DISTANCE;
    CAMERA->DISTANCE = DISTANCE;
}
#pragma pop
}

#pragma use_lmw_stmw on
extern "C" {
#include "game/vec3.h"
typedef struct { Vec v[4]; } Quad;
static inline void set_bounds(V8028E0F4 *CAMERA, Vec MIN, Vec MAX) {
  CAMERA->PROJECTED_MIN.x = MIN.x; CAMERA->PROJECTED_MIN.y = MIN.y; CAMERA->PROJECTED_MIN.z = MIN.z;
  CAMERA->PROJECTED_MAX.x = MAX.x; CAMERA->PROJECTED_MAX.y = MAX.y; CAMERA->PROJECTED_MAX.z = MAX.z;
}

#pragma push
#pragma force_active on
// the bounds on the screen of a square of two tiles around the origin
void MapCameraMeasureOrigin(void *OBJECT) {
  V8028E0F4 *CAMERA = static_cast<V8028E0F4 *>(OBJECT);
  Quad SQUARE;
  Vec ON_SCREEN;
  Vec MIN;
  Vec MAX;
  Vec *CORNER;
  s32 i;

  SQUARE = (*(Quad (*))&(*(Quad (*))&lbl_80271040));
  MIN.y = MIN.x = (1000.0f);
  MAX.y = MAX.x = (-1000.0f);
  for (i = 0, CORNER = SQUARE.v; i < 4; i++, CORNER++) {
    CameraScreenToWorld(0, CORNER, &ON_SCREEN);
    if (MIN.x > ON_SCREEN.x) MIN.x = ON_SCREEN.x;
    if (MIN.y > ON_SCREEN.y) MIN.y = ON_SCREEN.y;
    if (MAX.x < ON_SCREEN.x) MAX.x = ON_SCREEN.x;
    if (MAX.y < ON_SCREEN.y) MAX.y = ON_SCREEN.y;
  }
  set_bounds(CAMERA, MIN, MAX);
}
#pragma pop
}
#pragma pop
#pragma push
#pragma force_active on
PORT_SECTION(".rodata") u32 lbl_80271090[3] = {0x00000000, 0x00000000, 0x00000000};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".rodata") u32 lbl_8027109C[3] = {0x00000000, 0x00000000, 0x00000000};
#pragma pop
