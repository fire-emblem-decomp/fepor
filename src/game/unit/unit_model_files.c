#include "m2c/m2c_prelude.h"
#include "game/unit/unit_model_data.h"
#include "game/unit/unit_animation_ids.h"
#include "game/proto/unit_model_files.h"
#include "game/proto/debug_functions.h"
#include "game/proto/sound_manager.h"
#include "game/model/node.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_strings(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "wait";
  P[5] = "move";
  P[6] = "atk1";
  P[7] = "atk2";
  P[8] = "crit";
  P[9] = "rod";
  P[10] = "tackle";
  P[11] = "escape";
  P[12] = "ready";
  P[13] = "damage";
  P[14] = "trans";
  P[15] = "dead";
  P[16] = "magic1";
  P[17] = "magic2";
  P[18] = "crit2";
  P[19] = "move2";
  P[20] = "event";
  P[21] = "_N";
  P[22] = "_SW";
  P[23] = "_AX";
  P[24] = "_HA";
  P[25] = "_SP";
  P[26] = "_JA";
  P[27] = "_BW";
  P[28] = "_EX";
  P[29] = "\214\370\211\312\211\271\203t\203\211\203O(%s)\012";
  P[30] = "%s%s%s%s.ga";
  P[31] = "ymu/";
  P[32] = "%s%stex_%d.tpl";
  P[33] = "%s%sskeleton.g";
  P[34] = "%s%sbody.gs";
  P[35] = "%s%spack.cmp";
}
extern void * lbl_8028F7A0[];
extern void * lbl_8028F7E4[];
static void tu_pool_lbl_80273770(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
}

/* tu file AnimPlaySounds */
/* tu file AnimPlayNodeSounds */
#pragma push
/* tu file AnimPlaySounds */
#pragma push
extern const f32 lbl_803772B0;

// a frame mark from 1000 on is the number of a sound
static inline void *sound_of_mark(u16 MARK) {
    if (MARK == 0xFFFF) return 0;
    if (MARK < 1000) return 0;
    return (void *)SoundGetName(MARK);
}

static inline void play_marks(GNode *NODE, f32 X, f32 Y, f32 Z) {
    s32 i;
    void *SOUND;

    for (i = 0; i < 4; i++) {
        SOUND = sound_of_mark(NODE->MARKS[i]);
        if (SOUND != 0) {
            DebugPrint("\214\370\211\312\211\271\203t\203\211\203O(%s)\012", SOUND);
            if (Z > lbl_803772B0) {
                SFXPlayAt(SOUND, 0x64, X, Y, Z);
            } else {
                SFXPlay(SOUND, 0x64);
            }
        }
    }
}

#pragma opt_loop_invariants off
#include "game/vec3.h"
#pragma force_active on
// plays the sounds of the frame an animation is at, at a place on the map. AnimPlayNodeSounds is the same
void AnimPlaySounds(GNode *NODE, Vec PLACE) {
    play_marks(NODE, PLACE.x, PLACE.y, PLACE.z);
}
#pragma pop

/* tu file AnimPlayNodeSounds */
#pragma push
#pragma opt_loop_invariants off
#pragma force_active on
// the same as AnimPlaySounds
void AnimPlayNodeSounds(GNode *NODE, f32 X, f32 Y, f32 Z) {
    s32 i;
    void *SOUND;

    for (i = 0; i < 4; i++) {
        SOUND = sound_of_mark(NODE->MARKS[i]);
        if (SOUND != 0) {
            DebugPrint("\214\370\211\312\211\271\203t\203\211\203O(%s)\012", SOUND);
            if (Z > lbl_803772B0) {
                SFXPlayAt(SOUND, 0x64, X, Y, Z);
            } else {
                SFXPlay(SOUND, 0x64);
            }
        }
    }
}
#pragma pop
#pragma pop

/* tu file AnimMarkGetSound */
#pragma push
#pragma force_active on
// the name of the sound for a frame mark, NULL when it stands for something else
void *AnimMarkGetSound(s32 MARK) {
  u16 KEY = MARK;
  if (KEY == 0xFFFF) {
    return NULL;
  }
  if (KEY < 1000) {
    return NULL;
  }
  return (void *)SoundGetName(KEY);
}
#pragma pop

