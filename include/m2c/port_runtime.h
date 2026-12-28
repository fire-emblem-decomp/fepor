#ifndef M2C_PORT_RUNTIME_H
#define M2C_PORT_RUNTIME_H

#ifndef __MWERKS__
typedef void (*PortRtAction)(void *);

enum { PORT_RT_ARRAY_HEADER_SIZE = 16 };

PORT_C_BEGIN
void port_rt_construct_array(void *OBJECTS, PortRtAction CONSTRUCT, PortRtAction DESTROY, PORT_SIZE_T STRIDE, PORT_SIZE_T COUNT);
void *port_rt_construct_new_array(void *BLOCK, PortRtAction CONSTRUCT, PortRtAction DESTROY, PORT_SIZE_T STRIDE, PORT_SIZE_T COUNT);
void port_rt_destroy_arr(void *OBJECTS, PortRtAction DESTROY, PORT_SIZE_T STRIDE, PORT_SIZE_T COUNT);
void *port_rt_register_global_object(void *OBJECT, PortRtAction DESTROY);
PORT_C_END
#endif

#endif
