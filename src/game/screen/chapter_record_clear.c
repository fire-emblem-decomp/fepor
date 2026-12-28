#include "m2c/m2c_prelude.h"
#include "game/proto/screen_functions.h"

// destroys the rows of a vector, which takes nothing for a row without a destructor
void ChapterRecordClear(WarRecordVector *VECTOR) {
  WarRecordSegment *ROW;

  for (ROW = VECTOR->DATA + VECTOR->SIZE; ROW > VECTOR->DATA; ROW--) {
  }
  VECTOR->SIZE = 0;
}
