/** Ship_GetHardpointPosAnimated @ 0x800AA6DC (GAME.OVL) [confirmed]
 * Read: same read as Ship_GetHardpointPos (8005c9ec step 0x14) but applies the ship matrix +0x10c, scale +0xd
 * and adds position +0x14; callers Ai_UpdateAttack and Weapon_SelectNearestHardpoints.
 */
#include "common.h"

void ApplyMatrixLV(void *m, s32 *in, s32 *out);

struct HpTable { s16 *p; s32 pad[24]; };
struct HpTable2 { u8 *p; s32 pad[24]; };
extern struct HpTable D_8005C9EC[];
extern struct HpTable2 D_8005C9C4[];

struct Node { u8 pad0[0x10]; u8 mtx[0x20]; s32 x, y, z; };
struct Ship {
    u8 pad0[0xD]; s8 shift; u8 pad1[6];
    s32 x, y, z;
    u8 pad2[0xEC];
    u8 mtx[0x20];
    u8 pad3[0x144 - 0x12C];
    u8 *nodes;
    u8 pad4[0x160 - 0x148];
    s16 type;
};

void Ship_GetHardpointPosAnimated(struct Ship *ship, s32 idx, s32 *out) {
    s32 v[3];
    s32 o[3];
    s16 *hp;
    s16 n;
    struct Node *node;
    s32 sh;
    s32 sa;

    hp = (s16 *)((u8 *)D_8005C9EC[ship->type].p + idx * 0x14);
    v[0] = hp[0];
    v[1] = hp[1];
    v[2] = hp[2];
    n = hp[8];
    node = *(struct Node **)(ship->nodes + n * 16 + 4);
    if (node == 0) {
        s32 *q = (s32 *)(D_8005C9C4[ship->type].p + n * 0x3C);
        o[0] = q[2];
        o[1] = q[3];
        o[2] = q[4];
    } else {
        ApplyMatrixLV((u8 *)node + 0x10, v, v);
        o[0] = node->x;
        o[1] = node->y;
        o[2] = node->z;
    }
    out[0] = v[0] + o[0];
    out[1] = v[1] + o[1];
    out[2] = v[2] + o[2];
    ApplyMatrixLV((u8 *)ship + 0x10C, out, out);
    sh = ship->shift;
    sa = __builtin_abs(sh);
    if (sh >= 0) {
        out[0] = out[0] << sa;
        out[1] = out[1] << sa;
        out[2] = out[2] << sa;
    } else {
        out[0] = out[0] >> sa;
        out[1] = out[1] >> sa;
        out[2] = out[2] >> sa;
    }
    out[0] += ship->x;
    out[1] += ship->y;
    out[2] += ship->z;
}
