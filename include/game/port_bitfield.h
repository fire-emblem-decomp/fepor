// bitfield members in the native bit order on every compiler. mwcc puts the first member of a storage unit in its most
// significant bits, MSVC and gcc put it in the least significant bits, so the same declaration lays the bytes out
// differently. BITS_BE_<N> takes the N members of one byte (the widths must add up to 8) and declares them in reverse order
// on the host, which gives the byte the native bits. a byte holds the same value in memory, in a save and in a mask or shift
// on both compilers. only u8 units work: a wider unit is stored little-endian on the host and needs a conversion at the
// boundary instead, see tools/bitfield_scan.py
#ifndef GAME_PORT_BITFIELD_H
#define GAME_PORT_BITFIELD_H

#ifdef __MWERKS__
#define BITS_BE_2(A, B) A; B;
#define BITS_BE_3(A, B, C) A; B; C;
#define BITS_BE_4(A, B, C, D) A; B; C; D;
#define BITS_BE_5(A, B, C, D, E) A; B; C; D; E;
#define BITS_BE_6(A, B, C, D, E, F) A; B; C; D; E; F;
#define BITS_BE_7(A, B, C, D, E, F, G) A; B; C; D; E; F; G;
#define BITS_BE_8(A, B, C, D, E, F, G, H) A; B; C; D; E; F; G; H;
#else
#define BITS_BE_2(A, B) B; A;
#define BITS_BE_3(A, B, C) C; B; A;
#define BITS_BE_4(A, B, C, D) D; C; B; A;
#define BITS_BE_5(A, B, C, D, E) E; D; C; B; A;
#define BITS_BE_6(A, B, C, D, E, F) F; E; D; C; B; A;
#define BITS_BE_7(A, B, C, D, E, F, G) G; F; E; D; C; B; A;
#define BITS_BE_8(A, B, C, D, E, F, G, H) H; G; F; E; D; C; B; A;
#endif

#endif
