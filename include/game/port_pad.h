#ifndef FEPOR_PORT_PAD_H
#define FEPOR_PORT_PAD_H

// what makes a controller of today read like the GameCube's (port/src/host/port_pad.cpp)

#include <dolphin/pad.h>

#ifdef __cplusplus
extern "C" {
#endif

// in the place of PADClamp. Aurora stretches its clamp over the 127 steps of a full stick, so half of a push did less than on the
// console and a worn stick never reached the full speed of the cursor. here a full push is 100, what a GameCube stick gives, and the
// clamp is the SDK's own (libs/dolphin/src/pad/Padclamp.c)
void fepor_pad_clamp(PADStatus *STATUS);

// after fepor_controls_init: on Automatic, port 1 goes to the controller whose button is pressed, once the one before was left alone
void fepor_pad_init(void);
// once per game tick, and once per frame of the port's own page
void fepor_pad_tick(void);
// how often port 1 went to another controller that way
unsigned int fepor_pad_switches(void);

#ifdef __cplusplus
}
#endif

#endif
