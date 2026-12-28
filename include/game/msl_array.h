#ifndef GAME_MSL_ARRAY_H
#define GAME_MSL_ARRAY_H

#ifndef __MWERKS__
#include "m2c/m2c_prelude.h"

#define PORT_ARRAY_HEADER_SIZE 16

typedef void (*PortArrayAction)(void *, s32);

typedef struct PortGlobalDestructor {
  struct PortGlobalDestructor *NEXT;
  PortArrayAction DESTROY;
  void *OBJECT;
} PortGlobalDestructor;

PORT_C_BEGIN
void __construct_array(void *ARRAY, PortArrayAction CONSTRUCT, PortArrayAction DESTROY, u32 SIZE, u32 COUNT);
void __destroy_arr(void *ARRAY, PortArrayAction DESTROY, u32 SIZE, u32 COUNT);
void *__construct_new_array(void *BLOCK, PortArrayAction CONSTRUCT, PortArrayAction DESTROY, u32 SIZE, u32 COUNT);
void *port_destroy_new_array(void *ARRAY, PortArrayAction DESTROY);
void __register_global_object(void *OBJECT, PortArrayAction DESTROY, PortGlobalDestructor *ENTRY);
PORT_C_END

#endif
#endif
