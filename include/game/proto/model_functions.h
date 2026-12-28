// the functions of src/game/model that have a file of their own and are called from others (kept by tools/proto_regroup.py)
#ifndef INCLUDE_GAME_PROTO_MODEL_FUNCTIONS_H
#define INCLUDE_GAME_PROTO_MODEL_FUNCTIONS_H
#include "m2c/port.h"
#include "game/gxcolor.h"
#include "game/model/anim_file.h"
#include "game/model/model_record.h"
#include "game/model/node_record.h"
#include "game/model/shape_current.h"
#include "game/model/skin_transform.h"
#ifdef __cplusplus
extern "C" {
#endif
void ActorDeleteAfterimages(GNode *NODE);
void ActorSetAfterimageColor(u8 *ACTOR, GXColor COLOR);
void ActorSetAfterimages(sptr ACTOR, s32 COUNT);
void ActorSetMarkedAfterimages(void *ACTOR, s32 COUNT);
s32 AnimFindMarkAfter(Anim8006387C *ANIMATION, s32 AFTER, u16 MARK);
s32 AnimFindMarkBefore(Anim8006387C *ANIMATION, s32 BEFORE, u16 MARK);
void *AnimMarksAt(Anim8006387C *ANIMATION, s32 FRAME);
void ModelRemoveCallback(Model8006CFD0 *MODEL, char *NAME, sptr FUNCTION);
void ActorDrawNow(sptr NODE);
void *ShapeGetMesh(void);
void *ShapeGetActor(void);
void ActorEndPass(GNode *NODE, s32 PASS);
void ActorBeginPass(GNode *NODE, s32 PASS);
void ActorDrawCutoutDepth(u8 *arg0);
void ActorDrawOpaqueDepth(void *arg0);
void ActorDrawTranslucent(Obj803755A0 *NODE);
void ActorDrawCutout(Obj803755A0 *NODE);
void ActorDrawOpaque(Obj803755A0 *NODE);
void ActorAddDraw(void *arg0);
void ModelRelease(void *MODEL);
void ShapeMorph(void *arg0);
void SkinUpdate(void *ACTOR);
void SkinSetVertexFormat(u32 FORMAT);
void SkinSetWeightFormat(u32 FORMAT);
#ifdef __MWERKS__
void SkinMoveVertices(void *UNUSED, void *FROM, void *TO, u16 COUNT);
void SkinMoveNormals(s32 UNUSED, uptr FROM, uptr TO, u16 COUNT);
void SkinBlendMatrices(void *JOINTS, u16 *JOINT, u8 *WEIGHT, u8 COUNT);
#else
// the asm versions take the transform in f0 to f7, the host takes it as a last argument
void SkinMoveVertices(void *UNUSED, void *FROM, void *TO, u16 COUNT, const Xform8006D9E4 *MATRIX);
void SkinMoveNormals(s32 UNUSED, uptr FROM, uptr TO, u16 COUNT, const Xform8006D9E4 *MATRIX);
void SkinBlendMatrices(void *JOINTS, u16 *JOINT, u8 *WEIGHT, u8 COUNT, Xform8006D9E4 *RESULT);
#endif
u8 JointNameHasWord(char *NAME, char *WORD);
void PoseSetType(s32 *ORDER, s32 TYPE);
void ActorDrawParticles(void *ACTOR);
void ActorAddParticleDraw(void *ACTOR);
#ifdef __cplusplus
}
#endif
#endif