/* tu file UnitModelHasTexture */
#pragma push
#pragma force_active on
// whether a model has a texture for an army
u8 UnitModelHasTexture(u8 *RECORD, s32 ARMY) {
  Anim80375494 *MODEL = (Anim80375494 *)RECORD;
  const u8 *TEXTURE_VARIANTS = &MODEL->b[MODEL_TEXTURES];
  s32 TEXTURE = TEXTURE_VARIANTS[ARMY];
  if (TEXTURE / 64 == 0 && TEXTURE % 64 < 32) {
    return 1;
  }
  return 0;
}
#pragma pop

/* tu file UnitModelHasAnim */
#pragma push
#pragma force_active on
// whether it has an animation
s32 UnitModelHasAnim(void *MODEL, s32 ANIMATION) {
    return (((Anim80375494 *)MODEL)->ANIMATIONS & (1 << ANIMATION)) != 0;
}
#pragma pop

/* tu file UnitModelAnimPath */
#pragma push
extern char lbl_802FA4A8[];

#ifdef PORT_GAME_SDK
int sprintf(char *, const char *, ...);
#endif

#pragma force_active on
// the path of an animation. one the model doesn't have becomes the tackle
char *UnitModelAnimPath(u8 *MODEL, s32 ANIMATION) {
  if (!(((Anim80375494 *)MODEL)->ANIMATIONS & (1 << ANIMATION))) {
    ANIMATION = UNIT_ANIM_TACKLE;
    ConsoleSetHidden(0);
  }
  sprintf(lbl_802FA4A8, "%s%s%s%s.ga", "ymu/", ((Anim80375494 *)MODEL)->FOLDER, (*(char *(*)[])&(*(char *(*)[])&lbl_8028F7A0))[ANIMATION], (*(char *(*)[])&(*(char *(*)[])&lbl_8028F7E4))[((Anim80375494 *)MODEL)->b[MODEL_HOLD]]);
  return lbl_802FA4A8;
}
#pragma pop

/* tu file UnitModelTexturePath */
#pragma push
#pragma force_active on
// the path of its texture for an army, its skeleton, its model and the archive with all of it
char *UnitModelTexturePath(u8 *RECORD, s32 ARMY) {
  const Anim80375494 *MODEL = (const Anim80375494 *)RECORD;
  sprintf(lbl_802FA4A8, "%s%stex_%d.tpl", "ymu/", MODEL->FOLDER, MODEL->b[MODEL_TEXTURES + ARMY]);
  return lbl_802FA4A8;
}
#pragma pop

/* tu file UnitModelSkeletonPath */
#pragma push
#pragma force_active on
char *UnitModelSkeletonPath(void *MODEL) {
  sprintf(lbl_802FA4A8, "%s%sskeleton.g", "ymu/", ((Anim80375494 *)MODEL)->FOLDER);
  return lbl_802FA4A8;
}
#pragma pop

/* tu file UnitModelBodyPath */
#pragma push
#pragma force_active on
char *UnitModelBodyPath(void *MODEL) {
  sprintf(lbl_802FA4A8, "%s%sbody.gs", "ymu/", ((Anim80375494 *)MODEL)->FOLDER);
  return lbl_802FA4A8;
}
#pragma pop

/* tu file UnitModelPackPath */
#pragma push
#pragma force_active on
char *UnitModelPackPath(void *MODEL) {
  sprintf(lbl_802FA4A8, "%s%spack.cmp", "ymu/", ((Anim80375494 *)MODEL)->FOLDER);
  return lbl_802FA4A8;
}
#pragma pop

/* tu file WeaponHoldGetSuffix */
#pragma push
#pragma force_active on
// what the way to hold a weapon adds to the name of a model
uptr WeaponHoldGetSuffix(s32 HOLD) {
  return (uptr)((*(char *(*)[])&lbl_8028F7E4)[HOLD]);
}
#pragma pop
#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8028F7A0[17] = {(void *)"wait", (void *)"move", (void *)"atk1", (void *)"atk2", (void *)"crit", (void *)"rod", (void *)"tackle", (void *)"escape", (void *)"ready", (void *)"damage", (void *)"trans", (void *)"dead", (void *)"magic1", (void *)"magic2", (void *)"crit2", (void *)"move2", (void *)"event"};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8028F7E4[9] = {(void *)"_N", (void *)"_SW", (void *)"_AX", (void *)"_HA", (void *)"_SP", (void *)"_JA", (void *)"_BW", (void *)"_EX", (void *)0x00000000};
#pragma pop
