#include "common.h"
/** Script_Cmd_ShipSquashEffect @ 0x800A39B4 (GAME.OVL) [confirmed]
 * Cmd 78, 2 args: if ship a0 is alive, Fx_StartShipSquash(Obj, a1): object Fx_DrawShipSquash (0x80091520)
 * redraws the ship with a deformed scale and tint 0x90ff90->0xff00, then restores Obj_DrawModel. 116 uses in 2
 * DSMs (a1=1 x93).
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

s32 Ai_IsPlacedObjectAlive(void *);                 /* extern */
M2C_UNK Fx_StartShipSquash(s32, s32);               /* extern */

s32 Script_Cmd_ShipSquashEffect(s32 arg0, void *arg1) {
    s32 temp_s1;
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg1, void **, 0);
    temp_s1 = M2C_FIELD(arg1, s32 *, 4);
    if (Ai_IsPlacedObjectAlive(temp_s0) != 0) {
        Fx_StartShipSquash(M2C_FIELD(temp_s0, s32 *, 0x1C), temp_s1);
    }
    return 1;
}
