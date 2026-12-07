/** Fx_StartShipHullArcs @ 0x800B0B50 (GAME.OVL) [confirmed]
 * Renamed: not a flash but the start of electric arcs on the hull: if ship+0xF6>=0 sets it to param_2; if the
 * ship descriptor *ship exists: Mem_Alloc(0x164) at descriptor+0x160 if null and Fx_InitShipArcs(ship, 7 arcs
 * (10 if byte scale +0xD>0), colour 0x4040, life 0x96, width 8, buffer). Called by Fx_EnergyFlashShipGroup; same
 * mechanism as Weapon_StunHit and Ai_OrderStartShipArcs (colour 0x803030 in the first).
 */
#include "common.h"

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

M2C_UNK Fx_InitShipArcs(void *, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32); /* extern */
s32 Mem_Alloc(M2C_UNK);                             /* extern */

void Fx_StartShipHullArcs(void *arg0, s16 arg1) {
    M2C_UNK var_s1;
    void *temp_v1;

    if (M2C_FIELD(arg0, s16 *, 0xF6) >= 0) {
        M2C_FIELD(arg0, s16 *, 0xF6) = arg1;
    }
    temp_v1 = M2C_FIELD(arg0, void **, 0);
    if (temp_v1 != NULL) {
        var_s1 = 7;
        if (M2C_FIELD(arg0, s8 *, 0xD) > 0) {
            var_s1 = 0xA;
        }
        if (M2C_FIELD(temp_v1, s32 *, 0x160) == 0) {
            M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0x160) = Mem_Alloc(0x164);
        }
        Fx_InitShipArcs(arg0, var_s1, 0x4040, 0x96, 8, M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0x160));
    }
}
