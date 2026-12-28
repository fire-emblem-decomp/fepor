#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/proto/stream_write.h"

// writes the order that is under way for a suspended game. a unit goes as its id, 0 for none
void BMActionSave(const G802F99A8 *STATE, sptr STREAM) {
  const Unit802BB9C4 *UNIT = (const Unit802BB9C4 *)STATE->UNIT;
  const Unit802BB9C4 *TARGET;

  if (UNIT != NULL) {
    StreamPutU8((void *)STREAM, UNIT->ID);
  } else {
    StreamPutU8((void *)STREAM, 0U);
  }
  TARGET = (const Unit802BB9C4 *)STATE->TARGET;
  if (TARGET != NULL) {
    StreamPutU8((void *)STREAM, TARGET->ID);
  } else {
    StreamPutU8((void *)STREAM, 0U);
  }
  StreamPutU8((void *)STREAM, STATE->MODE);
  StreamPutU8((void *)STREAM, STATE->LAST_MODE);
  StreamPutU8((void *)STREAM, STATE->SLOT);
  StreamPutU8((void *)STREAM, STATE->UFROM_X);
  StreamPutU8((void *)STREAM, STATE->UFROM_Y);
  StreamPutU8((void *)STREAM, STATE->UX);
  StreamPutU8((void *)STREAM, STATE->UY);
  StreamPutU8((void *)STREAM, STATE->TARGET_X);
  StreamPutU8((void *)STREAM, STATE->TARGET_Y);
  StreamPutU8((void *)STREAM, STATE->MOVE_LEFT);
  StreamPutU8((void *)STREAM, (u8)STATE->GOES_ON);
  StreamPutBytes((void *)STREAM, 1, (void *)&STATE->OPENS);
  StreamPutU8((void *)STREAM, STATE->VALUE);
  StreamPutU8((void *)STREAM, STATE->VALUE2);
  StreamPutBytes((void *)STREAM, 1, (void *)&STATE->USED);
}
