// .gs model bodies: module data that ModuleLoadWithFlags links, with the model's own fix-up in ModelLoadWithFlags and ModelLoad.
// a header, materials with their texture infos, joint records, three lists of mesh nodes and an optional skin header
// with its blocks. on the host the two wrappers swap every record to host order once after the link, so the slots
// hold game addresses. vertex arrays, display lists, stitching lists and the skin vertex blocks stay big-endian:
// aurora's gx reads them, and the skinning code reads and writes them big-endian
#ifndef GAME_MODEL_RECORD_H
#define GAME_MODEL_RECORD_H

// the functions other code has put on a material, 8 at most (ModelAddCallback). it's a runtime array in a game heap
// block, so the entries are host pointers and only the material's slot to it is a game address
typedef void (*Mat80068CB4Cb)(void *, uptr);
#define MATERIAL_CALLBACKS 8
PORT_P32_TYPE(Mat80068CB4Cb)
PORT_P32_TYPE(uptr)

// a material colour, four bytes as gx's GXColor. its own type so the header doesn't bring GXColor into units that
// declare their own
typedef struct MatColor8006CFD0 {
  u8 r;
  u8 g;
  u8 b;
  u8 a;
} MatColor8006CFD0;

// texture info of a material (0x1C), read by MaterialSetTexture. a material's F14 points at F6 of them, one per layer
// its flags: it is never moved, turned or stretched, and it repeats at its edges
#define TEXTURE_PLAIN 0x1
#define TEXTURE_REPEATS 0x20
typedef struct TexInfo_80068804 {
  u16 flags;
  u8 pad2[2];
  u16 idx;
  u8 pad6[2];
  f32 tx;
  f32 ty;
  f32 sx;
  f32 sy;
  f32 rot;
} TexInfo_80068804;
PORT_P32_TYPE(TexInfo_80068804)

// one material (0x20). mdl->mats is indexed by matIdx << 5. MaterialApply reads the type and the tag array,
// MaterialSetColor the colour. F6 is the number of texture layers at F14. FC and F10 are colours no reader uses
// its type: a shiny one gets the lights that make highlights. the functions that were put on it run in place of the settings
// below or behind them
#define MATERIAL_SHINY 0x1
#define MATERIAL_CALLS_INSTEAD 0x4000
#define MATERIAL_CALLS_AFTER 0x8000
typedef struct Mat80068CB4 {
  PORT_P32(char) NAME;
  u16 FLAGS;
  u8 LAYERS;
  u8 PAD7;
  MatColor8006CFD0 COLOR;
  u8 FC[4];
  u8 F10[4];
  PORT_P32(TexInfo_80068804) TEXTURES;
  PORT_P32(Mat80068CB4Cb) CALLBACKS;
  u8 PAD1C[4];
} Mat80068CB4;
PORT_P32_TYPE(Mat80068CB4)

// a joint record (0x24), what a mesh node's joint slot points at. no reader uses it past the link, the six words are
// floats on every model and bytes 0x1C to 0x23 are left as they are
typedef struct Joint8006CFD0 {
  PORT_P32(char) name;
  f32 box[6];
  u8 pad1C[8];
} Joint8006CFD0;
PORT_P32_TYPE(Joint8006CFD0)

