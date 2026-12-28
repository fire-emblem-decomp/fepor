// the few things windows and linux do differently, each behind one function
#ifndef FEPOR_PORT_PLATFORM_H
#define FEPOR_PORT_PLATFORM_H

#include <aurora/aurora.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

// what aurora needs set differently on this system, and the test runs' backend choice
void fepor_platform_config(AuroraConfig *CONFIG);

// cooperative threads that share one host thread, for the two retrace paced startup workers
typedef struct FeporFiber FeporFiber;
FeporFiber *fepor_fiber_from_thread(void);
FeporFiber *fepor_fiber_create(void (*ENTRY)(void *), void *ARG);
FeporFiber *fepor_fiber_current(void);
void fepor_fiber_switch(FeporFiber *TO);
void fepor_fiber_delete(FeporFiber *FIBER);
void fepor_fiber_to_thread(void);

// starts the program again with the same arguments and ends this process at once. the new one finds CODE in FEPOR_RESET_CODE
void fepor_restart_process(const char *CODE);
// ends this process at once, from any thread
void fepor_end_process(int STATUS);

// the name of the symbol that holds an address and the offset into it. 0 when there is none
int fepor_symbol_lookup(const void *ADDRESS, char *NAME, size_t SIZE, unsigned long long *OFFSET);
// how often it was called. the first call reads the symbol file
unsigned int fepor_symbol_lookups(void);

#ifndef _WIN32
// prints "fepor: exception" and the stack to stderr on a crash, then ends the run
void fepor_install_crash_handler(void);
// prints where every thread is, for a game that stops drawing frames
void fepor_dump_stacks(void);
#endif

#ifdef __cplusplus
}

#include <typeinfo>
// a type's name as msvc spells it, apart from the "class " in front that only msvc has
const char *fepor_type_name(const std::type_info &TYPE);
#endif

#endif
