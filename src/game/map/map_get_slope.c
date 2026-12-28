#include "m2c/m2c_prelude.h"
#include "game/map/map_picture_view.h"
#include "game/proto/map_route.h"
#include "game/map/map_grids.h"
#pragma force_active off
#pragma opt_propagation off
#include "game/vec3.h"
#include "game/map/map_vector_table.h"
#include "game/mtx.h"
#include "game/proto/map_functions.h"

#ifdef PORT_GAME_SDK
void PSVECCrossProduct(const Vec *, const Vec *, Vec *);
void PSVECNormalize(const Vec *, Vec *);
#endif

#include "game/map/map_literals.h"

// the normal of the half of a tile that lies between three of its corners
static inline void face(Vec *NORMAL, Vec *EDGE_A, Vec *EDGE_B, s32 X, s32 Y, s32 CORNER, s32 CORNER_A, s32 CORNER_B) {
  Vec SIDE_A;
  Vec SIDE_B;
  Vec A;
  Vec B;
  f32 HEIGHT;

  HEIGHT = ((f32 (*)(void *, s32, s32, s32))MapGetCursorCornerHeight)(&lbl_802D49F8, X, Y, CORNER);
  A = *EDGE_A;
  A.z = ((f32 (*)(void *, s32, s32, s32))MapGetCursorCornerHeight)(&lbl_802D49F8, X, Y, CORNER_A) - HEIGHT;
  SIDE_A = A;
  B = *EDGE_B;
  B.z = ((f32 (*)(void *, s32, s32, s32))MapGetCursorCornerHeight)(&lbl_802D49F8, X, Y, CORNER_B) - HEIGHT;
  SIDE_B = B;
  PSVECCrossProduct(&SIDE_A, &SIDE_B, NORMAL);
}

static inline void cross(Vec LEFT, Vec RIGHT, Vec *RESULT) {
  PSVECCrossProduct(&LEFT, &RIGHT, RESULT);
}

// the turn that lays something flat on the ground at a point
void MapGetSlope(void *MAP, f32 X, f32 Y, Mtx MATRIX) {
  Vec RIGHT;
  Vec UP;
  Vec NORMAL;
  Vec UNIT;
  Vec FIRST;
  Vec SECOND;
  Anchor80273350 *VECTORS;
  s32 TILE_X;
  s32 TILE_Y;
  f32 SUM;

  VECTORS = VECTORS_80273350;
  TILE_X = X;
  TILE_Y = Y;
  face(&FIRST, &VECTOR_80273350(VECTORS, 3), &VECTOR_80273350(VECTORS, 4), TILE_X, TILE_Y, 0, 1, 2);
  face(&SECOND, &VECTOR_80273350(VECTORS, 1), &VECTOR_80273350(VECTORS, 2), TILE_X, TILE_Y, 3, 2, 1);
  // a tile is two triangles, the point lies in the first one when its two parts of a tile are less than 1 together
  SUM = (X - (s8)TILE_X) + Y - (s8)TILE_Y;
  if (1.0f == SUM) {
    NORMAL.x = lbl_80377210 * (FIRST.x + SECOND.x);
    NORMAL.y = lbl_80377210 * (FIRST.y + SECOND.y);
    NORMAL.z = lbl_80377210 * (FIRST.z + SECOND.z);
  } else if (SUM > 1.0f) {
    NORMAL.x = SECOND.x;
    NORMAL.y = SECOND.y;
    NORMAL.z = SECOND.z;
  } else {
    NORMAL.x = FIRST.x;
    NORMAL.y = FIRST.y;
    NORMAL.z = FIRST.z;
  }
  RIGHT.x = 1.0f;
  RIGHT.y = 0.0f;
  RIGHT.z = 0.0f;
  PSVECCrossProduct(&NORMAL, &RIGHT, &UP);
  PSVECCrossProduct(&UP, &NORMAL, &RIGHT);
  PSVECNormalize(&RIGHT, &UNIT);
  MATRIX[0][0] = UNIT.x;
  MATRIX[1][0] = UNIT.y;
  MATRIX[2][0] = UNIT.z;
  PSVECNormalize(&UP, &UNIT);
  MATRIX[0][1] = UNIT.x;
  MATRIX[1][1] = UNIT.y;
  MATRIX[2][1] = UNIT.z;
  PSVECNormalize(&NORMAL, &UNIT);
  MATRIX[0][2] = UNIT.x;
  MATRIX[1][2] = UNIT.y;
  MATRIX[2][2] = UNIT.z;
  MATRIX[0][3] = MATRIX[1][3] = MATRIX[2][3] = lbl_803771F4;
}
