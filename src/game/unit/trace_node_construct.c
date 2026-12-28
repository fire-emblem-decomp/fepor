#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_traces.h"

// the constructor of a node in the pool of traces
void TraceNodeConstruct(void *NODE) {
  PoolNode8037556C *TRACE = NODE;
  TRACE->next = NULL;
  TRACE->prev = NULL;
}
