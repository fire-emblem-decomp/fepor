#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/stream_write.h"

// writes the states to a save
void UnitStatesSave(Unit802BB9C4Status *STATES, Stream8017C2A4 *SAVE) {
#ifdef __MWERKS__
    StreamPutBytes(SAVE, 4, STATES);
#else
    StreamPutU32(SAVE, unit_status_wire(STATES));
#endif
}
