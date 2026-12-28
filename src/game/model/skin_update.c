#include "m2c/m2c_prelude.h"
#include "game/proto/GActor.h"
#include "game/model/node_names.h"
#include "game/proto/model_functions.h"
#pragma use_lmw_stmw on
#include "game/model/model_record.h"

#ifdef PORT_GAME_SDK
void LCLoadBlocks(void *destTag, void *srcAddr, u32 numBlocks);
void *LCGetBase(void);
u32 LCQueueWait(u32);
void LCStoreBlocks(void *destAddr, void *srcTag, u32 numBlocks);
#endif

#ifdef __MWERKS__
// moves the vertices of a block, whose matrix is in the registers, and sends them from the locked cache to memory
static inline void move_block(uptr VERTICES, SkinEnt8006D534 *BLOCK, s32 i) {
  u32 BUFFER = (i & 1) * 0x1000 + 0xE0000000;
  SkinMoveVertices(0, (void *)(BUFFER + BLOCK->lc), (void *)(BUFFER + BLOCK->lc), BLOCK->npos);
  SkinMoveNormals(0, BUFFER + BLOCK->lc, BUFFER + BLOCK->lc, BLOCK->nnrm);
  LCStoreBlocks((void *)(VERTICES + BLOCK->off), (void *)BUFFER, (BLOCK->size + 0x1F) / 32);
}
#else
// SkinBlendMatrices leaves the transform in f0 to f7 and the two calls here read it from there, the host hands it over.
// the locked cache at 0xE0000000 is aurora's LCGetBase buffer on the host
static inline uptr buffer_of(s32 i) {
  return (i & 1) * 0x1000 + (uptr)LCGetBase();
}

static inline void move_block(uptr VERTICES, SkinEnt8006D534 *BLOCK, s32 i, const Xform8006D9E4 *MATRIX) {
  uptr BUFFER = buffer_of(i);
  SkinMoveVertices(0, (void *)(BUFFER + BLOCK->lc), (void *)(BUFFER + BLOCK->lc), BLOCK->npos, MATRIX);
  SkinMoveNormals(0, BUFFER + BLOCK->lc, BUFFER + BLOCK->lc, BLOCK->nnrm, MATRIX);
  LCStoreBlocks((void *)(VERTICES + BLOCK->off), (void *)BUFFER, (BLOCK->size + 0x1F) / 32);
}
#endif

// works out the vertices of the meshes of an actor that bend with its joints. they lie in blocks, and each block belongs to the
// same one to four joints with the same weights. while a block is moved in one half of the locked cache, the next one comes into
// the other half
void SkinUpdate(void *ACTOR) {
  uptr VERTICES;
  void *MATRICES;
  SkinHdr8006D534 *SKIN;
  SkinEnt8006D534 *BLOCK;
  s32 i;
#ifndef __MWERKS__
  Xform8006D9E4 MATRIX;

  // the f7 the asm starts SkinBlendMatrices with is not set anywhere, only the lanes the stores skip use it
  MATRIX.F[7][1] = 0.0f;
#endif

  SKIN = PORT_PTR(SkinHdr8006D534, ((Model8006CFD0 *)ActorGetModel(ACTOR))->skin);
  VERTICES = (uptr)ActorGetSkinVertices(ACTOR);
  BLOCK = PORT_PTR(SkinEnt8006D534, SKIN->ents);
  MATRICES = ActorGetSkinMatrices(ACTOR);
  // how the positions and the weights are turned into floats while they are loaded
  SkinSetVertexFormat((SKIN->frac << 8) + 7);
  SkinSetWeightFormat(0x804);
#ifdef __MWERKS__
  LCLoadBlocks((void *)0xE0000000, PORT_PTR(u8, SKIN->base) + BLOCK->off, (BLOCK->size + 0x1F) / 32);
#else
  LCLoadBlocks((void *)buffer_of(0), PORT_PTR(u8, SKIN->base) + BLOCK->off, (BLOCK->size + 0x1F) / 32);
#endif
  for (i = 0; i < SKIN->nents - 1; i++, BLOCK++) {
#ifdef __MWERKS__
    LCLoadBlocks((void *)(((i + 1) & 1) * 0x1000 + 0xE0000000), PORT_PTR(u8, SKIN->base) + BLOCK[1].off, (BLOCK[1].size + 0x1F) / 32);
#else
    LCLoadBlocks((void *)buffer_of(i + 1), PORT_PTR(u8, SKIN->base) + BLOCK[1].off, (BLOCK[1].size + 0x1F) / 32);
#endif
#ifdef __MWERKS__
    SkinBlendMatrices(MATRICES, (register u16 *)BLOCK, BLOCK->weight, BLOCK->nbone);
#else
    SkinBlendMatrices(MATRICES, BLOCK->bone, BLOCK->weight, BLOCK->nbone, &MATRIX);
#endif
    LCQueueWait(1);
#ifdef __MWERKS__
    move_block(VERTICES, BLOCK, i);
#else
    move_block(VERTICES, BLOCK, i, &MATRIX);
#endif
  }
#ifdef __MWERKS__
  SkinBlendMatrices(MATRICES, (register u16 *)BLOCK, BLOCK->weight, BLOCK->nbone);
  move_block(VERTICES, BLOCK, i);
#else
  SkinBlendMatrices(MATRICES, BLOCK->bone, BLOCK->weight, BLOCK->nbone, &MATRIX);
  move_block(VERTICES, BLOCK, i, &MATRIX);
#endif
}
