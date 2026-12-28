#ifdef __MWERKS__
#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#pragma cplusplus on

struct Visitor800F61BC {
  virtual void visit(Unit802BB9C4 *);
};

struct TileVisitor800F61BC : Visitor800F61BC {
  u8 PAD4[4];
  s8 X;
  s8 Y;
};

extern "C" {
void MapVisitUnitsAround(TileVisitor800F61BC *, s8, s8);

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  return ID ? &lbl_802BB9C4[ID - 1] : 0;
}

// takes the unit on a tile and those next to it
void AiBlastVisitTile(TileVisitor800F61BC *COLLECTOR, s8 X, s8 Y) {
  u8 ID;
  COLLECTOR->X = X;
  COLLECTOR->Y = Y;
  ID = lbl_802D49F8.units[X + Y * 0x40];
  if (ID != 0) {
    COLLECTOR->visit(unit_by_id(ID));
  }
  MapVisitUnitsAround(COLLECTOR, X, Y);
}
}
#endif
