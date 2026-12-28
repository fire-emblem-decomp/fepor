// the particles of an actor while they are drawn, made by GParticle.c from the records in particle_file.h
#ifndef GAME_PARTICLES_H
#define GAME_PARTICLES_H
#include "game/vec3.h"
#include "game/model/particle_file.h"

// a particle as it is now
typedef struct {
  Vec POSITION;
  // for each frame
  f32 VELOCITY[3];
  // from 0 to 1 while it lives, -1 before the first update
  f32 AGE;
  // the size of a point and the length of a line are in WIDTH
  f32 WIDTH;
  f32 HEIGHT;
  f32 ROTATION;
  u8 a;
  u8 r, g, b;
} Particle;
PORT_DISC_CHECK(sizeof(Particle) == 0x2C)
PORT_LAYOUT(ParticleOutput_layout_check,
  sizeof(Particle) == 0x2C && PORT_OFFSET(Particle, VELOCITY) == 0xC &&
  PORT_OFFSET(Particle, AGE) == 0x18 && PORT_OFFSET(Particle, WIDTH) == 0x1C &&
  PORT_OFFSET(Particle, HEIGHT) == 0x20 && PORT_OFFSET(Particle, ROTATION) == 0x24 &&
  PORT_OFFSET(Particle, a) == 0x28 && PORT_OFFSET(Particle, b) == 0x2B)

// the PARTICLES of an actor (0x40 bytes, the last word unused)
typedef struct {
    f32 mtx[3][4];
    // the frame of the last update
    f32 TIME;
    ParticleFile *FILE;
    // for each system its particles
    Particle **ROWS;
    u8 pad3C[4];
} Particles;
PORT_LAYOUT(ParticleInstance_layout_check,
  sizeof(Particles) == 0x40 && PORT_OFFSET(Particles, TIME) == 0x30 &&
  PORT_OFFSET(Particles, FILE) == 0x34 && PORT_OFFSET(Particles, ROWS) == 0x38)
#endif
