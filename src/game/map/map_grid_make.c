#include "m2c/m2c_prelude.h"
#include "game/gx_fifo.h"
#include "game/gx_batch.h"
#include "game/port_interp.h"
#ifdef FEPOR_RUNTIME
// aurora keeps one display list at a time, so the frame recording ends where the game builds its own
#define GXBeginDisplayList(LIST, SIZE) fepor_interp_game_dl_begin(LIST, SIZE)
#endif
#include "game/map/map_pool.h"

#include "game/map/map_strings.h"
#include "game/proto/debug_functions.h"
#include "game/proto/map_route.h"
#include "game/proto/arena.h"
#include "game/map/map_grids.h"
#include "game/map/current_map.h"
#include "game/proto/map_functions.h"
#pragma force_active off
#include "game/ppcwgpipe.h"
#ifndef PORT_AURORA
#define GXWGFifo (*(volatile PPCWGPipe *)0xCC008000)
#endif

#ifdef PORT_GAME_SDK
void DCFlushRange(void *p, u32 n);
void DCInvalidateRange(void *p, u32 n);
void GXBegin(s32 type, s32 fmt, u16 n);
void GXBeginDisplayList(void *p, u32 n);
u32 GXEndDisplayList(void);
void *memcpy(void *d, const void *s, u32 n);
#endif
extern const f32 lbl_80377268;

typedef void *(*AllocateWords)(s32, const char *, s32);

static inline void vtx(s32 X, s32 Y, s32 TILE_X, s32 TILE_Y, s32 CORNER) {
  f32 Z = MapGetCursorCornerHeight(&lbl_802D49F8, (s8)TILE_X, (s8)TILE_Y, CORNER);
  GXPosition3f32((f32)X, (f32)Y, Z);
}

