// the unit lists at lbl_802D4744: eight doubly linked lists of units (UnitFaction in unit_ids.h names them), each a first
// unit, a last unit and the group kind byte that ForceAddUnit and
// ForceAddUnitFirst switch on. units link through PREV and NEXT at 0x180 and 0x184, NEXT leads from first towards last (ForceAddUnit appends at last, ForceAddUnitFirst prepends at first). the symbol is 0x64 bytes, the last four are unused
#ifndef GAME_UNIT_LISTS_H
#define GAME_UNIT_LISTS_H
typedef struct UnitList802D4744 {
  void *first;
  void *last;
  union {
    u8 kind;
    u8 FACTION;
    u8 id;
  };
  u8 pad9[3];
} UnitList802D4744;

// layout check, a negative array size is a compile error
PORT_LAYOUT(UnitList802D4744_layout_check,
  (sizeof(UnitList802D4744) == 0xC && PORT_OFFSET(UnitList802D4744, kind) == 8))

PORT_C_BEGIN
extern UnitList802D4744 lbl_802D4744[8];
PORT_C_END
#endif
