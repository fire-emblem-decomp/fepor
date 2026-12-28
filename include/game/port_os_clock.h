#ifndef GAME_PORT_OS_CLOCK_H
#define GAME_PORT_OS_CLOCK_H

// the bus clock the OS keeps in low memory at 0x800000F8. the host has no memory there, so it takes the SDK's constant
// (rule: hardware, the native read is an OS global)
#ifdef __MWERKS__
#define GAME_OS_BUS_CLOCK (*(u32 *)0x800000F8)
#elif defined(PORT_AURORA)
#define GAME_OS_BUS_CLOCK ((u32)OS_BUS_CLOCK)
#else
#define GAME_OS_BUS_CLOCK ((u32)162000000)
#endif

#endif