// a mesh node (0x20), one of the draw list nodes ShapeListDraw walks. flags 2 marks a stitched mesh, whose bones slot
// is a byte list: 0x10, a count, then that many joint indices (ShapeLoadStitching)
typedef struct Mesh803755A4 Mesh803755A4;
PORT_P32_TYPE(Mesh803755A4)
// the flags of a mesh. the vertices of a skinned one are worked out by SkinUpdate, a stitched one has a matrix for each joint
// in its bones
#define MESH_SKINNED 0x1
#define MESH_STITCHED 0x2
// it has the material of the mesh before it
#define MESH_SAME_MATERIAL 0x4
#define MESH_NO_LIGHT 0x8
// what it changes about its pass: no fog, adds its colour, takes its colour away from what is behind it, and always in front
#define MESH_NO_FOG 0x20
#define MESH_ADDS_LIGHT 0x40
#define MESH_DARKENS 0x80
#define MESH_IN_FRONT 0x100
#define MESH_CHANGES_CHIP 0x1E0
// one light all over
#define MESH_FLAT_LIGHT 0x200
#define MESH_HIDDEN 0x400
// drawn for an actor with NODE_MARKED_MESHES_ONLY too
#define MESH_MARKED 0x8000
// which sides of its triangles show
#define MESH_SIDES 0x1800
#define MESH_HIDES_FRONT 0x800
#define MESH_HIDES_BACK 0x1000
#define MESH_SHOWS_BOTH 0x1800
// what each vertex has, the fmt of a mesh
#define VERTEX_MATRIX 0x1
#define VERTEX_POSITION 0x200
#define VERTEX_NORMAL 0x400
#define VERTEX_NORMAL_MAP 0x800
#define VERTEX_COLOR 0x1000
#define VERTEX_TEXTURE_0 0x4000
#define VERTEX_TEXTURE_1 0x8000
#define VERTEX_TEXTURE_2 0x10000
#define VERTEX_TEXTURE_3 0x20000
#define VERTEX_ALPHA 0x400000
// the same word says how a mesh turns to the camera: all of it or around its upright axis only, before or after its joint has
// turned it
#define MESH_TURNS 0xE0000000
#define MESH_TURNS_FREELY 0x20000000
#define MESH_TURNS_UPRIGHT 0x40000000
#define MESH_TURNS_FREELY_FIRST 0x60000000
#define MESH_TURNS_UPRIGHT_FIRST 0x80000000
struct Mesh803755A4 {
  PORT_P32(Joint8006CFD0) joint;
  PORT_P32(Mesh803755A4) next;
  u16 flags;
  s16 MATERIAL;
  s16 JOINT_INDEX;
  s16 MATRIX;
  u32 FORMAT;
  PORT_P32(void) dl;
  u32 dlSize;
  PORT_P32(u8) bones;
};

// one skin block (0x18): up to four joint indices and their weights for SkinBlendMatrices, then the vertex run it covers.
// off is from the skin header's base, size is in bytes, lc is the run's offset in the locked cache buffer, npos and
// nnrm are the counts SkinMoveVertices and SkinMoveNormals transform
typedef struct SkinEnt8006D534 {
  u16 bone[4];
  u8 weight[4];
  s32 off;
  u16 size;
  u8 lc;
  u8 nbone;
  u16 npos;
  u16 nnrm;
} SkinEnt8006D534;
PORT_P32_TYPE(SkinEnt8006D534)

// the skin header (0x10) at the model's skin slot. ents and base are offsets from the header in the file, which the
// wrappers' fix-up turns into game addresses. nverts is the vertex count of the skinned output, frac the fraction
// bits of its positions
typedef struct SkinHdr8006D534 {
  PORT_P32(SkinEnt8006D534) ents;
  PORT_P32(u8) base;
  s16 nents;
  s16 nverts;
  u8 frac;
  u8 padD[3];
} SkinHdr8006D534;
PORT_P32_TYPE(SkinHdr8006D534)

// one vertex of the skinned output, a position and a normal as halfwords
typedef struct SkinVertex8006D534 {
  s16 POS[3];
  s16 NRM[3];
} SkinVertex8006D534;
PORT_LAYOUT(SkinVertex8006D534Size, sizeof(SkinVertex8006D534) == 0xC)

