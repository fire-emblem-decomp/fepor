#include "m2c/m2c_prelude.h"
#include "game/proto/model_functions.h"
#ifndef __MWERKS__
#include "game/model/node_record.h"
#include "game/model/model_record.h"
#endif
#ifdef PORT_GAME_SDK
void *memcpy(void *, const void *, u32);
#endif
extern const f64 lbl_803775D8;
extern const f32 lbl_803775D0;
#ifdef PORT_GAME_SDK
void DCFlushRange(void *, u32);
#endif

// moves the vertices of an actor to a shape between two others: a copy of the model's positions and normals, plus what the shape
// before this frame and the one after it change about them, each by how near the frame is to it.
// it was assembly in the original, which has the graphics chip's small numbers turned into floats while they are loaded
#ifdef __MWERKS__
asm void ShapeMorph(register void *arg0) {
  nofralloc
  stwu r1, -0x70(r1)
  mflr r0
  stw r0, 0x74(r1)
  stfd f31, 0x60(r1)
  psq_st f31, 0x68(r1), 0, 0
  stw r31, 0x5c(r1)
  stw r30, 0x58(r1)
  stw r29, 0x54(r1)
  stw r28, 0x50(r1)
  mr r28, r3
  lwz r6, 0x48(r3)
  lwz r31, 0x50(r3)
  lhz r4, 0x4c(r6)
  lhz r0, 0x4e(r6)
  mulli r5, r4, 0x6
  lwz r29, 0x20(r31)
  lwz r3, 0x6c(r3)
  lwz r4, 0x24(r6)
  mulli r0, r0, 0x3
  add r5, r5, r0
  bl memcpy
  // the two shapes around the frame
  lwz r4, 0x1c(r31)
  lis r0, 0x4330
  lfd f1, lbl_803775D8
  mtctr r4
  cmpwi r4, 0x0
  ble L_8006D1B8
L_8006D188:
  lwz r4, 0x0(r29)
  stw r0, 0x38(r1)
  xoris r4, r4, 0x8000
  lfs f2, 0x58(r28)
  stw r4, 0x3c(r1)
  lfd f0, 0x38(r1)
  fsubs f0, f0, f1
  fcmpo cr0, f2, f0
  blt L_8006D1B8
  mr r30, r29
  addi r29, r29, 0x1c
  bdnz L_8006D188
L_8006D1B8:
  // the formats of the changes and of the positions, for psq_l and psq_st
  lbz r0, 0x8(r31)
  slwi r0, r0, 8
  ori r0, r0, 0x6
  rlwimi r0, r0, 16, 0, 14
  mtspr 914, r0
  lwz r4, 0x48(r28)
  lbz r0, 0x5c(r4)
  slwi r0, r0, 8
  ori r0, r0, 0x7
  rlwimi r0, r0, 16, 0, 15
  mtspr 915, r0
  lwz r6, 0x0(r30)
  lis r4, 0x4330
  lwz r0, 0x0(r29)
  xoris r5, r6, 0x8000
  stw r4, 0x38(r1)
  subf r0, r6, r0
  lfd f2, lbl_803775D8
  stw r5, 0x3c(r1)
  xoris r0, r0, 0x8000
  lfs f3, 0x58(r28)
  li r7, 0x0
  lfd f0, 0x38(r1)
  stw r0, 0x44(r1)
  fsubs f1, f0, f2
  lwz r0, 0x4(r29)
  stw r4, 0x40(r1)
  lwz r4, 0x24(r31)
  slwi r0, r0, 2
  lfd f0, 0x40(r1)
  fsubs f1, f3, f1
  lwz r5, 0x6c(r28)
  fsubs f0, f0, f2
  add r4, r4, r0
  fdivs f2, f1, f0
  // the positions, with the changes of the shape after the frame and then with those of the one before it
  b L_8006D2B0
L_8006D248:
  lbz r0, 0x0(r4)
  mulli r0, r0, 0x6
  add r5, r5, r0
  psq_l f0, 0x1(r4), 1, 2
  psq_l f31, 0x0(r5), 1, 3
  fmuls f0, f0, f2
  fadds f31, f31, f0
  psq_st f31, 0x34(r1), 1, 3
  lhz r0, 0x34(r1)
  sth r0, 0x0(r5)
  psq_l f0, 0x2(r4), 1, 2
  psq_l f31, 0x2(r5), 1, 3
  fmuls f0, f0, f2
  fadds f31, f31, f0
  psq_st f31, 0x30(r1), 1, 3
  lhz r0, 0x30(r1)
  sth r0, 0x2(r5)
  psq_l f0, 0x3(r4), 1, 2
  psq_l f31, 0x4(r5), 1, 3
  fmuls f0, f0, f2
  fadds f31, f31, f0
  psq_st f31, 0x2c(r1), 1, 3
  addi r7, r7, 0x1
  addi r4, r4, 0x4
  lhz r0, 0x2c(r1)
  sth r0, 0x4(r5)
L_8006D2B0:
  lwz r0, 0x8(r29)
  cmpw r7, r0
  blt L_8006D248
  lfs f0, lbl_803775D0
  li r5, 0x0
  lwz r0, 0x4(r30)
  fsubs f2, f0, f2
  lwz r4, 0x24(r31)
  slwi r0, r0, 2
  lwz r6, 0x6c(r28)
  add r4, r4, r0
  b L_8006D348
L_8006D2E0:
  lbz r0, 0x0(r4)
  mulli r0, r0, 0x6
  add r6, r6, r0
  psq_l f0, 0x1(r4), 1, 2
  psq_l f31, 0x0(r6), 1, 3
  fmuls f0, f0, f2
  fadds f31, f31, f0
  psq_st f31, 0x28(r1), 1, 3
  lhz r0, 0x28(r1)
  sth r0, 0x0(r6)
  psq_l f0, 0x2(r4), 1, 2
  psq_l f31, 0x2(r6), 1, 3
  fmuls f0, f0, f2
  fadds f31, f31, f0
  psq_st f31, 0x24(r1), 1, 3
  lhz r0, 0x24(r1)
  sth r0, 0x2(r6)
  psq_l f0, 0x3(r4), 1, 2
  psq_l f31, 0x4(r6), 1, 3
  fmuls f0, f0, f2
  fadds f31, f31, f0
  psq_st f31, 0x20(r1), 1, 3
  addi r5, r5, 0x1
  addi r4, r4, 0x4
  lhz r0, 0x20(r1)
  sth r0, 0x4(r6)
L_8006D348:
  lwz r0, 0x8(r30)
  cmpw r5, r0
  blt L_8006D2E0
  // the same for the normals
  lbz r0, 0x9(r31)
  slwi r0, r0, 8
  ori r0, r0, 0x6
  rlwimi r0, r0, 16, 0, 14
  mtspr 914, r0
  lis r4, 0x706
  addi r0, r4, 0x706
  mtspr 916, r0
  lfs f0, lbl_803775D0
  lwz r0, 0xc(r29)
  li r5, 0x0
  fsubs f2, f0, f2
  lwz r4, 0x28(r31)
  slwi r0, r0, 2
  lwz r6, 0x70(r28)
  add r4, r4, r0
  b L_8006D40C
L_8006D398:
  lbz r0, 0x0(r4)
  mulli r0, r0, 0x3
  add r6, r6, r0
  psq_l f0, 0x1(r4), 1, 2
  psq_l f31, 0x0(r6), 1, 4
  fmuls f0, f0, f2
  fadds f31, f31, f0
  psq_st f31, 0x1c(r1), 1, 4
  lbz r0, 0x1c(r1)
  extsb r0, r0
  stb r0, 0x0(r6)
  psq_l f0, 0x2(r4), 1, 2
  psq_l f31, 0x1(r6), 1, 4
  fmuls f0, f0, f2
  fadds f31, f31, f0
  psq_st f31, 0x18(r1), 1, 4
  lbz r0, 0x18(r1)
  extsb r0, r0
  stb r0, 0x1(r6)
  psq_l f0, 0x3(r4), 1, 2
  psq_l f31, 0x2(r6), 1, 4
  fmuls f0, f0, f2
  fadds f31, f31, f0
  psq_st f31, 0x14(r1), 1, 4
  addi r5, r5, 0x1
  addi r4, r4, 0x4
  lbz r0, 0x14(r1)
  extsb r0, r0
  stb r0, 0x2(r6)
L_8006D40C:
  lwz r0, 0x10(r29)
  cmpw r5, r0
  blt L_8006D398
  lfs f0, lbl_803775D0
  li r5, 0x0
  lwz r0, 0xc(r30)
  fsubs f2, f0, f2
  lwz r4, 0x28(r31)
  slwi r0, r0, 2
  lwz r6, 0x70(r28)
  add r4, r4, r0
  b L_8006D4B0
L_8006D43C:
  lbz r0, 0x0(r4)
  mulli r0, r0, 0x3
  add r6, r6, r0
  psq_l f0, 0x1(r4), 1, 2
  psq_l f31, 0x0(r6), 1, 4
  fmuls f0, f0, f2
  fadds f31, f31, f0
  psq_st f31, 0x10(r1), 1, 4
  lbz r0, 0x10(r1)
  extsb r0, r0
  stb r0, 0x0(r6)
  psq_l f0, 0x2(r4), 1, 2
  psq_l f31, 0x1(r6), 1, 4
  fmuls f0, f0, f2
  fadds f31, f31, f0
  psq_st f31, 0xc(r1), 1, 4
  lbz r0, 0xc(r1)
  extsb r0, r0
  stb r0, 0x1(r6)
  psq_l f0, 0x3(r4), 1, 2
  psq_l f31, 0x2(r6), 1, 4
  fmuls f0, f0, f2
  fadds f31, f31, f0
  psq_st f31, 0x8(r1), 1, 4
  addi r5, r5, 0x1
  addi r4, r4, 0x4
  lbz r0, 0x8(r1)
  extsb r0, r0
  stb r0, 0x2(r6)
L_8006D4B0:
  lwz r0, 0x10(r30)
  cmpw r5, r0
  blt L_8006D43C
  lwz r5, 0x48(r28)
  lwz r3, 0x6c(r28)
  lhz r4, 0x4c(r5)
  lhz r0, 0x4e(r5)
  mulli r4, r4, 0x6
  mulli r0, r0, 0x3
  add r4, r4, r0
  bl DCFlushRange
  // the formats that OSInitFastCast sets
  li r3, 0x4
  oris r3, r3, 0x4
  mtspr 914, r3
  li r3, 0x5
  oris r3, r3, 0x5
  mtspr 915, r3
  li r3, 0x6
  oris r3, r3, 0x6
  mtspr 916, r3
  li r3, 0x7
  oris r3, r3, 0x7
  mtspr 917, r3
  psq_l f31, 0x68(r1), 0, 0
  lwz r0, 0x74(r1)
  lfd f31, 0x60(r1)
  lwz r31, 0x5c(r1)
  lwz r30, 0x58(r1)
  lwz r29, 0x54(r1)
  lwz r28, 0x50(r1)
  mtlr r0
  addi r1, r1, 0x70
  blr
}
#else
// each pass adds a weighted run of quantised deltas to the vertex data. the records are four bytes, an index step in
// vertices (the destination moves on by it each time) and three deltas. gqr N holds the load and store formats. the
// positions are a copy of the .gs model's big-endian array, so they're read and written big-endian
static inline void add_to_positions(u8 *VERTEX, const u8 *CHANGE, s32 COUNT, f32 WEIGHT) {
  s32 i;
  s32 j;

  for (i = 0; i < COUNT; i++) {
    VERTEX += CHANGE[0] * 6;
    for (j = 0; j < 3; j++) {
      f32 D = port_psq_l1(CHANGE + 1 + j, 2);
      s16 IN = (s16)(VERTEX[j * 2] << 8 | VERTEX[j * 2 + 1]);
      f32 V = port_psq_l1(&IN, 3);
      s16 OUT;
      V = V + D * WEIGHT;
      OUT = (s16)port_psq_st1(V, 3);
      VERTEX[j * 2] = (u8)((u16)OUT >> 8);
      VERTEX[j * 2 + 1] = (u8)OUT;
    }
    CHANGE += 4;
  }
}

