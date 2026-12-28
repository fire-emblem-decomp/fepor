#ifndef GAME_DEBUG_SUPPORT_TABLES_H
#define GAME_DEBUG_SUPPORT_TABLES_H

typedef struct SupportOrder80276898 {
  s32 v[16];
} SupportOrder80276898;

#ifndef __MWERKS__
typedef struct SupportLabels802768D8 {
  char *labels[21];
  u8 colors[3][3];
} SupportLabels802768D8;
#endif

PORT_C_BEGIN
extern const SupportOrder80276898 lbl_80276898;
#ifndef __MWERKS__
extern char *lbl_80276828[28];
extern SupportLabels802768D8 lbl_802768D8;
#endif
PORT_C_END
#endif
