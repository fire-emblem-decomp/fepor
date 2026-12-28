#ifndef FEPOR_PORT_SHADER_LIST_H
#define FEPOR_PORT_SHADER_LIST_H

// the lists of shaders that aurora makes at start (port/src/aurora/port_shader_list.cpp)
#ifdef __cplusplus
extern "C" {
#endif

// main.c, before aurora_initialize: takes the rows out of the player's list that would end the program. returns the folder aurora has to
// take the shipped list from when that has such rows too, NULL when it can stay with its own
const char *fepor_shader_lists_check(const char *CACHE_DIR, const char *PROGRAM_DIR);
// fepor --check-shaders <file>: prints the bad rows of one list. 0 when there are none, 1 when there are, 2 when it can't be read
int fepor_shader_list_print(const char *PATH);

#ifdef __cplusplus
}
#endif

#endif
