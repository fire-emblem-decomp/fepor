// the BattleTerrain object that TerrainNew builds (address-based name): the widget base that WidgetCreate sets up
// (Widget800DFFEC, vtable pointer at 0x40), then the three values read from the param.dbx keys roomFlag, footEffect
// and footSound
#ifndef GAME_BATTLE_TERRAIN_RECORD_H
#define GAME_BATTLE_TERRAIN_RECORD_H
#include "game/widget/widget_record.h"

#if !defined(__MWERKS__) && defined(__cplusplus)
PORT_CPP_BEGIN
struct Terrain80167050 : Widget800DFFEC {
  Terrain80167050(ResIface *SOURCE, Rec800C9A50 *CONFIG);
  Terrain80167050(ResIface *SOURCE, const StrRaw &LABEL);
  virtual ~Terrain80167050();
  virtual void v3(void *CONTEXT);
#else
typedef struct Terrain80167050 {
  Widget800DFFEC BASE;
#endif
  u8 PAD44[4];
  s32 ROOMFLAG;
  s32 FOOTEFFECT;
  s32 FOOTSOUND;
#if !defined(__MWERKS__) && defined(__cplusplus)
};
PORT_CPP_END
#else
} Terrain80167050;
#endif

#ifdef __MWERKS__
PORT_C_BEGIN
extern u8 lbl_8029DDD0[];
PORT_C_END
PORT_LAYOUT(Terrain80167050SizeCheck, sizeof(Terrain80167050) == 0x54)
#endif
#ifdef __MWERKS__
PORT_LAYOUT(Terrain80167050MemberOffsets,
  PORT_OFFSET(Terrain80167050, ROOMFLAG) == 0x48 &&
  PORT_OFFSET(Terrain80167050, FOOTEFFECT) == 0x4c &&
  PORT_OFFSET(Terrain80167050, FOOTSOUND) == 0x50)
#endif

#endif
