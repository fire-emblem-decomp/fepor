// mwcc's helpers for arrays of objects
#include "game/msl_array.h"
#include <cstdint>
#include <cstdlib>
#include <cstring>

struct ArrayHeader {
  std::uint32_t SIZE;
  std::uint32_t COUNT;
};

static PortGlobalDestructor *DESTRUCTORS;

static void destroy_global_objects() {
  while (DESTRUCTORS) {
    PortGlobalDestructor *ENTRY = DESTRUCTORS;
    DESTRUCTORS = ENTRY->NEXT;
    ENTRY->DESTROY(ENTRY->OBJECT, -1);
  }
}

void __register_global_object(void *OBJECT, PortArrayAction DESTROY, PortGlobalDestructor *ENTRY) {
  static const int REGISTERED = std::atexit(destroy_global_objects);
  if (REGISTERED != 0) {
    std::abort();
  }
  ENTRY->NEXT = DESTRUCTORS;
  ENTRY->DESTROY = DESTROY;
  ENTRY->OBJECT = OBJECT;
  DESTRUCTORS = ENTRY;
}

void __destroy_arr(void *ARRAY, PortArrayAction DESTROY, u32 SIZE, u32 COUNT) {
  if (!DESTROY) {
    return;
  }
  unsigned char *BYTES = static_cast<unsigned char *>(ARRAY);
  while (COUNT != 0) {
    DESTROY(BYTES + static_cast<std::size_t>(SIZE) * --COUNT, -1);
  }
}

void __construct_array(void *ARRAY, PortArrayAction CONSTRUCT, PortArrayAction DESTROY, u32 SIZE, u32 COUNT) {
  if (!CONSTRUCT) {
    return;
  }
  unsigned char *BYTES = static_cast<unsigned char *>(ARRAY);
  u32 BUILT = 0;
  try {
    for (; BUILT < COUNT; ++BUILT) {
      CONSTRUCT(BYTES + static_cast<std::size_t>(SIZE) * BUILT, 1);
    }
  } catch (...) {
    __destroy_arr(ARRAY, DESTROY, SIZE, BUILT);
    throw;
  }
}

void *__construct_new_array(void *BLOCK, PortArrayAction CONSTRUCT, PortArrayAction DESTROY, u32 SIZE, u32 COUNT) {
  if (!BLOCK) {
    return nullptr;
  }
  const ArrayHeader HEADER{static_cast<std::uint32_t>(SIZE), static_cast<std::uint32_t>(COUNT)};
  std::memcpy(BLOCK, &HEADER, sizeof(HEADER));
  void *ARRAY = static_cast<unsigned char *>(BLOCK) + PORT_ARRAY_HEADER_SIZE;
  __construct_array(ARRAY, CONSTRUCT, DESTROY, SIZE, COUNT);
  return ARRAY;
}

void *port_destroy_new_array(void *ARRAY, PortArrayAction DESTROY) {
  if (!ARRAY) {
    return nullptr;
  }
  void *BLOCK = static_cast<unsigned char *>(ARRAY) - PORT_ARRAY_HEADER_SIZE;
  if (DESTROY) {
    ArrayHeader HEADER;
    std::memcpy(&HEADER, BLOCK, sizeof(HEADER));
    __destroy_arr(ARRAY, DESTROY, HEADER.SIZE, HEADER.COUNT);
  }
  return BLOCK;
}
