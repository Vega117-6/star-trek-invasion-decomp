/** BorgTube_UnlinkElement @ 0x800D1154 (GAME.OVL) [confirmed]
 * Removes the element from its node's list (+0x58): updates the head node+0x18 or the links +0x6c/+0x70 of the
 * neighbor; callers RemoveActiveElement and UpdateElementNode.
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

void BorgTube_UnlinkElement(void *arg0, void *arg1) {
    void *temp_a1;
    void *temp_v1;
    void *temp_v1_2;

    temp_v1 = (M2C_FIELD(arg1, s32 *, 0x58) * 0x1C) + M2C_FIELD(arg0, s32 *, 0xC);
    if (arg1 == M2C_FIELD(temp_v1, void **, 0x18)) {
        temp_a1 = M2C_FIELD(arg1, void **, 0x6C);
        if (temp_a1 == NULL) {
            M2C_FIELD(temp_v1, void **, 0x18) = NULL;
            return;
        }
        M2C_FIELD(temp_v1, void **, 0x18) = temp_a1;
        return;
    }
    temp_v1_2 = M2C_FIELD(arg1, void **, 0x6C);
    if (temp_v1_2 == NULL) {
        M2C_FIELD(M2C_FIELD(arg1, void **, 0x70), void **, 0x6C) = NULL;
        return;
    }
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x70), void **, 0x6C) = temp_v1_2;
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x6C), void **, 0x70) = (void *) M2C_FIELD(arg1, void **, 0x70);
}