// the model header (0x60), what ModelLoad returns. pos, nrm, uv and clr are the gx vertex arrays, lists the three
// draw lists ShapeListDraw takes by index. joints is 0xFFFFFFFF in the six models with no joints
typedef struct Model8006CFD0 {
  PORT_P32(char) name;
  u32 f4;
  u32 f8;
  f32 box[6];
  PORT_P32(u8) pos;
  PORT_P32(u8) nrm;
  PORT_P32(u8) uv;
  PORT_P32(u8) clr;
  PORT_P32(Mat80068CB4) mats;
  PORT_P32(Joint8006CFD0) joints;
  PORT_P32(Mesh803755A4) lists[3];
  PORT_P32(SkinHdr8006D534) skin;
  u16 npos;
  u16 nnrm;
  u16 nuv;
  u16 nclr;
  u16 nmats;
  u16 njoints;
  u8 f58[4];
  u8 posFrac;
  u8 nrmFrac;
  u8 uvFrac;
  u8 pad5F;
} Model8006CFD0;
PORT_P32_TYPE(Model8006CFD0)

PORT_DISC_CHECK(sizeof(TexInfo_80068804) == 0x1C && PORT_OFFSET(TexInfo_80068804, rot) == 0x18 &&
  sizeof(Mat80068CB4) == 0x20 && PORT_OFFSET(Mat80068CB4, COLOR) == 8 && PORT_OFFSET(Mat80068CB4, TEXTURES) == 0x14 &&
  PORT_OFFSET(Mat80068CB4, CALLBACKS) == 0x18 && sizeof(Joint8006CFD0) == 0x24 &&
  sizeof(Mesh803755A4) == 0x20 && PORT_OFFSET(Mesh803755A4, MATRIX) == 0xE && PORT_OFFSET(Mesh803755A4, dlSize) == 0x18 &&
  sizeof(SkinEnt8006D534) == 0x18 && PORT_OFFSET(SkinEnt8006D534, off) == 0xC && PORT_OFFSET(SkinEnt8006D534, nnrm) == 0x16 &&
  sizeof(SkinHdr8006D534) == 0x10 && PORT_OFFSET(SkinHdr8006D534, frac) == 0xC &&
  sizeof(Model8006CFD0) == 0x60 && PORT_OFFSET(Model8006CFD0, pos) == 0x24 && PORT_OFFSET(Model8006CFD0, skin) == 0x48 &&
  PORT_OFFSET(Model8006CFD0, nmats) == 0x54 && PORT_OFFSET(Model8006CFD0, posFrac) == 0x5C)
PORT_LAYOUT(Mat80068CB4SizeCheck,
  (sizeof(Mat80068CB4) == 0x20 && PORT_OFFSET(Mat80068CB4, COLOR) == 8 && PORT_OFFSET(Mat80068CB4, CALLBACKS) == 0x18))

