// arrays of c++ objects and the destructors of globals, for code the game's compiler had its own helpers for
#include "m2c/m2c_prelude.h"
#include "m2c/port_runtime.h"

#include <cstddef>
#include <cstdlib>
#include <cstring>

// see EMPTY_ITEM_FLAGS in game/item/empty_item_flags.h
extern "C" u64 port_empty_item_flags;
u64 port_empty_item_flags = 0;

namespace {
struct ArrayHeader {
  std::size_t STRIDE;
  std::size_t COUNT;
};

static_assert(sizeof(ArrayHeader) <= PORT_RT_ARRAY_HEADER_SIZE, "array header");

struct GlobalObject {
  void *OBJECT;
  PortRtAction DESTROY;
  GlobalObject *NEXT;
};

GlobalObject *GLOBALS;

void destroy_globals() {
  while (GLOBALS) {
    GlobalObject *ENTRY = GLOBALS;
    GLOBALS = ENTRY->NEXT;
    ENTRY->DESTROY(ENTRY->OBJECT);
    delete ENTRY;
  }
}
}

void port_rt_destroy_arr(void *OBJECTS, PortRtAction DESTROY, std::size_t STRIDE, std::size_t COUNT) {
  if (!DESTROY || COUNT == 0) {
    return;
  }
  auto *END = static_cast<unsigned char *>(OBJECTS) + STRIDE * COUNT;
  while (COUNT != 0) {
    END -= STRIDE;
    DESTROY(END);
    COUNT--;
  }
}

void port_rt_construct_array(void *OBJECTS, PortRtAction CONSTRUCT, PortRtAction DESTROY, std::size_t STRIDE, std::size_t COUNT) {
  if (!CONSTRUCT) {
    return;
  }
  auto *NEXT = static_cast<unsigned char *>(OBJECTS);
  std::size_t READY = 0;
  try {
    for (; READY < COUNT; READY++, NEXT += STRIDE) {
      CONSTRUCT(NEXT);
    }
  } catch (...) {
    port_rt_destroy_arr(OBJECTS, DESTROY, STRIDE, READY);
    throw;
  }
}

void *port_rt_construct_new_array(void *BLOCK, PortRtAction CONSTRUCT, PortRtAction DESTROY, std::size_t STRIDE, std::size_t COUNT) {
  if (!BLOCK) {
    return nullptr;
  }
  const ArrayHeader HEADER{STRIDE, COUNT};
  std::memcpy(BLOCK, &HEADER, sizeof HEADER);
  auto *OBJECTS = static_cast<unsigned char *>(BLOCK) + PORT_RT_ARRAY_HEADER_SIZE;
  port_rt_construct_array(OBJECTS, CONSTRUCT, DESTROY, STRIDE, COUNT);
  return OBJECTS;
}

void *port_rt_register_global_object(void *OBJECT, PortRtAction DESTROY) {
  // the native registration slot only has room for three 32-bit words
  static const int REGISTERED = std::atexit(destroy_globals);
  if (REGISTERED != 0) {
    std::abort();
  }
  GLOBALS = new GlobalObject{OBJECT, DESTROY, GLOBALS};
  return OBJECT;
}
