// 0x20 byte result of the config lookup TexDbFind (a name buffer that also reads as an int or a float)
#ifndef GAME_CFG_VAL_H
#define GAME_CFG_VAL_H
typedef union CfgVal {
  char s[0x20];
  s32 w[8];
  s16 h[16];
  f32 fs[8];
  s32 i;
  f32 f;
} CfgVal;
#endif
