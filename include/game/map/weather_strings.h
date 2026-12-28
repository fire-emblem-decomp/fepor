#ifndef GAME_WEATHER_STRINGS_H
#define GAME_WEATHER_STRINGS_H

// the string pool of the weather at 0x8027E34C (address-based name). it is one object for mwcc and split on the host
PORT_C_BEGIN
extern char lbl_8027E34C[];
// the names of the processes
extern u8 lbl_8027E361[];
extern u8 lbl_8027E36C[];
extern u8 lbl_8027E378[];
extern u8 lbl_8027E387[];
extern u8 lbl_8027E391[];
extern u8 lbl_8027E39E[];
extern u8 lbl_8027E3AB[];
PORT_C_END
#define STR_E_MAP_CLOUD lbl_8027E361
#define STR_E_WATER_WAVE lbl_8027E36C
#define STR_E_MAP_SAND_STORM lbl_8027E378
#define STR_E_MAP_SNOW lbl_8027E387
#define STR_E_KANEKO_RAIN lbl_8027E391
#define STR_E_MAP_WEATHER lbl_8027E39E
#define STR_E_MAP_WEATHER_BRIDGE lbl_8027E3AB

#ifdef __MWERKS__
#define STRING_AT_8027E34C(N) (lbl_8027E34C + (N))
#else
#define STRING_AT_8027E34C(N) ((char *)(lbl_8027E3AB + ((N) - 0x5F)))
#endif
#define STR_SFX_WEATHER_RAIN1 STRING_AT_8027E34C(0x72)
#define STR_ZMAP_COMMON_TPL STRING_AT_8027E34C(0x84)
#define STR_SFX_WEATHER_SNOW1 STRING_AT_8027E34C(0x94)
#define STR_SFX_WEATHER_BLIZARD1 STRING_AT_8027E34C(0xA6)
#define STR_SFX_WEATHER_SAND1 STRING_AT_8027E34C(0xBB)

#endif
