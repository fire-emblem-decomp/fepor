// signed nesting counter at lbl_80375D88: AllWindowsHide raises it, AllWindowsShow lowers it, and the
// draw pass in WindowsDraw runs its object list only while it is not above zero
#ifndef GAME_WINDOWS_HIDDEN_H
#define GAME_WINDOWS_HIDDEN_H
PORT_C_BEGIN
extern s8 lbl_80375D88;
PORT_C_END
#endif
