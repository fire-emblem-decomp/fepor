#ifndef GAME_MODULE_SIGNATURE_H
#define GAME_MODULE_SIGNATURE_H

// lbl_80375060 points at a 7 byte signature. the module and entry header lookups compare it
// against the signature at offset 0x18 of each header
typedef struct Key80375060 {
  s8 k[7];
} Key80375060;

extern Key80375060 *lbl_80375060;

#endif
