#include "common.h"
/** Model_ComputeEnvMapUv @ 0x8001C948 (SLUS_009.24) [confirmed]
 * rotates the normals (mesh+4, short count +0xC, >>6) with RotTrans; u,v = projection+0x40 clamped to 0..0x7F
 * and written into the records of the Env GT3 (mesh+0x18, ptr +0x2C) and GT4 (+0x1A, ptr +0x30) lists:
 * environment mapping; not '4 and 5' but the two Env lists.
 */

typedef struct { s32 x, y, z; } EnvVec;
typedef struct { s32 u, v, pad0, pad1; } EnvUv;

extern EnvVec D_80059078[];
extern s32 D_8005B414[];
extern s32 D_8005B418;
extern s32 D_8005B41C;
extern s32 D_8005B430[];
void RotTrans(s16 *in, void *out, void *flag);
void SetRotMatrix(void *m);
void SetTransMatrix(void *m);

typedef struct {
    u8 pad0[4];
    u16 *verts;
    u8 pad8[4];
    s16 vertCount;
    u8 pad0E[10];
    s16 triCount;
    s16 quadCount;
    u8 pad1C[16];
    u8 *tris;
    u8 *quads;
} EnvModel;

void Model_ComputeEnvMapUv(EnvModel *model, void *rot) {
    s16 in[3];
    EnvUv a;
    EnvUv b;
    EnvUv c;
    EnvUv d;
    s32 out[2];
    EnvVec *dst;
    u16 *src;
    s32 i;
    u8 *p;

    D_8005B414[0] = 0;
    D_8005B418 = 0;
    D_8005B41C = 0;
    SetRotMatrix(rot);
    SetTransMatrix(D_8005B414 - 5);
    src = model->verts;
    dst = D_80059078;
    for (i = 0; i < model->vertCount; i++) {
        in[0] = (s32)(src[0] << 16) >> 22;
        in[1] = (s32)(src[1] << 16) >> 22;
        in[2] = (s32)(src[2] << 16) >> 22;
        RotTrans(in, dst, out);
        src += 4;
        dst++;
    }
    SetRotMatrix(D_8005B430);
    SetTransMatrix(D_8005B430);
    p = model->tris;
    for (i = 0; i < model->triCount; i++) {
        a.u = D_80059078[*(s16 *)(p + 6)].x + 0x40;
        a.v = D_80059078[*(s16 *)(p + 6)].y + 0x40;
        if (a.u >= 0x80) a.u = 0x7F; else if (a.u < 0) a.u = 0;
        if (a.v >= 0x80) a.v = 0x7F; else if (a.v < 0) a.v = 0;
        *(s16 *)(p + 0x24) = a.u | (a.v << 8);
        b.u = D_80059078[*(s16 *)(p + 8)].x + 0x40;
        b.v = D_80059078[*(s16 *)(p + 8)].y + 0x40;
        if (b.u >= 0x80) b.u = 0x7F; else if (b.u < 0) b.u = 0;
        if (b.v >= 0x80) b.v = 0x7F; else if (b.v < 0) b.v = 0;
        *(s16 *)(p + 0x28) = b.u | (b.v << 8);
        c.u = D_80059078[*(s16 *)(p + 0xA)].x + 0x40;
        c.v = D_80059078[*(s16 *)(p + 0xA)].y + 0x40;
        if (c.u >= 0x80) c.u = 0x7F; else if (c.u < 0) c.u = 0;
        if (c.v >= 0x80) c.v = 0x7F; else if (c.v < 0) c.v = 0;
        *(s16 *)(p + 0x2C) = c.u | (c.v << 8);
        p += 0x3C;
    }
    p = model->quads;
    for (i = 0; i < model->quadCount; i++) {
        a.u = D_80059078[*(s16 *)(p + 8)].x + 0x40;
        a.v = D_80059078[*(s16 *)(p + 8)].y + 0x40;
        if (a.u >= 0x80) a.u = 0x7F; else if (a.u < 0) a.u = 0;
        if (a.v >= 0x80) a.v = 0x7F; else if (a.v < 0) a.v = 0;
        *(s16 *)(p + 0x2C) = a.u | (a.v << 8);
        b.u = D_80059078[*(s16 *)(p + 0xA)].x + 0x40;
        b.v = D_80059078[*(s16 *)(p + 0xA)].y + 0x40;
        if (b.u >= 0x80) b.u = 0x7F; else if (b.u < 0) b.u = 0;
        if (b.v >= 0x80) b.v = 0x7F; else if (b.v < 0) b.v = 0;
        *(s16 *)(p + 0x30) = b.u | (b.v << 8);
        c.u = D_80059078[*(s16 *)(p + 0xC)].x + 0x40;
        c.v = D_80059078[*(s16 *)(p + 0xC)].y + 0x40;
        if (c.u >= 0x80) c.u = 0x7F; else if (c.u < 0) c.u = 0;
        if (c.v >= 0x80) c.v = 0x7F; else if (c.v < 0) c.v = 0;
        *(s16 *)(p + 0x34) = c.u | (c.v << 8);
        d.u = D_80059078[*(s16 *)(p + 0xE)].x + 0x40;
        d.v = D_80059078[*(s16 *)(p + 0xE)].y + 0x40;
        if (d.u >= 0x80) d.u = 0x7F; else if (d.u < 0) d.u = 0;
        if (d.v >= 0x80) d.v = 0x7F; else if (d.v < 0) d.v = 0;
        *(s16 *)(p + 0x36) = d.u | (d.v << 8);
        p += 0x48;
    }
}
