#ifndef FEPOR_PORT_INTERP_BYTES_H
#define FEPOR_PORT_INTERP_BYTES_H

// big endian access to the recorded lists of port_interp.cpp
#include <cstdint>
#include <cstring>

inline uint32_t rd32(const uint8_t *P) {
  return (uint32_t(P[0]) << 24) | (uint32_t(P[1]) << 16) | (uint32_t(P[2]) << 8) | uint32_t(P[3]);
}

inline uint16_t rd16(const uint8_t *P) { return uint16_t((uint16_t(P[0]) << 8) | uint16_t(P[1])); }

inline void wr32(uint8_t *P, uint32_t V) {
  P[0] = uint8_t(V >> 24);
  P[1] = uint8_t(V >> 16);
  P[2] = uint8_t(V >> 8);
  P[3] = uint8_t(V);
}

inline float rdf(const uint8_t *P) {
  const uint32_t BITS = rd32(P);
  float F;
  std::memcpy(&F, &BITS, sizeof(F));
  return F;
}

inline void wrf(uint8_t *P, float F) {
  uint32_t BITS;
  std::memcpy(&BITS, &F, sizeof(BITS));
  wr32(P, BITS);
}

inline uint64_t mix(uint64_t HASH, uint64_t V) {
  HASH = (HASH ^ V) * 0x9E3779B97F4A7C15ull;
  return HASH ^ (HASH >> 32);
}

inline uint64_t hash_bytes(uint64_t HASH, const uint8_t *P, uint32_t LEN) {
  for (; LEN >= 8; P += 8, LEN -= 8) {
    uint64_t V;
    std::memcpy(&V, P, 8);
    HASH = mix(HASH, V);
  }
  uint64_t V = 0;
  std::memcpy(&V, P, LEN);
  return mix(HASH, V ^ (uint64_t(LEN) << 56));
}

#endif
