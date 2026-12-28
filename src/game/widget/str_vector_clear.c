#include "m2c/m2c_prelude.h"
#include "game/game_new.h"
#include "game/widget/msl_vectors.h"
#ifdef __MWERKS__
void __dl__FPv(void *OBJECT);
#endif

// takes all strings out of a vector, the last one first. the memory of the vector stays
#ifdef __MWERKS__
void StrVectorClear(VecStr800CA9F0 *VECTOR) {
  StrRaw *BEGIN = VECTOR->DATA;
  StrRaw *AT = BEGIN + VECTOR->SIZE;
  while (AT > BEGIN) {
    --AT;
    if (AT != NULL) {
      if (AT->data) __dl__FPv(AT->data);
    }
  }
  VECTOR->SIZE = 0;
}
#else
PORT_C_ENTRY void StrVectorClear(VecStr800CA9F0 *VECTOR) {
  while (VECTOR->SIZE != 0) {
    port_str_destroy(&VECTOR->DATA[--VECTOR->SIZE], -1);
  }
}
#endif
