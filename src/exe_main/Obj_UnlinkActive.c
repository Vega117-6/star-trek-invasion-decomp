/** Obj_UnlinkActive @ 0x800303D4 (SLUS_009.24) [confirmed]
 * Removes the object from the active doubly linked list (prev +0x12C, next +0x130, head 0x80065F4C, tail
 * 0x80065F50).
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

extern void *D_80065F4C;
extern void *D_80065F50;

void Obj_UnlinkActive(void *arg0) {
    void *temp_v0;
    void *temp_v1;

    temp_v1 = M2C_FIELD(arg0, void **, 0x12C);
    temp_v0 = M2C_FIELD(arg0, void **, 0x130);
    if (temp_v1 != NULL) {
        M2C_FIELD(temp_v1, void **, 0x130) = temp_v0;
        goto block_4;
    }
    D_80065F4C = temp_v0;
    if (temp_v0 != NULL) {
        M2C_FIELD(temp_v0, void **, 0x12C) = NULL;
block_4:
        if (temp_v0 != NULL) {
            M2C_FIELD(temp_v0, void **, 0x12C) = temp_v1;
            return;
        }
        goto block_6;
    }
block_6:
    D_80065F50 = temp_v1;
    if (temp_v1 != NULL) {
        M2C_FIELD(temp_v1, void **, 0x130) = NULL;
    }
}
