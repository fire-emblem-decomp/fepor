// table of eight live effect object slots at 0x8031C700, indexed by the slot byte at +0x40 of each object
// each file views the entries as its own object record, so the shared type is untyped pointers
#ifndef GAME_FACE_SLOTS_H
#define GAME_FACE_SLOTS_H

PORT_C_BEGIN
extern void *lbl_8031C700[8];
PORT_C_END

#endif
