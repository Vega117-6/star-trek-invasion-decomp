/** Ai_UpdateOrders @ 0x80098770 (GAME.OVL) [confirmed]
 * Called by Game_Main 8006CFEC: for live list-1 entities with obj+0xFC&0x200000, ext+0x70 != 0 and not being
 * destroyed (0x2000000) calls Ai_DispatchOrders; then clears +0xFC&0x800 if ext+0x7A - 6 > 1 (ext+0x7A is the
 * slot index, not the opcode: probably an oversight, the intent seems to be opcodes 6 and 7 for free movement).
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

M2C_UNK Ai_DispatchOrders(void *);                  /* extern */
void *Obj_GetListHead(M2C_UNK);                     /* extern */

void Ai_UpdateOrders(void) {
    s32 temp_a0;
    s32 temp_v1;
    void *temp_v0;
    void *temp_v1_2;
    void *var_s0;

    var_s0 = Obj_GetListHead(1);
    if (var_s0 != NULL) {
        do {
            if (M2C_FIELD(var_s0, s8 *, 0xC) != 0) {
                temp_v1 = M2C_FIELD(var_s0, s32 *, 0xFC);
                if (temp_v1 & 0x200000) {
                    temp_v0 = M2C_FIELD(var_s0, void **, 0);
                    if ((temp_v0 != NULL) && (M2C_FIELD(temp_v0, s16 *, 0x70) != 0) && !(temp_v1 & 0x02000000)) {
                        M2C_FIELD(var_s0, s32 *, 0xFC) = (s32) (temp_v1 ^ 0x200000);
                        Ai_DispatchOrders(var_s0);
                        temp_v1_2 = M2C_FIELD(var_s0, void **, 0);
                        if (temp_v1_2 != NULL) {
                            temp_a0 = M2C_FIELD(var_s0, s32 *, 0xFC);
                            if ((temp_a0 & 0x800) && ((u32) (M2C_FIELD(temp_v1_2, u16 *, 0x7A) - 6) >= 2U)) {
                                M2C_FIELD(var_s0, s32 *, 0xFC) = (s32) (temp_a0 & ~0x800);
                            }
                        }
                    }
                }
            }
            var_s0 = M2C_FIELD(var_s0, void **, 0x130);
        } while (var_s0 != NULL);
    }
}
