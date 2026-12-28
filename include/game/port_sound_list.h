#ifndef FEPOR_PORT_SOUND_LIST_H
#define FEPOR_PORT_SOUND_LIST_H

#ifdef __cplusplus
extern "C" {
#endif

// plays the sounds of the file FEPOR_SOUND_LIST names one after the other, through the game's own entry points.
// each sound can then be compared alone with the original
// the input script's SOUND_LIST starts it, returns 0 when there is no list
int fepor_sound_list_start(void);
// once per input poll. returns 1 at the poll that finds the list done
int fepor_sound_list_poll(void);

#ifdef __cplusplus
}
#endif

#endif
