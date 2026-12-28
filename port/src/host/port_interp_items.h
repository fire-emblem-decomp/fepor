#ifndef FEPOR_PORT_INTERP_ITEMS_H
#define FEPOR_PORT_INTERP_ITEMS_H

// the draws the game names itself (particles, weather, weapon trails, range tiles) in the extra frames of port_interp.cpp. a group is
// one system of a tick and its members are its draws in order. a member moves only when the same member of the same system was drawn in the
// last tick and its age didn't go back
#include <cstdint>
#include <vector>

struct ItemGroup {
  // who draws, from which data and which part of it. TIME is the system's clock
  const void *OWNER;
  const void *SOURCE;
  uint32_t PART;
  float TIME;
  // every member has a matrix of its own, else they share the group's
  bool OWN_MATRIX;
  // a weapon trail, its two members are strips of SAMPLES pairs of corners, SUBDIV for each stored place of the blade
  bool TRAIL;
  int SAMPLES;
  int SUBDIV;
  int HEAD;
  int COUNT;
  int CAPACITY;
  // its members, and how many of them the list has drawn
  uint32_t FIRST;
  uint32_t MEMBERS;
  uint32_t DRAWN;
  // the group of the last tick, -1 without one, and for a trail the stored places since then
  int BEFORE;
  int PUSHED;
  // the entry of the shared matrix in the tick's objects
  int OBJECT;
  // the pass it is drawn in, of the 2d layer or not. MOVES is off when that pass snaps
  int PASS;
  bool FLAT;
  bool MOVES;
};

struct ItemMember {
  uint64_t ID;
  float AGE;
  // the first corner in the list and where a corner holds its place and its colour, -1 when they are not in the stream as floats and bytes
  uint32_t VERTICES;
  uint16_t COUNT;
  uint16_t STRIDE;
  int16_t POSITION;
  int16_t COLOR;
  uint8_t FLOATS;
  uint8_t PRIMITIVE;
  int BEFORE;
  int OBJECT;
  // the largest colour step since the last tick, and what is drawn between the two
  int16_t TINT;
  bool MOVES;
  bool TINTS;
};

struct ItemTick {
  std::vector<ItemGroup> GROUPS;
  std::vector<ItemMember> MEMBERS;
  void clear() {
    GROUPS.clear();
    MEMBERS.clear();
  }
};

struct ItemCounts {
  uint32_t PAIRED;
  uint32_t MOVED;
  uint32_t NEW;
  uint32_t TRAILS;
};

// finds each member's partner, by the names alone. the lists of both ticks hold the corners
ItemCounts item_pair(ItemTick &NOW, const uint8_t *LIST, const ItemTick &BEFORE, const uint8_t *OLD_LIST);
// the two ends of the blade that draws a trail, in the space of its corners
void trail_blade(const ItemTick &TICK, const ItemGroup &G, const uint8_t *LIST, float ENDS[2][3]);
// writes the moving corners at step S of the way into a copy of the list
void item_apply(uint8_t *COPY, const ItemTick &NOW, const uint8_t *LIST, const ItemTick &BEFORE, const uint8_t *OLD_LIST, float S);

// whether a colour that changed by STEP (its largest channel, with a sign) is a fade. a small step is, a larger one only when it goes on
// like the tick before, so a cut and a flash of one tick stay what they are
bool is_fade(int STEP, int LAST);
// the channel of FROM and TO that changed most, with its sign
int tint_step(const uint8_t *FROM, const uint8_t *TO, int CHANNELS);
void tint_apply(uint8_t *P, const uint8_t *FROM, const uint8_t *TO, int CHANNELS, float S);

#endif
