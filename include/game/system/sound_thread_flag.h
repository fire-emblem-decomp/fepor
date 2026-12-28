#ifndef GAME_SOUND_THREAD_FLAG_H
#define GAME_SOUND_THREAD_FLAG_H

// cleared at startup, set to 1 by the SoundThread thread, polled by SoundWaitLoaded
extern u8 lbl_80375458;
// the OSThread of the main thread, saved by game_main.c so the SoundThread thread can suspend and resume it
extern void *lbl_80375454;
// cleared in map_camera.c and map_cursor.c, set to 1 by map_cursor.c, tested by map_camera.c
PORT_C_BEGIN
extern u8 MapCursorIsFast;
PORT_C_END
#endif
