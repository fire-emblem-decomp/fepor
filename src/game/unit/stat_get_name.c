#include "m2c/m2c_prelude.h"
#include "game/ai/order_stat_strings.h"
#include "game/proto/stat_get_name.h"
#include "game/proto/text_functions.h"
#include "game/unit/unit_ids.h"

// the short name of a value of a unit: its stats as UnitGetStat counts them, then level, experience, weight, attack, defense,
// range, hit rate, avoid, critical hits, critical avoid, attack speed, effect, condition and affinity
char *StatGetName(u32 VALUE) {
  char *KEY;
  switch (VALUE) {
  case STAT_HP:
    KEY = STR_MP_HP;
    break;
  case STAT_STRENGTH:
    KEY = STR_MP_STR;
    break;
  case STAT_MAGIC:
    KEY = STR_MP_MPOW;
    break;
  case STAT_SKILL:
    KEY = STR_MP_TECH;
    break;
  case STAT_SPEED:
    KEY = STR_MP_QUICK;
    break;
  case STAT_LUCK:
    KEY = STR_MP_LUCK;
    break;
  case STAT_DEFENSE:
    KEY = STR_MP_DEF;
    break;
  case STAT_RESISTANCE:
    KEY = STR_MP_MDEF;
    break;
  case 8:
    KEY = STR_MP_BUILD;
    break;
  case 9:
    KEY = STR_MP_IDO;
    break;
  case 10:
    KEY = STR_MP_LV;
    break;
  case 11:
    KEY = STR_MP_EX;
    break;
  case 12:
    KEY = STR_MP_WGT;
    break;
  case 13:
    KEY = STR_MP_ATK;
    break;
  case 14:
    KEY = STR_MP_GUARD;
    break;
  case 15:
    KEY = STR_MP_RNG;
    break;
  case 16:
    KEY = STR_MP_HIT;
    break;
  case 17:
    KEY = STR_MP_AVO;
    break;
  case 18:
    KEY = STR_MP_CRIT;
    break;
  case 19:
    KEY = STR_MP_CAVO;
    break;
  case 20:
    KEY = STR_MP_ATSPD;
    break;
  case 21:
    KEY = STR_MP_SFX;
    break;
  case 22:
    KEY = STR_MP_COND;
    break;
  case 23:
    KEY = STR_MP_DIV;
    break;
  }
  return MessageGet(KEY);
}
