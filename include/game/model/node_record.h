#ifndef GAME_NODE_RECORD_H
#define GAME_NODE_RECORD_H

#include "game/mtx.h"
#include "game/model/skeleton_file.h"
// the skeleton a node and its children use
typedef Hdr_800655F0 GInfo;
#include "game/rgba8.h"
// the position, rotation and scale vectors that the particle draw (ParticlesDraw) reads where a plain node keeps its matrix
typedef struct GNodeTrs {
  f32 T[3];
  f32 R[3];
  f32 S[3];
} GNodeTrs;

// bits of a node's flags with a known meaning
// GActorCreate made it, its memory goes with it
#define NODE_ALLOCATED 0x4
// its animation stands at its end
#define NODE_ENDED 0x10
#define NODE_TRANSLUCENT 0x20
#define NODE_PAUSED 0x40
// from MOTION_KEY_HOLD_END on it goes back to MOTION_KEY_HOLD, again and again
#define NODE_REPEATS_PART 0x80
// it starts over or stops at the end, whatever the file of the animation says
#define NODE_LOOPS 0x100
#define NODE_PLAYS_ONCE 0x200
#define NODE_UNLIT 0x400
// adds its light to what is behind it
#define NODE_ADDS_LIGHT 0x800
// its matrix mirrors it, so the other side of each triangle faces the camera
#define NODE_MIRRORED 0x1000
#define NODE_NO_TEXTURES 0x2000
// only covers what is behind it, nothing of it shows
#define NODE_DEPTH_ONLY 0x4000
// leaves OPAQUE_ALPHA in the alpha of the picture, for effects that go over it later
#define NODE_WRITES_ALPHA 0x8000
#define NODE_NO_BLEND 0x10000
// without the functions on its materials
#define NODE_NO_CALLBACKS 0x20000
// the mist of the map doesn't reach it
#define NODE_NO_MIST 0x40000
// all of its parts are drawn in one pass (DrawPass)
#define NODE_ALL_OPAQUE 0x80000
#define NODE_ALL_CUTOUT 0x100000
#define NODE_ALL_TRANSLUCENT 0x200000
// only its meshes with MESH_MARKED
#define NODE_MARKED_MESHES_ONLY 0x400000
// one of the copies of the whole model that follow it (ActorSetAfterimages)
#define NODE_AFTERIMAGE 0x800000
#define NODE_SETS_EVERY_MATERIAL (NODE_MARKED_MESHES_ONLY | NODE_AFTERIMAGE)
// half as much more light that comes from everywhere
#define NODE_BRIGHTER 0x01000000
// how it goes with what is there already: always in front, only where it is behind something, everywhere but at the same depth,
// as usual without covering later things, as usual, and first its depth and then its colours
#define NODE_DEPTH_MODE 0x70000000
#define NODE_DEPTH_IGNORED 0x10000000
#define NODE_DEPTH_BEHIND 0x20000000
#define NODE_DEPTH_OTHER 0x30000000
#define NODE_DEPTH_NOT_WRITTEN 0x40000000
#define NODE_DEPTH_WRITTEN 0x50000000
#define NODE_DEPTH_FIRST 0x60000000
// RENDER_CALLBACK runs in front of its draws and behind them
#define NODE_HAS_CALLBACK 0x80000000
// the flags that ActorBeginPass has something to do for
#define NODE_CHANGES_CHIP (NODE_HAS_CALLBACK | NODE_DEPTH_MODE | NODE_ALL_TRANSLUCENT | NODE_NO_MIST | NODE_NO_BLEND | NODE_WRITES_ALPHA | \
  NODE_DEPTH_ONLY | NODE_ADDS_LIGHT | NODE_TRANSLUCENT)

// what a node's pose is made of (ORDER): a position, a size and angles around the axes in this order, or one of the others
enum PoseType {
  POSE_XYZ = 1,
  POSE_YZX,
  POSE_ZXY,
  POSE_XZY,
  POSE_YXZ,
  POSE_ZYX,
  POSE_MATRIX,
  POSE_QUATERNION
};

typedef struct GNode {
  u32 flags;
  struct GNode *parent;
  Rgba8 col;
  u32 ORDER;
  union {
    Mtx m10;
    GNodeTrs TRS;
  };
  // what it doesn't have itself is its parent's: the skeleton, the animation, the model and the textures
  GInfo *SKELETON;
  void *ANIMATION;
  void *MODEL;
  struct ResFixHdr *TEXTURES;
  void *SHAPE;
  void *PARTICLES;
  // where the animation is, and by how much it goes on every tick
  f32 FRAME;
  f32 SPEED;
  Mtx *MATRICES;
  Mtx *SKIN_MATRICES;
  void *SKIN_VERTICES;
  void *SHAPE_POSITIONS;
  u8 *SHAPE_NORMALS;
  struct GNode *CHILD;
  f32 WEIGHT;
  // the marks of the frame it is at, 0xFFFF for none
  u16 MARKS[4];
  union {
    u8 PAD84[3];
    // the alpha for NODE_WRITES_ALPHA, a bit for each light that shines on it, and the light whose AMBIENT it has
    struct { u8 OPAQUE_ALPHA; u8 LIGHT_MASK; u8 LIGHT; };
  };
  // the layer it is drawn in, 0 to 4
  u8 LAYER;
  Rgba8 base;
  struct GNode *next;
#ifdef __MWERKS__
  s32 f90;
#else
  sptr f90;
#endif
  void (*RENDER_CALLBACK)(struct GNode *, s32);
  u8 PAD98[8];
} GNode;

#define GNODE_OFF(F) PORT_OFFSET(GNode, F)
PORT_LAYOUT(GNodeSizeCheck,
  (sizeof(GNode) == 0xA0 && GNODE_OFF(flags) == 0 && GNODE_OFF(col) == 8 &&
  GNODE_OFF(SKELETON) == 0x40 && GNODE_OFF(ANIMATION) == 0x44 && GNODE_OFF(PARTICLES) == 0x54 &&
  GNODE_OFF(MATRICES) == 0x60 && GNODE_OFF(SKIN_VERTICES) == 0x68 && GNODE_OFF(SHAPE_NORMALS) == 0x70 &&
  GNODE_OFF(CHILD) == 0x74 && GNODE_OFF(MARKS) == 0x7C &&
  GNODE_OFF(LAYER) == 0x87 && GNODE_OFF(next) == 0x8C && GNODE_OFF(RENDER_CALLBACK) == 0x94))

#endif
