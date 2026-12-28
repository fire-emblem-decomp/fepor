#ifndef GAME_KOUHO_OWNER_RECORD_H
#define GAME_KOUHO_OWNER_RECORD_H

// the owner of a target selector (Obj8002F0B0) as its static object is stored
typedef struct {
  s32 TICKS;
  void *VT;
  u8 PAD8[4];
} KouhoOwner802FA28C;
PORT_LAYOUT(KouhoOwner802FA28C_layout_check, sizeof(KouhoOwner802FA28C) == 0xC &&
  PORT_OFFSET(KouhoOwner802FA28C, TICKS) == 0 && PORT_OFFSET(KouhoOwner802FA28C, VT) == 4)

PORT_C_BEGIN
extern KouhoOwner802FA28C lbl_802FA28C;
PORT_C_END

#endif
