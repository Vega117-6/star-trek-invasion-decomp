#include "common.h"
/** Ship_GetHardpointPos @ 0x8007D380 (GAME.OVL) [confirmed]
 * Read: table 8005c9ec[ship+0x160] stride 0x14 (x,y,z shorts; node at +0x10), transformed by node
 * +0x144[node*0x10+4] (matrix +0x10, pos +0x30) or table 8005c9c4 stride 0x3c; scaled with shift ship+0xd; no
 * ship matrix.
 */

void ApplyMatrixLV(void *m, s32 *in, s32 *out);

struct HpTable { s16 *p; s32 pad[24]; };
struct HpTable2 { u8 *p; s32 pad[24]; };
extern struct HpTable D_8005C9EC[];
extern struct HpTable2 D_8005C9C4[];

typedef struct { s32 a, b, c, d; } Vec4W;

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

void Ship_GetHardpointPos(struct Ship *ship, s32 idx, s32 *out) {
    s32 v[3];
    Vec4W o;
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
        u8 *q = D_8005C9C4[ship->type].p;
        q += n * 0x3C;
        o = *(Vec4W *)(q + 8);
    } else {
        ApplyMatrixLV((u8 *)node + 0x10, v, v);
        o.a = node->x;
        o.b = node->y;
        o.c = node->z;
    }
    out[0] = v[0] + o.a;
    out[1] = v[1] + o.b;
    out[2] = v[2] + o.c;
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
}
