#include "m2c/m2c_prelude.h"
#include "game/map/map_effect_scripts.h"
#include "game/map/staff_pose_script.h"
#include "game/map/onager_stone_script.h"
#include "game/proto/map_functions.h"
#include "game/proto/proc.h"
#pragma opt_propagation off

// ends every effect on the map (map_effect_scripts.h) and the stone of an onager. the scripts lie behind each other
void MapEffectsEndAll(void) {
#ifdef __MWERKS__
  ProcWord *SCRIPTS = (ProcWord *)StaffPoseScript;
  ProcEndScript(SCRIPTS + 20);
  ProcEndScript(SCRIPTS + 34);
  ProcEndScript(SCRIPTS + 63);
  ProcEndScript(SCRIPTS + 78);
  ProcEndScript(SCRIPTS + 102);
  ProcEndScript(SCRIPTS + 142);
  ProcEndScript(SCRIPTS + 172);
  ProcEndScript(SCRIPTS + 198);
  ProcEndScript(SCRIPTS + 241);
  ProcEndScript(SCRIPTS + 260);
  ProcEndScript(SCRIPTS + 285);
  ProcEndScript(SCRIPTS + 322);
  ProcEndScript(SCRIPTS + 379);
#else
  ProcEndScript(ItemFlashScript);
  ProcEndScript(ItemHealScript);
  ProcEndScript(TorchScript);
  ProcEndScript(TorchStaffScript);
  ProcEndScript(StaffHealScript);
  ProcEndScript(StaffFlashScript);
  ProcEndScript(FortifyScript);
  ProcEndScript(SongScript);
  ProcEndScript(RoarScript);
  ProcEndScript(WarpScript);
  ProcEndScript(RoundEffectScript);
  ProcEndScript(BallistaShotScript);
  ProcEndScript(OnagerStoneScript);
#endif
}