// port disc records: MatColor8006CFD0 TexInfo_80068804 Mat80068CB4 Joint8006CFD0 Mesh803755A4 SkinEnt8006D534 SkinHdr8006D534 Model8006CFD0
// port disc swap begin (generated by tools/port_disc.py, don't edit)
#ifndef __MWERKS__
static inline void port_swap_MatColor8006CFD0(MatColor8006CFD0 *R) {
}
static inline void port_swap_TexInfo_80068804(TexInfo_80068804 *R) {
  PORT_SWAP(R->flags);
  PORT_SWAP(R->idx);
  PORT_SWAP(R->tx);
  PORT_SWAP(R->ty);
  PORT_SWAP(R->sx);
  PORT_SWAP(R->sy);
  PORT_SWAP(R->rot);
}
static inline void port_swap_Mat80068CB4(Mat80068CB4 *R) {
  PORT_SWAP(R->NAME);
  PORT_SWAP(R->FLAGS);
  port_swap_MatColor8006CFD0(&R->COLOR);
  PORT_SWAP(R->TEXTURES);
  PORT_SWAP(R->CALLBACKS);
}
static inline void port_swap_Joint8006CFD0(Joint8006CFD0 *R) {
  PORT_SWAP(R->name);
  PORT_SWAP_ARRAY(R->box);
}
static inline void port_swap_Mesh803755A4(Mesh803755A4 *R) {
  PORT_SWAP(R->joint);
  PORT_SWAP(R->next);
  PORT_SWAP(R->flags);
  PORT_SWAP(R->MATERIAL);
  PORT_SWAP(R->JOINT_INDEX);
  PORT_SWAP(R->MATRIX);
  PORT_SWAP(R->FORMAT);
  PORT_SWAP(R->dl);
  PORT_SWAP(R->dlSize);
  PORT_SWAP(R->bones);
}
static inline void port_swap_SkinEnt8006D534(SkinEnt8006D534 *R) {
  PORT_SWAP_ARRAY(R->bone);
  PORT_SWAP(R->off);
  PORT_SWAP(R->size);
  PORT_SWAP(R->npos);
  PORT_SWAP(R->nnrm);
}
static inline void port_swap_SkinHdr8006D534(SkinHdr8006D534 *R) {
  PORT_SWAP(R->ents);
  PORT_SWAP(R->base);
  PORT_SWAP(R->nents);
  PORT_SWAP(R->nverts);
}
static inline void port_swap_Model8006CFD0(Model8006CFD0 *R) {
  PORT_SWAP(R->name);
  PORT_SWAP(R->f4);
  PORT_SWAP(R->f8);
  PORT_SWAP_ARRAY(R->box);
  PORT_SWAP(R->pos);
  PORT_SWAP(R->nrm);
  PORT_SWAP(R->uv);
  PORT_SWAP(R->clr);
  PORT_SWAP(R->mats);
  PORT_SWAP(R->joints);
  PORT_SWAP_ARRAY(R->lists);
  PORT_SWAP(R->skin);
  PORT_SWAP(R->npos);
  PORT_SWAP(R->nnrm);
  PORT_SWAP(R->nuv);
  PORT_SWAP(R->nclr);
  PORT_SWAP(R->nmats);
  PORT_SWAP(R->njoints);
}
#endif
// port disc swap end

#ifndef __MWERKS__
// the host half of the wrappers' fix-up, once after the link: every record to host order, then the skin header's two
// offsets to game addresses as the mwcc fix-up does. each slot is followed only once its record is in host order.
// no model on the disc shares a texture layer or a mesh node between two owners, so each record is swapped once
static inline void port_fix_Model8006CFD0(Model8006CFD0 *M) {
  Mat80068CB4 *MAT;
  TexInfo_80068804 *TEX;
  Mesh803755A4 *ME;
  SkinHdr8006D534 *S;
  SkinEnt8006D534 *E;
  s32 I;
  s32 L;

  port_swap_Model8006CFD0(M);
  MAT = PORT_PTR(Mat80068CB4, M->mats);
  for (I = 0; I < M->nmats; I++) {
    port_swap_Mat80068CB4(&MAT[I]);
    TEX = PORT_PTR(TexInfo_80068804, MAT[I].TEXTURES);
    for (L = 0; TEX != NULL && L < MAT[I].LAYERS; L++) port_swap_TexInfo_80068804(&TEX[L]);
  }
  for (I = 0; I < M->njoints; I++) port_swap_Joint8006CFD0(&PORT_PTR(Joint8006CFD0, M->joints)[I]);
  for (L = 0; L < 3; L++) {
    for (ME = PORT_PTR(Mesh803755A4, M->lists[L]); ME != NULL; ME = PORT_PTR(Mesh803755A4, ME->next)) {
      port_swap_Mesh803755A4(ME);
    }
  }
  S = PORT_PTR(SkinHdr8006D534, M->skin);
  if (S != NULL) {
    port_swap_SkinHdr8006D534(S);
    PORT_P32_WORD(S->ents) += port_addr32(S);
    PORT_P32_WORD(S->base) += port_addr32(S);
    E = PORT_PTR(SkinEnt8006D534, S->ents);
    for (I = 0; I < S->nents; I++) port_swap_SkinEnt8006D534(&E[I]);
  }
}
#endif

#endif
