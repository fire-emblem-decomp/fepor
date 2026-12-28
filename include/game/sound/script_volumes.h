// sound volume bytes (0 to 100, inferred from the 0x64 and 100 stores and the percent scaling) set by the fades
// in sound_manager.c. 80375DA6 is a byte that setup code clears and sound_manager.c adds to a stream field
#ifndef GAME_SCRIPT_VOLUMES_H
#define GAME_SCRIPT_VOLUMES_H
PORT_C_BEGIN
extern u8 BGM_SCRIPT_VOLUME;
PORT_C_END
PORT_C_BEGIN
extern u8 ENV_SCRIPT_VOLUME;
PORT_C_END
PORT_C_BEGIN
extern u8 MAP_REVERB;
PORT_C_END
#endif
