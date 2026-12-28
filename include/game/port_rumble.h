#ifndef FEPOR_PORT_RUMBLE_H
#define FEPOR_PORT_RUMBLE_H

// the rumble motor of a real controller. the game starts it for 4, 8 or 16 pad reads and counts them down itself (PadRumble and
// PadUpdate), and Aurora passes both on to SDL. what the console never had is added in port/src/host/port_rumble.cpp: an end that
// doesn't need the game's count, and no rumble on a controller that nobody holds

#ifndef __MWERKS__
#ifdef __cplusplus
extern "C" {
#endif
// 0 when the player has no controller in hand: the keyboard was used last, or the window is not the focused one
int fepor_rumble_wanted(void);
// after the game started the motor for READS pad reads
void fepor_rumble_started(int READS);
// ends the motor of every controller now. returns 1 when one was running
int fepor_rumble_stop(void);
#ifdef __cplusplus
}
#endif
#endif

#ifdef FEPOR_RUNTIME
#define PORT_RUMBLE_WANTED() fepor_rumble_wanted()
#define PORT_RUMBLE_STARTED(READS) fepor_rumble_started(READS)
#else
#define PORT_RUMBLE_WANTED() 1
#define PORT_RUMBLE_STARTED(READS)
#endif

#endif
