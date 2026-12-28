#ifndef FEPOR_PORT_PAD_BENCH_H
#define FEPOR_PORT_PAD_BENCH_H

// FEPOR_TEST_PAD=bench[:<kind>...] plays with up to four virtual controllers that go through SDL as real ones do: their
// buttons and axes are set on the device and SDL makes the events, port 1 stays on Auto and a rumble motor writes down what it is
// told. the kinds after bench are plugged in from the start. route steps and steps of FEPOR_TEST_PAGE (pad=<step>):
//   ct2-plug:<n>:<kind>  ct2-pull:<n>  ct2-down:<n>:<button>  ct2-up:<n>:<button>  ct2-axis:<n>:<axis>:<value>
//   ct2-flap:<n>:<kind>:<ticks>  plugs it in and pulls it all the time, every so many ticks. 0 ends it
//   ct2-key:1:<key>      a tap of a key of the keyboard, by SDL's name with _ for a space
//   ct2-use:<n>          the controller the script's own buttons are pressed on
// the names are those of FEPOR_TEST_REBIND, a trigger's value goes from 0 to 32767

#ifdef __cplusplus
extern "C" {
#endif

// before SDL lists controllers. 0 when VALUE is not a bench
int fepor_bench_init(const char *VALUE);
int fepor_bench_on(void);
int fepor_bench_step(const char *NAME, int *OK);
void fepor_bench_buttons(unsigned int MASK);
void fepor_bench_tick(void);

typedef struct {
  // what the motors of all controllers were told: starts, stops, how many run now, the strength of the last start and the longest
  // run in game ticks and in real time
  unsigned int STARTS;
  unsigned int STOPS;
  int RUNNING;
  unsigned int LOW;
  unsigned int HIGH;
  unsigned int LONGEST_TICKS;
  unsigned int LONGEST_MS;
} FeporBenchRumble;
void fepor_bench_rumble(FeporBenchRumble *OUT);

#ifdef __cplusplus
}
#endif

#endif
