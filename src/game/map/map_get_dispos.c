#include "m2c/m2c_prelude.h"
#include "game/map/map_record.h"
#include "game/proto/map_functions.h"

void *MapGetDispos(void *MAP) {
    return ((Obj8037554C *)MAP)->DISPOS_COMMON;
}
