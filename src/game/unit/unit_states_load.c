#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/save_functions.h"

// reads the states from a save
void UnitStatesLoad(Unit802BB9C4Status *STATES, Stream8017C2A4 *SAVE) {
#ifdef __MWERKS__
    StreamGetBytes(SAVE, 4, STATES);
#else
    unit_status_set_wire(STATES, StreamGetU32(SAVE));
#endif
}
