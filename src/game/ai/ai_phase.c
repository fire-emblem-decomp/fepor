#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/system/proc_record.h"
#include "game/proto/ai_phase.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/proc.h"
#include "game/proto/map_route.h"
#include "game/proto/arena.h"
#include "game/proto/ai_search.h"
#include "game/proto/lesson.h"
#include "game/map/map_grids.h"
#include "game/ai/ai_state.h"
#include "game/ai/cp_phase_main_script.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_strings(const char **P) {
  P[0] = "\202\310\202\265";
  P[1] = "\203v\203\214\203C\203\204\201[";
  P[2] = "\202b\202o";
  P[3] = "-";
  P[4] = "C";
  P[5] = "B";
  P[6] = "A";
  P[7] = "E_CP_PhaseMain";
  P[8] = "";
  P[9] = "cp_data.bin";
}
static void tu_pool_lbl_8027C490(const char **P) {
  P[0] = "\202\310\202\265";
  P[1] = "\203v\203\214\203C\203\204\201[";
  P[2] = "\202b\202o";
  P[3] = "-";
  P[4] = "C";
  P[5] = "B";
  P[6] = "A";
}

/* tu file AiPhaseEnd */
#pragma push
extern void *lbl_80375BAC;

#pragma force_active on
// ends the computer's phase and frees the distance grid
void AiPhaseEnd(void) {
  lbl_803353C0.flags = 0;
  ArenaFree(lbl_80375BAC);
  lbl_80375BAC = NULL;
}
#pragma pop

/* tu file AiPhaseRunUnits */
#pragma push
#pragma force_active on
// starts the turns of the units one after the other
void AiPhaseRunUnits(sptr SELF) {
    CpDecideOpen(SELF);
}
#pragma pop

/* tu file AiPhaseListUnits */
#pragma push
#pragma force_active on
// puts the units that will move in their order
void AiPhaseListUnits(void) {
    AiListUnitsInOrder();
}
#pragma pop

/* tu file AiPhaseInit */
#pragma push
#include "game/port_ledger.h"
#ifdef PORT_GAME_SDK
void *memset(void *d, s32 c, u32 n);
#endif

#pragma force_active on
// starts the computer's phase: clears its state, looks at every unit on the map once and reserves a grid for distances
void AiPhaseInit(void) {
  PORT_LEDGER_AUTO();
  lbl_803353C0.DANGER_LIMIT = 0xFFFF;
  lbl_803353C0.f6 = 2;
  AiNoteAllItems();
  memset(lbl_803353C0.state, 0, 0x10);
  lbl_80375BAC = ArenaAlloc((s32)MapGetDistanceGridSize(&lbl_802D49F8), (char *)(((u8 *)"")), 0);
}
#pragma pop

/* tu file AiGetDistanceGrid */
#pragma push
#pragma force_active on
// the grid for distances that the phase has reserved
s16 *AiGetDistanceGrid(void) {
  return (s16 *)lbl_80375BAC;
}
#pragma pop

/* tu file AiPhaseStartOrders */
#pragma push
#pragma force_active on
// starts the turns of the units that follow the player's orders
void AiPhaseStartOrders(void *PARENT) {
  ProcStartBlocking(lbl_802987A8, (void *)PARENT);
  lbl_803353C0.flags = AI_ORDERS;
}
#pragma pop

/* tu file AiPhaseStart */
#pragma push
#pragma force_active on
// starts the phase of an army the computer moves
void AiPhaseStart(void *PARENT) {
  ProcStartBlocking(lbl_802987A8, (void *)PARENT);
  lbl_803353C0.flags = AI_ARMY;
}
#pragma pop

/* tu file AiDataLoad */
#pragma push
extern sptr lbl_80375BA8;

#pragma force_active on
// loads the behaviour tables
void AiDataLoad(void) {
  lbl_80375BA8 = (sptr)ModuleLoad("cp_data.bin");
  AiRodsInit();
  AiItemsInit();
}
#pragma pop
#pragma push
#pragma force_active on
PORT_SECTION(".data") ProcWord lbl_802987A8[16] = {0x00002003, (ProcWord)"E_CP_PhaseMain", 0x0000100A, 0x0000200F, (ProcWord)&AiPhaseInit, 0x0000100A, 0x0000200F, (ProcWord)&AiPhaseListUnits, 0x0000100A, 0x0000200F, (ProcWord)&AiPhaseRunUnits, 0x0000100A, 0x0000200F, (ProcWord)&AiPhaseEnd, 0x00000000, 0x00000000};
#pragma pop
