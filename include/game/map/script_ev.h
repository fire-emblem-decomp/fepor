// the event object the script event handlers (the fn_8002xxxx and fn_8010xxxx callbacks in the lbl_8028E588 style tables)
// receive: a tile position stored as two floats at 0x30 and 0x34. placeholder name, only these two fields are read
#ifndef GAME_SCRIPT_EV_H
#define GAME_SCRIPT_EV_H
typedef struct ScriptEv {
  u8 pad[0x30];
  f32 x;
  f32 y;
} ScriptEv;
#endif
