#ifndef GAME_DEBUG_MENU_POOL_H
#define GAME_DEBUG_MENU_POOL_H

#ifdef __MWERKS__
PORT_C_BEGIN
extern char lbl_80276938[];
PORT_C_END
#define POOL_STRING80276938(OFFSET, TARGET) (lbl_80276938 + (OFFSET))
#else
#define POOL_STRING80276938(OFFSET, TARGET) (TARGET)

PORT_C_BEGIN
extern char lbl_80276938[0x2];
extern char lbl_80276940[0x5];
extern char lbl_80276A01[0x51];
extern char lbl_80276AC1[0x6ff];
PORT_C_END

#endif

#endif
