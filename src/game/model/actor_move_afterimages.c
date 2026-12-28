#include "m2c/m2c_prelude.h"
#include "game/proto/actor_move_afterimages.h"
#include "game/proto/model_functions.h"
#include "game/proto/GParticle.h"
#pragma force_active off

/* tu file ActorMoveAfterimages */
#pragma push
#pragma use_lmw_stmw on

#include "game/model/node.h"
#include "game/mtx.h"
#include "game/gxcolor.h"

#ifdef PORT_GAME_SDK
void PSMTXCopy(const Mtx, Mtx);
#endif

// the functions of GActor.c that the original compiler put into this file as well
#ifdef __MWERKS__
PORT_WEAK GInfo *ActorGetSkeleton(GNode *NODE) {
  while (NODE != NULL) {
    if (NODE->SKELETON != NULL) {
      return NODE->SKELETON;
    }
    NODE = NODE->parent;
  }
  return NULL;
}

PORT_WEAK void ActorCopyPose(GNode *FROM, GNode *TO) {
  GInfo *SKELETON;
  s32 i;
  if (FROM != NULL && TO != NULL) {
    SKELETON = ActorGetSkeleton(FROM);
    for (i = 0; i < SKELETON->COUNT; i++) {
      PSMTXCopy(FROM->MATRICES[i], TO->MATRICES[i]);
    }
    if (FROM->SKIN_MATRICES != NULL) {
      for (i = 0; i < SKELETON->COUNT; i++) {
        PSMTXCopy(FROM->SKIN_MATRICES[i], TO->SKIN_MATRICES[i]);
      }
      SkinUpdate(TO);
    }
    PSMTXCopy(FROM->m10, TO->m10);
    if (FROM->PARTICLES != NULL) {
      ParticlesCopy(FROM, TO);
    }
    TO->FRAME = FROM->FRAME;
  }
}

PORT_WEAK GNode *ActorAfterimageHead(GNode *NODE) {
  for (;;) {
    GNode *PARENT = NODE->parent;
    if (PARENT == NULL || PARENT->next == NULL) {
      break;
    }
    NODE = PARENT;
  }
  return NODE;
}

PORT_WEAK s32 ActorCountAfterimages(GNode *NODE) {
  GNode *AT = ActorAfterimageHead(NODE);
  s32 COUNT = 0;
  for (;;) {
    AT = AT->next;
    if (AT == NULL) {
      break;
    }
    COUNT++;
  }
  return COUNT;
}

PORT_WEAK s32 ActorAfterimageIndex(GNode *NODE) {
  GNode *AT;
  GNode *PARENT;
  s32 COUNT;

  AT = NODE;
  for (;;) {
    PARENT = AT->parent;
    if (PARENT == NULL || PARENT->next == NULL) {
      break;
    }
    AT = PARENT;
  }
  COUNT = 0;
  for (;;) {
    if (AT == NODE) {
      return COUNT;
    }
    if (AT->next == NULL) {
      break;
    }
    AT = AT->next;
    COUNT++;
  }
  return 0;
}

PORT_WEAK void ActorSetAlpha(GNode *NODE, u8 ALPHA) {
  NODE->col.a = ALPHA;
  if (ALPHA != 0xFF) {
    NODE->flags |= NODE_TRANSLUCENT;
    return;
  }
  NODE->flags &= ~NODE_TRANSLUCENT;
}

PORT_WEAK void ActorSetColor(GNode *NODE, u8 RED, u8 GREEN, u8 BLUE) {
  NODE->col.r = RED;
  NODE->col.g = GREEN;
  NODE->col.b = BLUE;
}

PORT_WEAK void ActorFadeAfterimage(GNode *NODE) {
  GNode *HEAD = ActorAfterimageHead(NODE);
  if (HEAD != NULL) {
    s32 COUNT = ActorCountAfterimages(NODE);
    s32 INDEX = ActorAfterimageIndex(NODE);
    u8 ALPHA = HEAD->col.a;
    Rgba8 COLOR = HEAD->base;
    s32 LEFT = ALPHA - ALPHA * INDEX / (COUNT + 1);
    COLOR.a = LEFT * COLOR.a / 255;
    ActorSetAlpha(NODE, COLOR.a);
    ActorSetColor(NODE, COLOR.r, COLOR.g, COLOR.b);
  }
}

#else
void ActorCopyPose(GNode *FROM, GNode *TO);
void ActorFadeAfterimage(GNode *NODE);
#endif

#pragma force_active on
// moves a row of afterimages on, from its end: each takes the pose of the one before it
void ActorMoveAfterimages(GNode *NODE) {
  GNode *IMAGE = NODE->next;
  if (IMAGE != NULL) {
    ActorMoveAfterimages(IMAGE);
    ActorCopyPose(NODE, IMAGE);
    ActorFadeAfterimage(IMAGE);
  }
}
#pragma pop
