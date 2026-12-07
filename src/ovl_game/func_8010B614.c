/** Fx_RebaseDebrisTrail @ 0x8010B614 (GAME.OVL) [confirmed]
 * Called by Fx_UpdateDebris when |dx|,|dy|,|dz| (OR) between position +4..+0xC and reference +0x28..+0x30
 * exceeds 0x1FFF: subtracts the displacement from the 16 trail points (short xyz at +0x38, stride 0xC) and moves
 * reference +0x28 to the position, so points stay relative and fit into shorts.
 */
#include "common.h"

typedef struct P { u16 x, y, z, a, b, c; } P;
typedef struct O { u8 pad0[4]; s32 px, py, pz; u8 pad10[0x18]; s32 qx, qy, qz; s32 pad34; P t[16]; } O;void Fx_RebaseDebrisTrail(O *o) {
    u16 d[3];
    s32 i;
    P *p;
    d[0] = o->px - o->qx;
    d[1] = o->py - o->qy;
    d[2] = o->pz - o->qz;
    i = 0; p = o->t;
    for (; i < 16; i++) {
        p->x -= d[0];
        p->y -= d[1];
        p->z -= d[2];
        p++;
    }
    o->qx = o->px;
    o->qy = o->py;
    o->qz = o->pz;
}
