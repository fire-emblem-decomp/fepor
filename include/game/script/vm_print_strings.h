#ifndef GAME_VM_PRINT_STRINGS_H
#define GAME_VM_PRINT_STRINGS_H

PORT_C_BEGIN
extern char lbl_80279060[];
PORT_C_END

// the script call that hands an item over
#define STR_MIND_GET_ITEM (lbl_80279060 + 0x1D)

// the debug list of the script calls and script functions
#define STR_LIST_HEADING (lbl_80279060 + 0x29)
#define STR_LIST_CALL (lbl_80279060 + 0x47) // the word for a c function, then "/%s("
#define STR_LIST_ARGUMENT (lbl_80279060 + 0x52) // "arg"
#define STR_LIST_COMMA (lbl_80279060 + 0x56)
#define STR_LIST_LINE_END (lbl_80279060 + 0x58) // ")\n"
#define STR_LIST_NUMBER (lbl_80279060 + 0x5B)
#define STR_LIST_SCRIPT (lbl_80279060 + 0x62) // "%s/"
#define STR_LIST_C_FUNC (lbl_80279060 + 0x66) // "C-Func/"
#define STR_LIST_NAME (lbl_80279060 + 0x6E)
#define STR_KIND_FUNCTION (lbl_80279060 + 0x71)
#define STR_KIND_COMPLETE (lbl_80279060 + 0x7A)
#define STR_KIND_GAMEOVER (lbl_80279060 + 0x83)
#define STR_KIND_TURN (lbl_80279060 + 0x8C)
#define STR_KIND_TURN_AFTER (lbl_80279060 + 0x91)
#define STR_KIND_AREA (lbl_80279060 + 0x9B)
#define STR_KIND_POKE (lbl_80279060 + 0xA0)
#define STR_KIND_TAIKI (lbl_80279060 + 0xA5)
#define STR_KIND_TALK (lbl_80279060 + 0xAB)
#define STR_KIND_BOSS_TALK (lbl_80279060 + 0xB0)
#define STR_KIND_DIE (lbl_80279060 + 0xB9)
#define STR_KIND_LOCAL_DIE (lbl_80279060 + 0xBD)
#define STR_KIND_ACHIEVE (lbl_80279060 + 0xC6)
#define STR_KIND_BASE_TALK (lbl_80279060 + 0xCE)
#define STR_KIND_YELL (lbl_80279060 + 0xD7)
#define STR_KIND_PICKUP (lbl_80279060 + 0xDC)
#define STR_KIND_UNKNOWN (lbl_80279060 + 0xE3)
#define STR_KIND_LOCAL (lbl_80279060 + 0xED)
#define STR_LIST_OPEN (lbl_80279060 + 0xF3) // "("
#define STR_ARGS_FLAG (lbl_80279060 + 0xF5)
#define STR_ARGS_TURN (lbl_80279060 + 0xFA)
#define STR_ARGS_AREA (lbl_80279060 + 0x103)
#define STR_ARGS_POKE (lbl_80279060 + 0x117)
#define STR_TRUE (lbl_80279060 + 0x125)
#define STR_FALSE (lbl_80279060 + 0x12A)
#define STR_ARGS_TALK (lbl_80279060 + 0x130)
#define STR_ARGS_YELL (lbl_80279060 + 0x142)
#define STR_YELL_LETTERS (lbl_80279060 + 0x152) // "NCBA"
#define STR_ARGS_BASE_TALK (lbl_80279060 + 0x157)
#define STR_LIST_END (lbl_80279060 + 0x164)

#define STR_STARTUP_SCRIPT (lbl_80279060 + 0x167) // "scripts/startup.cmb"
#define STR_FLAG_CANCELED (lbl_80279060 + 0x17B)
#define STR_FLAG_GAMEOVER (lbl_80279060 + 0x187)
#define STR_FLAG_COMPLETE (lbl_80279060 + 0x193)
#define STR_FLAG_RESERVED4 (lbl_80279060 + 0x19F)
#define STR_FLAG_RESERVED3 (lbl_80279060 + 0x1AC)
#define STR_FLAG_RESERVED2 (lbl_80279060 + 0x1B9)
#define STR_FLAG_TRI_A (lbl_80279060 + 0x1C6)
#define STR_FLAG_TRI_B (lbl_80279060 + 0x1CE)
#define STR_REGIST_GLOBAL_FLAGS (lbl_80279060 + 0x1D6)

#endif
