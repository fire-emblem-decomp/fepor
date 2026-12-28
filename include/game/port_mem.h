#ifndef FEPOR_PORT_MEM_H
#define FEPOR_PORT_MEM_H

#ifdef __cplusplus
extern "C" {
#endif

// what the process holds and what its threads used, off unless FEPOR_MEM_OUT=<prefix> is set. it writes <prefix>start.tsv, the
// real and cpu time of each step of the start, <prefix>frames.tsv, the time of each frame, and <prefix>mem.tsv, a row for each milestone and
// every FEPOR_MEM_EVERY frames (600)
extern int fepor_mem_on;

void fepor_mem_init(void);
// a step of the start is done
void fepor_mem_step(const char *NAME);
void fepor_mem_row(const char *WHAT);
// before aurora ends a frame, and after it
void fepor_mem_frame_end(void);
void fepor_mem_frame_done(unsigned int FRAME);
// what the process has for itself in KiB, and the cpu time of the start's steps in ms, aurora's own start left out. 0 while off
unsigned long long fepor_mem_private_kb(void);
unsigned int fepor_mem_start_ms(void);

#define FEPOR_MEM_STEP(NAME) (fepor_mem_on ? fepor_mem_step(NAME) : (void)0)
#define FEPOR_MEM_ROW(WHAT) (fepor_mem_on ? fepor_mem_row(WHAT) : (void)0)

#ifdef __cplusplus
}
#endif

#endif
