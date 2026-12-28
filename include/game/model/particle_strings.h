#ifndef GAME_PARTICLE_STRINGS_H
#define GAME_PARTICLE_STRINGS_H

// rodata string pool at 0x80280B90 (address-based name), the tag string at +0x5E is passed to ArenaAlloc.
// the volatile keeps the native per-call address rebuild (a plain char array shrinks ParticlesCreate by 12 bytes),
// so readers take char pointer views
PORT_C_BEGIN
extern const volatile char lbl_80280B90[96];
PORT_C_END

#endif
