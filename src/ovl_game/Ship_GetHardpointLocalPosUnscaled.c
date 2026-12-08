#include "common.h"
/** Ship_GetHardpointLocalPosUnscaled @ 0x80084668 (GAME.OVL) [confirmed]
 * Read: like Ship_GetHardpointPos (8005c9ec stride 0x14, node +0x144) but without the scale shift +0xd and
 * without ship matrix/position: returns the point in model space; callers Boss_GetEmitterPositions,
 * EnergyBarrier_Update, Ship_GetNthHardpointOfType.
 */

typedef struct HP { s16 x, y, z; u8 pad[0xA]; s16 bone; u8 pad2[2]; } HP;
typedef struct Bone { s32 a; u8 *mtx; s32 b; s32 c; } Bone;
typedef struct V4 { s32 v[4]; } V4;
typedef struct Rest { s32 pad0, pad1; V4 vec; u8 pad[0x3C - 0x18]; } Rest;
extern HP *D_8005C9EC[];
extern Rest *D_8005C9C4[];
void ApplyMatrixLV(void *m, s32 *in, s32 *out);
typedef struct Ship { u8 pad[0x144]; Bone *bones; u8 pad2[0x18]; s16 type; } Ship;

void Ship_GetHardpointLocalPosUnscaled(Ship *ship, s32 idx, s32 *out) {
    s32 v[3];
    V4 o;
    HP *hp;
    u8 *m;
    s16 bone;
    hp = &D_8005C9EC[ship->type * 25][idx & 0xFFFF];
    v[0] = hp->x; v[1] = hp->y; v[2] = hp->z;
    bone = hp->bone;
    m = ship->bones[bone].mtx;
    if (m == 0) {
        Rest *base = D_8005C9C4[ship->type * 25]; Rest *r = base; r += bone; o = r->vec;
    } else {
        ApplyMatrixLV(m + 0x10, v, v);
        o.v[0] = *(s32 *)(m + 0x30); o.v[1] = *(s32 *)(m + 0x34); o.v[2] = *(s32 *)(m + 0x38);
    }
    out[0] = v[0] + o.v[0];
    out[1] = v[1] + o.v[1];
    out[2] = v[2] + o.v[2];
}