#pragma use_lmw_stmw on
#pragma opt_common_subs off
#pragma opt_loop_invariants off
// makes the display list of the grid: a line around every tile a unit can stand on
void MapGridMake(Obj8037554C *MAP) {
  u8 *SIDES;
  u8 *FIRST_ROW;
  u8 *SIDE;
  u8 *SIDE_ABOVE;
  Map802D49F8 *ROW;
  void *LIST;
  u32 SIZE;
  u8 *ROW_CURSOR;
  s32 X;
  s32 Y;
  s32 BORDER;

  BORDER = MAP->BORDER;
  SIDES = ((AllocateWords)ArenaAllocForFile)(-0x4000, (const char *)((uptr)MAP_STRING(EMPTY)), 0);
  FIRST_ROW = SIDES + (BORDER << 7);
  {
    ROW_CURSOR = FIRST_ROW;
    for (Y = BORDER; Y < MAP->H - BORDER; Y++) {
      SIDE = ROW_CURSOR + BORDER;
      SIDE_ABOVE = (u8 *)((uptr)SIDES + ((u32)(Y - 1) << 7) + (u32)BORDER);
      ROW = (Map802D49F8 *)((u8 *)&lbl_802D49F8 + ((s8)Y * MAP802D49F8_STRIDE));
      for (X = BORDER; X < MAP->W - BORDER; X++) {
        *SIDE = 0;
        switch (ROW->terrain[(s8)X]) {
        // nobody can stand there
        case 0:
        case 4:
        case 0xB:
        case 0x1D:
        case 0x45:
        case 0x46:
        case 0x47:
        case 0x48:
          break;
        default:
          // the lines at the right and below always. those at the left and above only without a neighbour that has drawn
          // them, or where the ground makes a step
          *SIDE = STEP_RIGHT | STEP_DOWN;
          if (X == BORDER) {
            *SIDE |= STEP_LEFT;
          } else if (SIDE[-1] == 0) {
            *SIDE |= STEP_LEFT;
          } else {
            f32 HEIGHT_0 = MapGetCursorCornerHeight(&lbl_802D49F8, (s8)(X - 1), (s8)Y, 1);
            f32 STEP_0 = MapGetCursorCornerHeight(&lbl_802D49F8, (s8)X, (s8)Y, 0) - HEIGHT_0;
            f32 HEIGHT_1 = MapGetCursorCornerHeight(&lbl_802D49F8, (s8)(X - 1), (s8)Y, 3);
            f32 STEP_1 = MapGetCursorCornerHeight(&lbl_802D49F8, (s8)X, (s8)Y, 2) - HEIGHT_1;
            if (STEP_0 * STEP_0 + STEP_1 * STEP_1 >= lbl_80377268) {
              *SIDE |= STEP_LEFT;
            }
          }
          if (Y == BORDER) {
            *SIDE |= STEP_UP;
          } else if (*SIDE_ABOVE == 0) {
            *SIDE |= STEP_UP;
          } else {
            f32 HEIGHT_0 = MapGetCursorCornerHeight(&lbl_802D49F8, (s8)X, (s8)(Y - 1), 2);
            f32 STEP_0 = MapGetCursorCornerHeight(&lbl_802D49F8, (s8)X, (s8)Y, 0) - HEIGHT_0;
            f32 HEIGHT_1 = MapGetCursorCornerHeight(&lbl_802D49F8, (s8)X, (s8)(Y - 1), 3);
            f32 STEP_1 = MapGetCursorCornerHeight(&lbl_802D49F8, (s8)X, (s8)Y, 1) - HEIGHT_1;
            if (STEP_0 * STEP_0 + STEP_1 * STEP_1 >= lbl_80377268) {
              *SIDE |= STEP_UP;
            }
          }
          break;
        }
        SIDE++;
        SIDE_ABOVE++;
      }
      ROW_CURSOR += 0x80;
    }
  }
  LIST = ((AllocateWords)ArenaAllocForFile)(-0x40000, (const char *)((uptr)MAP_STRING(EMPTY)), 0);
  DCInvalidateRange(LIST, 0x40000);
  GXBeginDisplayList(LIST, 0x40000);
  for (Y = BORDER; Y < MAP->H - BORDER; Y++) {
    SIDE = FIRST_ROW + BORDER;
    for (X = BORDER; X < MAP->W - BORDER; X++) {
      if (*SIDE != 0) {
        switch (*SIDE) {
        case STEP_RIGHT | STEP_DOWN:
          GXBegin(0xB0, 0, 3);
          vtx(X + 1, Y, X, Y, 1);
          vtx(X + 1, Y + 1, X, Y, 3);
          vtx(X, Y + 1, X, Y, 2);
          GX_BATCH_END();
          break;
        case STEP_RIGHT | STEP_DOWN | STEP_LEFT:
          GXBegin(0xB0, 0, 4);
          vtx(X + 1, Y, X, Y, 1);
          vtx(X + 1, Y + 1, X, Y, 3);
          vtx(X, Y + 1, X, Y, 2);
          vtx(X, Y, X, Y, 0);
          GX_BATCH_END();
          break;
        case STEP_RIGHT | STEP_DOWN | STEP_UP:
          GXBegin(0xB0, 0, 4);
          vtx(X, Y, X, Y, 0);
          vtx(X + 1, Y, X, Y, 1);
          vtx(X + 1, Y + 1, X, Y, 3);
          vtx(X, Y + 1, X, Y, 2);
          GX_BATCH_END();
          break;
        case STEP_RIGHT | STEP_DOWN | STEP_LEFT | STEP_UP:
          GXBegin(0xB0, 0, 5);
          vtx(X, Y, X, Y, 0);
          vtx(X + 1, Y, X, Y, 1);
          vtx(X + 1, Y + 1, X, Y, 3);
          vtx(X, Y + 1, X, Y, 2);
          vtx(X, Y, X, Y, 0);
          GX_BATCH_END();
          break;
        }
      }
      SIDE++;
    }
    FIRST_ROW += 0x80;
  }
  SIZE = GXEndDisplayList();
  if (MAP->GRID != NULL) {
    ArenaFree(MAP->GRID);
    MAP->GRID = NULL;
  }
  MAP->GRID = ((AllocateWords)ArenaAlloc)((s32)SIZE, (const char *)((uptr)MAP_STRING(EMPTY)), 0);
  MAP->GRID_SIZE = SIZE;
  DCFlushRange(MAP->GRID, SIZE);
  memcpy(MAP->GRID, LIST, SIZE);
  DCFlushRange(MAP->GRID, SIZE);
  ArenaFree(LIST);
  ArenaFree(SIDES);
  DebugPrint((const char *)((uptr)MAP_STRING(LOG_GRID_SIZE)), MAP->GRID_SIZE);
}
