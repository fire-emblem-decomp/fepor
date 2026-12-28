#ifndef GAME_PORT_VM_COVER_H
#define GAME_PORT_VM_COVER_H

// which instructions of the event scripts a run reached. only the linux sanitizer build keeps them (port_coverage.cpp)
#if defined(__linux__) && defined(FEPOR_SANITIZE)
PORT_C_BEGIN
void port_vm_cover(VmThread *THREAD);
// how many instructions have been reached so far
int port_vm_reached(void);
// a branch goes the way it has not gone yet, whatever its condition says
void port_vm_flip_branches(int ON);
PORT_C_END
#define PORT_VM_COVER(THREAD) port_vm_cover(THREAD)
#else
#define PORT_VM_COVER(THREAD) ((void)0)
#endif

#endif