static inline void add_to_normals(u8 *VERTEX, const u8 *CHANGE, s32 COUNT, f32 WEIGHT) {
  s32 i;
  s32 j;

  for (i = 0; i < COUNT; i++) {
    VERTEX += CHANGE[0] * 3;
    for (j = 0; j < 3; j++) {
      f32 D = port_psq_l1(CHANGE + 1 + j, 2);
      f32 V = port_psq_l1(VERTEX + j, 4);
      V = V + D * WEIGHT;
      *(s8 *)(VERTEX + j) = (s8)port_psq_st1(V, 4);
    }
    CHANGE += 4;
  }
}

// the keyframe search can run off the key list or stop on the first key, the asm does not guard either
typedef struct MorphKey8006D11C {
  s32 FRAME;
  // its records, counted from the first one of all keys
  s32 FIRST_POSITION;
  s32 POSITIONS;
  s32 FIRST_NORMAL;
  s32 NORMALS;
  u8 PAD14[8];
} MorphKey8006D11C;

PORT_LAYOUT(MorphKey8006D11CLayout, sizeof(MorphKey8006D11C) == 0x1C)
PORT_P32_TYPE(MorphKey8006D11C)

// the SHAPE of an actor
typedef struct Morph8006D11C {
  u8 PAD0[8];
  // how many bits of a change are behind the point
  u8 POSITION_BITS;
  u8 NORMAL_BITS;
  u8 PADA[0x1C - 0xA];
  s32 KEY_COUNT;
  PORT_P32(MorphKey8006D11C) KEYS;
  PORT_P32(u8) POSITION_RECORDS;
  PORT_P32(u8) NORMAL_RECORDS;
} Morph8006D11C;

