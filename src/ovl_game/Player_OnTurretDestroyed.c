#include "common.h"
/** Player_OnTurretDestroyed @ 0x800DF434 (GAME.OVL) [confirmed]
 * Callback +0x50 installed by Mission_SpawnPlayerTurret (formerly SpawnPlayerSpecial, category 0xD turret): sets
 * update +0x48=800DF4B0, zeroes draw +0x40 and +0x50 (LAB_80030514 = empty return), +0xB8=0, sets 80058E14=1,
 * Pad_StopVibration(0) and 8005BE72=1.
 */

/* machine draft (m2c), tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK Pad_StopVibration(M2C_UNK);                 /* extern */
extern M2C_UNK Callback_Nop;
extern s16 D_80058E14;
extern s16 D_8005BE72;
extern M2C_UNK Player_UpdateTurretDeath;

void Player_OnTurretDestroyed(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0x48) = &Player_UpdateTurretDeath;
    M2C_FIELD(arg0, M2C_UNK **, 0x40) = &Callback_Nop;
    M2C_FIELD(arg0, M2C_UNK **, 0x50) = &Callback_Nop;
    M2C_FIELD(arg0, s32 *, 0xB8) = 0;
    D_80058E14 = 1;
    Pad_StopVibration(0);
    D_8005BE72 = 1;
}
