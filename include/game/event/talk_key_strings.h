#ifndef GAME_TALK_KEY_STRINGS_H
#define GAME_TALK_KEY_STRINGS_H

// 0x68-byte rodata string pool at 0x80277570, read as a struct of fixed-size strings
typedef struct Names80277570 {
  char DASH[2];
  char C[2];
  char B[2];
  char A[2];
  char MYELL[7];
  char SEP[2];
  char SEP_C[3];
  char SEP_B[3];
  char SEP_A[3];
  char MBE0[6];
  char MBE1[6];
  char MTRI[6];
  char MESC[6];
  char MDIE[6];
  char SJIS_TBL[0x20];
  char FID_L[7];
  char SJIS_NONE[7];
  char PAD66[2];
} Names80277570;

extern Names80277570 lbl_80277570;
#endif