PORT_LAYOUT(Morph8006D11CLayout, PORT_OFFSET(Morph8006D11C, KEY_COUNT) == 0x1C && PORT_OFFSET(Morph8006D11C, NORMAL_RECORDS) == 0x28)

void ShapeMorph(void *ACTOR) {
  GNode *NODE = (GNode *)ACTOR;
  const Model8006CFD0 *MODEL = (const Model8006CFD0 *)NODE->MODEL;
  const Morph8006D11C *MORPH = (const Morph8006D11C *)NODE->SHAPE;
  const MorphKey8006D11C *AFTER = PORT_PTR(MorphKey8006D11C, MORPH->KEYS);
  const MorphKey8006D11C *BEFORE = AFTER;
  s32 COUNT = MORPH->KEY_COUNT;
  u32 BYTES = MODEL->npos * 6 + MODEL->nnrm * 3;
  f32 FRAME = NODE->FRAME;
  f32 WEIGHT;
  u32 FORMAT;
  s32 i;

  memcpy(NODE->SHAPE_POSITIONS, PORT_PTR(u8, MODEL->pos), BYTES);
  for (i = 0; i < COUNT; i++) {
    if (FRAME < (f32)AFTER->FRAME) {
      break;
    }
    BEFORE = AFTER;
    AFTER++;
  }
  FORMAT = (MORPH->POSITION_BITS << 8) | 6;
  port_gqr[2] = (FORMAT << 16) | FORMAT;
  FORMAT = (MODEL->posFrac << 8) | 7;
  port_gqr[3] = (FORMAT << 16) | FORMAT;
  WEIGHT = (FRAME - (f32)BEFORE->FRAME) / (f32)(AFTER->FRAME - BEFORE->FRAME);
  add_to_positions((u8 *)NODE->SHAPE_POSITIONS, PORT_PTR(u8, MORPH->POSITION_RECORDS) + AFTER->FIRST_POSITION * 4, AFTER->POSITIONS, WEIGHT);
  WEIGHT = lbl_803775D0 - WEIGHT;
  add_to_positions((u8 *)NODE->SHAPE_POSITIONS, PORT_PTR(u8, MORPH->POSITION_RECORDS) + BEFORE->FIRST_POSITION * 4, BEFORE->POSITIONS, WEIGHT);
  FORMAT = (MORPH->NORMAL_BITS << 8) | 6;
  port_gqr[2] = (FORMAT << 16) | FORMAT;
  port_gqr[4] = 0x07060706;
  WEIGHT = lbl_803775D0 - WEIGHT;
  add_to_normals(NODE->SHAPE_NORMALS, PORT_PTR(u8, MORPH->NORMAL_RECORDS) + AFTER->FIRST_NORMAL * 4, AFTER->NORMALS, WEIGHT);
  WEIGHT = lbl_803775D0 - WEIGHT;
  add_to_normals(NODE->SHAPE_NORMALS, PORT_PTR(u8, MORPH->NORMAL_RECORDS) + BEFORE->FIRST_NORMAL * 4, BEFORE->NORMALS, WEIGHT);
  DCFlushRange(NODE->SHAPE_POSITIONS, BYTES);
  port_gqr[2] = 0x00040004;
  port_gqr[3] = 0x00050005;
  port_gqr[4] = 0x00060006;
  port_gqr[5] = 0x00070007;
}
#endif
