// the 64-bit sibling of PORT_BE32 and PORT_BE16 in m2c/port.h: a field of a memory card block that keeps the bytes the game
// writes. mwcc sees the plain integer, the host holds two big-endian words and reads and writes them through these
#ifndef GAME_PORT_WIRE_H
#define GAME_PORT_WIRE_H

#ifdef __MWERKS__
#define PORT_WIRE64(T) T
#define PORT_WIRE_RD64(T, X) (X)
#define PORT_WIRE_WR64(T, X, V) ((X) = (V))
#else
typedef struct PortWire64 {
  u32 be[2];
} PortWire64;

static inline u64 port_wire_get64(const PortWire64 *P) {
  return (u64)port_get_be32(&P->be[0]) << 32 | port_get_be32(&P->be[1]);
}

static inline void port_wire_put64(PortWire64 *P, u64 V) {
  port_put_be32(&P->be[0], (u32)(V >> 32));
  port_put_be32(&P->be[1], (u32)V);
}

#define PORT_WIRE64(T) PortWire64
#define PORT_WIRE_RD64(T, X) ((T)port_wire_get64(&(X)))
#define PORT_WIRE_WR64(T, X, V) port_wire_put64(&(X), (u64)(V))
#endif

#endif
