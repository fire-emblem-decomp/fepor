#ifndef GAME_EMPTY_ITEM_FLAGS_H
#define GAME_EMPTY_ITEM_FLAGS_H

PORT_C_BEGIN
extern s8 lbl_803754C0;
extern s32 lbl_803754C8;
extern s32 lbl_803754CC;
// the item flags of an empty slot are eight bytes. dtk splits them into lbl_803754C8 and lbl_803754CC, which a host may
// place apart, so there one zero of the full size stands for both
#ifdef __MWERKS__
#define EMPTY_ITEM_FLAGS ((u64 *)&lbl_803754C8)
#else
extern u64 port_empty_item_flags;
#define EMPTY_ITEM_FLAGS (&port_empty_item_flags)
#endif
PORT_C_END

#endif
