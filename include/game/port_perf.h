#ifndef FEPOR_PORT_PERF_H
#define FEPOR_PORT_PERF_H

#ifdef __cplusplus
extern "C" {
#endif

// where the window thread's wall time goes. FEPOR_PERF_OUT=<prefix> writes <prefix>frames.tsv, marks.tsv, disc.tsv and
// threads.tsv, FEPOR_PERF_SAMPLE=<microseconds> adds samples.tsv, stacks of every thread at that interval
enum FeporPerfPhase {
  FEPOR_PERF_GAME,
  FEPOR_PERF_BEGIN,
  FEPOR_PERF_END,
  FEPOR_PERF_UI,
  FEPOR_PERF_HOST,
  FEPOR_PERF_SLEEP,
  FEPOR_PERF_DISC,
  FEPOR_PERF_TURNS,
  FEPOR_PERF_PUMP,
  FEPOR_PERF_PHASES
};

extern int fepor_perf_on;

void fepor_perf_init(void);
// time since the last call counts for the phase that was set then. window thread only
void fepor_perf_phase_set(int PHASE);
void fepor_perf_frame_end(unsigned int FRAME);
void fepor_perf_mark_set(const char *MESSAGE);
void fepor_perf_disc_start(const void *INFO, long LENGTH);
void fepor_perf_disc_end(const void *INFO);
void fepor_perf_shutdown_write(void);

#define FEPOR_PERF_PHASE(P) (fepor_perf_on ? fepor_perf_phase_set(P) : (void)0)

#ifdef __cplusplus
}
#endif

#endif
