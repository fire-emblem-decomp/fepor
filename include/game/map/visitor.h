// the visitor objects built by the fn_8002xxxx map-walk routines (base vtable __vt__9V8028ED40, one derived vtable per walk).
// slot 0 takes a unit, slot 1 takes a tile. each derived vtable fills only the slot its walk uses.
// needs c++ mode, so include it after #pragma cplusplus on
#ifndef GAME_VISITOR_H
#define GAME_VISITOR_H

struct Visitor {
  virtual void visit(void *u);
  virtual void v1(s8 x, s8 y);
};

#include "game/map/visitor_obj.h"

#ifdef __MWERKS__
#define MAP_VISITOR(P) ((Visitor *)(P))
#define VISITOR_STATE(V) (V)
#else
#define MAP_VISITOR(P) (P)
#define VISITOR_STATE(V) ((V).STATE)

extern "C++" {
struct Unit802BB9C4;

extern "C" {
void ArmyVisitUnit(void *, Unit802BB9C4 *);
void HammerneVisitUnit(void *, void *);
void FriendVisitUnit(VisitorObj *, Unit802BB9C4 *);
void StealVisitUnit(VisitorObj *, Unit802BB9C4 *);
void GiveVisitUnit(void *, void *);
void RescueVisitUnit(void *, void *);
void AttackVisitUnit(VisitorObj *, Unit802BB9C4 *);
void BreakVisitTile(void *, s32, s32);
}

template<class Receiver, class Target, void (*Method)(Receiver *, Target *)>
class UnitMapVisitor : public Visitor {
public:
  explicit UnitMapVisitor(Unit802BB9C4 *OWNER) : STATE() {
    STATE.unit = OWNER;
  }

  void visit(void *TARGET) override {
    Method(&STATE, static_cast<Unit802BB9C4 *>(TARGET));
  }

  VisitorObj STATE;
};

typedef UnitMapVisitor<void, Unit802BB9C4, ArmyVisitUnit> Visitor8028ED00;
typedef UnitMapVisitor<void, void, HammerneVisitUnit> Visitor8028ECF0;
typedef UnitMapVisitor<VisitorObj, Unit802BB9C4, FriendVisitUnit> Visitor8028ECE0;
typedef UnitMapVisitor<VisitorObj, Unit802BB9C4, StealVisitUnit> Visitor8028EC70;
typedef UnitMapVisitor<void, void, GiveVisitUnit> Visitor8028EC40;
typedef UnitMapVisitor<void, void, RescueVisitUnit> Visitor8028EC20;
typedef UnitMapVisitor<VisitorObj, Unit802BB9C4, AttackVisitUnit> VisitorUnit8028EC00;

class Visitor8028EC00 : public VisitorUnit8028EC00 {
public:
  explicit Visitor8028EC00(Unit802BB9C4 *OWNER) : VisitorUnit8028EC00(OWNER) {}
  s32 THRESHOLD;
};

class Visitor8028EBF0 : public Visitor8028EC00 {
public:
  explicit Visitor8028EBF0(Unit802BB9C4 *OWNER) : Visitor8028EC00(OWNER) {}
};

class Visitor8028EBE0 : public Visitor8028EC00 {
public:
  explicit Visitor8028EBE0(Unit802BB9C4 *OWNER) : Visitor8028EC00(OWNER) {}
  void v1(s8 X, s8 Y) override { BreakVisitTile(&STATE, X, Y); }
};

class Visitor8028ECD0 : public Visitor {
public:
  explicit Visitor8028ECD0(u8 FLAGS) : STATE() {
    STATE.FLAGS = FLAGS;
  }
  void v1(s8 X, s8 Y) override { LockVisitTile(&STATE, X, Y); }

  VisitorFlags8028ECD0 STATE;
};

class Visitor8028EBD0 : public Visitor {
public:
  Visitor8028EBD0(Unit802BB9C4 *OWNER, u8 VALUE) : UNIT(OWNER), MODE(VALUE) {}
  void visit(void *TARGET) override;

private:
  Unit802BB9C4 *UNIT;
  u8 MODE;
};
}
#endif

#endif
