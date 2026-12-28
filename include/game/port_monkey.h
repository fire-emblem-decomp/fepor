#ifndef GAME_PORT_MONKEY_H
#define GAME_PORT_MONKEY_H

// random and simple played input for long test runs, see port/src/host/port_monkey.cpp
#ifdef __cplusplus
extern "C" {
#endif
void fepor_monkey_milestone(const char *MESSAGE);
// called once per pad read, returns 1 when it set the pad and the input script is over
int fepor_monkey_poll(unsigned int FRAME);
// adds the presses of FEPOR_TEST_PRESS to the pad that was just read
void fepor_monkey_pad(struct PADStatus *PAD);
// 1 once, after the last event of FEPOR_TEST_EVENTS
int fepor_events_finished(void);
#ifdef __cplusplus
}
#endif

#endif
