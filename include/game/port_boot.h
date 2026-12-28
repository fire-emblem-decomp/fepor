#ifndef FEPOR_PORT_BOOT_H
#define FEPOR_PORT_BOOT_H

#ifdef __cplusplus
extern "C" {
#endif

void fe9_main(void);
void fepor_run_constructors(void);
void fepor_init_cpp_exceptions(void);
void fepor_boot_phase(const char *PHASE);
int fepor_begin_game_frame(void);
void fepor_copy_display(void *DEST, unsigned char CLEAR);
void fepor_present_frame(void);
int fepor_wait_retrace(void);
// ends the run at the next frame, as a closed window or the --seconds limit does
void fepor_request_exit(void);
void fepor_run_retrace_threads(void);

void fepor_start_retrace_thread(const char *NAME, void (*ENTRY)(void));

#ifdef __cplusplus
}
#endif

#endif
