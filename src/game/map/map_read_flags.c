#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/map/game_state.h"
#include "game/map/map_look.h"
#include "game/map/map_record.h"

// takes the sight and the weather of a map from its flags. only the hard mode has fog of war
void MapReadFlags(void *MAP) {
    s32 WEATHER;
    s32 SIGHT_BITS;
    s8 FOG;
    s8 DARK_FOG;
    s8 SIGHT;

    SIGHT_BITS = (s32)((Obj8037554C *)MAP)->FLAGS & MAP_SIGHT_BITS;
    switch (SIGHT_BITS) {
    case 0x80000:
        FOG = SIGHT_FOG;
        if (lbl_8033A708.DIFFICULTY != DIFFICULTY_HARD) {
            FOG = SIGHT_ALL;
        }
        lbl_80375529 = FOG;
        break;
    case 0xC0000:
        DARK_FOG = SIGHT_DARK_FOG;
        if (lbl_8033A708.DIFFICULTY != DIFFICULTY_HARD) {
            DARK_FOG = SIGHT_ALL;
        }
        lbl_80375529 = DARK_FOG;
        break;
    case 0x40000:
        SIGHT = SIGHT_3;
        if (lbl_8033A708.DIFFICULTY != DIFFICULTY_HARD) {
            SIGHT = SIGHT_ALL;
        }
        lbl_80375529 = SIGHT;
        break;
    default:
        SIGHT = SIGHT_ALL;
        if (lbl_8033A708.DIFFICULTY != DIFFICULTY_HARD) {
            SIGHT = SIGHT_ALL;
        }
        lbl_80375529 = SIGHT;
        break;
    }
    WEATHER = (s32)((Obj8037554C *)MAP)->FLAGS & MAP_WEATHER_BITS;
    switch (WEATHER) {
    case 0x0:
        MAP_WEATHER = 0;
        return;
    case 0x100000:
        MAP_WEATHER = 1;
        return;
    case 0x200000:
        MAP_WEATHER = 2;
        return;
    case 0x300000:
        MAP_WEATHER = 3;
        return;
    case 0x400000:
        MAP_WEATHER = 4;
        return;
    case 0x500000:
        MAP_WEATHER = 5;
        return;
    case 0x600000:
        MAP_WEATHER = 6;
        return;
    case 0x700000:
        MAP_WEATHER = 7;
        return;
    case 0x800000:
        MAP_WEATHER = 8;
        return;
    case 0x900000:
        MAP_WEATHER = 9;
        return;
    case 0xA00000:
        MAP_WEATHER = 0xA;
        return;
    case 0xB00000:
        MAP_WEATHER = 0xB;
        return;
    case 0xC00000:
        MAP_WEATHER = 0xC;
        return;
    case 0xD00000:
        MAP_WEATHER = 0xD;
        return;
    case 0xE00000:
        MAP_WEATHER = 0xE;
        return;
    case 0xF00000:
        MAP_WEATHER = 0xF;
        return;
    case 0x1000000:
        MAP_WEATHER = 0x10;
        return;
    case 0x1100000:
        MAP_WEATHER = 0x11;
        return;
    default:
        MAP_WEATHER = 0;
        return;
    }
}
