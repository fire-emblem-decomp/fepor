// the check a vm builtin makes that an argument is a mem1 address (0x80000000 to 0x817FFFFF on the gamecube). on the
// host such an argument is a host pointer (tools/port_vm.py's thunks convert the game address word), so the check is
// against the emulated mem1. a small nonzero word becomes an address inside mem1 there and passes, where the gamecube
// turns it down
#ifndef GAME_PORT_MEM1_H
#define GAME_PORT_MEM1_H
#ifdef __MWERKS__
#define PORT_MEM1_OUT(X) ((u32)(X) < 0x80000000U || (u32)(X) >= 0x81800000U)
#else
#define PORT_MEM1_OUT(X) ((uptr)(X) < (uptr)port_mem1 || (uptr)(X) >= (uptr)port_mem1 + 0x1800000)
#endif
#endif
