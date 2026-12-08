#include "common.h"
/** Gate_GetSideOfObject @ 0x800DDDAC (GAME.OVL) [confirmed]
 * Returns 0 if the distance gate-object exceeds 0x11F8 scaled by the gate's +0xD, otherwise projects (gate -
 * object) with ApplyTransposeMatrixLV on the gate's matrix +0x10C: 2 if local z <= 0, 1 if > 0; only caller
 * Gate_SetCurrent (and callback 800DDE74).
 */

typedef struct GateObj {
    u8 pad00[0x0D];
    s8 shift;               /* 0x0D */
    u8 pad0E[0x14 - 0x0E];
    s32 x;                  /* 0x14 */
    s32 y;                  /* 0x18 */
    s32 z;                  /* 0x1C */
    u8 pad20[0x10C - 0x20];
    u8 matrix[0x24];        /* 0x10C */
} GateObj;

extern s32 Math_ApproxDistance3(s32 dx, s32 dy, s32 dz, GateObj *other);
extern void ApplyTransposeMatrixLV(void *matrix, s32 *in, s32 *out);

s32 Gate_GetSideOfObject(GateObj *gate, GateObj *other) {
    s32 limit;
    s32 delta[3];
    s32 dist;

    if (gate->shift > 0) {
        limit = 0x11F8 << gate->shift;
    } else {
        limit = 0x11F8 >> -gate->shift;
    }
    delta[0] = gate->x - other->x;
    delta[1] = gate->y - other->y;
    delta[2] = gate->z - other->z;
    dist = Math_ApproxDistance3(delta[0], delta[1], delta[2], other);
    if (limit < dist) {
        return 0;
    }
    ApplyTransposeMatrixLV(gate->matrix, delta, delta);
    if (delta[2] > 0) {
        return 1;
    }
    return 2;
}
