#include "common.h"
/** Shield_SpawnHit @ 0x800EE830 (GAME.OVL) [confirmed]
 * Exits at once if ship+0xfc & 8 (bubble active); picks a free slot or the oldest in 8011e54c (100 bytes); if
 * the same ship has a hit within 35000 on each axis and it is still young it does not create one, otherwise
 * writes +0 active, +0x2c owner, +0x30/+0x48 color (Shield_GetColor), +0x34 Shield_GetParams record, +0x4c
 * duration (rec+6), +0x58 point and 3x3 base rotated/scaled (+0xc..+0x1c); 5 callers including
 * Beam_HitTestObjects.
 */

typedef struct ShieldParams {
    u8 pad0[6];
    u16 x6;
    u8 pad1[8];
    s16 x10;
    u8 pad2[4];
    s16 x16;
} ShieldParams;

typedef struct ShieldHit {
    s16 active;
    s16 timer;
    s16 x4;
    s16 x6;
    void *x8;
    s16 m[9];
    u8 pad0[14];
    void *owner;
    u32 color;
    ShieldParams *params;
    u8 pad1[16];
    u32 color2;
    s16 x4C;
    s16 x4E;
    s16 *scale;
    s16 *x54;
    s32 pos[3];
} ShieldHit;

typedef struct Ship {
    u8 pad0[0xD];
    u8 x0D;
    u8 pad1[6];
    s32 pos[3];
    u8 pad2[0xDC];
    s32 flags;
    u8 pad3[0xC];
    s32 mat[8];
    u8 pad4[0x160 - 0x10C - 32];
    s16 idx;
} Ship;

extern ShieldHit *D_8011E54C;
extern void *D_8011E544;
extern void *D_80115ED4;
extern void *D_80115ED8;
extern s16 D_8011E164;
extern u8 D_8005BDC4[];
extern u8 D_8005BF84[];
extern u8 D_8005C9B0[];
extern s16 D_80118FB4[];
extern s16 D_8011E550[];
extern s32 D_80118F50[];
extern s32 D_80118F60[];

ShieldParams *Shield_GetParams(void *ship);
u32 Shield_GetColor(void *ship);
void ApplyTransposeMatrixLV(void *mat, s32 *in, s32 *out);
void Math_NormalizeVector(s32 *in, s32 *out);
void OuterProduct12(s32 *a, s32 *b, s32 *out);

void Shield_SpawnHit(Ship *ship, s32 *pos) {
    s32 maxTimer;
    s32 found;
    ShieldHit *best;
    ShieldHit *slot;
    s32 i;
    s32 d;
    s32 v[3];
    s32 u[3];
    s32 w[3];
    s32 t[3];
    s32 ab[3];
    s32 ax, ay, az;
    s32 *axis;
    s16 *scale;
    ShieldParams *params;
    u32 c;

    maxTimer = -1;
    found = 0;
    if (ship->flags & 8) {
        return;
    }
    maxTimer = -1;
    found = 0;
    best = D_8011E54C;
    slot = D_8011E54C;
    for (i = 0; i < 20; i++, slot++) {
        if (slot->active != 0) {
          if (slot->owner == ship && ship != D_8011E544) {
            found = 1;
            d = __builtin_abs(slot->pos[0] - pos[0]);
            if (d <= 0x88B7) {
                d = slot->pos[1] - pos[1];
                d = __builtin_abs(d);
                if (d <= 0x88B7) {
                    d = slot->pos[2] - pos[2];
                    d = __builtin_abs(d);
                    if (d <= 0x88B7) {
                        if (slot->timer < slot->params->x16) {
                            return;
                        }
                    }
                }
            }
          }
        } else {
            best = slot;
        }
        if (maxTimer < slot->timer) {
            if (best == 0) {
                maxTimer = slot->timer;
                best = slot;
            }
        }
    }
    if (found && ship != D_8011E544) {
        slot = D_8011E54C;
        for (i = 0; i < 20; i++, slot++) {
            if (slot->active == 0 || slot->owner != ship) {
                continue;
            }
            slot->timer += 2;
        }
    }
    best->pos[0] = pos[0];
    best->pos[1] = pos[1];
    best->pos[2] = pos[2];
    best->active = 1;
    best->params = Shield_GetParams(ship);
    best->timer = 0;
    best->x4 = 0;
    c = Shield_GetColor(ship);
    best->color2 = c;
    best->color = c;
    {
    s32 b;
    b = best->params->x10; if (b == 0) {
        b = 0x52;
    } else {
        b = 0x2E;
    }
    *(volatile u8 *)((u8 *)best + 0x4B) = b;
    *(volatile u8 *)((u8 *)best + 0x33) = b;
    }
    best->x4C = (*(ShieldParams * volatile *)&best->params)->x6;
    best->owner = ship;
    if (ship == D_80115ED4) {
        best->x8 = D_8005BDC4;
    } else if (ship == D_80115ED8) {
        best->x8 = D_8005BF84;
    } else {
        best->x8 = (u8 *)ship + 0x10C;
    }
    if ((ship == D_80115ED4 && D_8011E164 != 0) || ship == D_8011E544) {
        best->x6 = 1;
    } else {
        best->x6 = 0;
    }
    if (ship == D_80115ED4 && D_8011E164 != 0) {
        best->scale = D_80118FB4;
        best->x54 = D_8011E550;
        best->x4E = 2;
    } else {
        u8 *p = D_8005C9B0 + ship->idx * 0x64;
        best->scale = (s16 *)(p + 0x24);
        best->x54 = (s16 *)(p + 0x2C);
        best->x4E = (s8)ship->x0D;
    }
    v[0] = pos[0] - ship->pos[0];
    v[1] = pos[1] - ship->pos[1];
    v[2] = pos[2] - ship->pos[2];
    ApplyTransposeMatrixLV((u8 *)ship + 0x10C, v, w);
    w[0] = (w[0] << 12) / best->scale[0];
    w[1] = (w[1] << 12) / best->scale[1];
    w[2] = (w[2] << 12) / best->scale[2];
    Math_NormalizeVector(w, w);
    ax = w[0];
    ay = w[1];
    az = w[2];
    axis = D_80118F50;
    if (ax < 0) ax = -ax;
    ay = w[1];
    if (ay < 0) ay = -ay;
    az = w[2];
    if (az < 0) az = -az;
    ab[0] = ax;
    ab[1] = ay;
    ab[2] = az;
    if (ab[0] < ab[1] || ab[0] < ab[2]) {
        axis = D_80118F50;
    } else {
        axis = D_80118F60;
    }
    OuterProduct12(w, axis, u);
    Math_NormalizeVector(u, u);
    OuterProduct12(w, u, t);
    best->m[0] = (u[0] * best->scale[0]) >> 12;
    best->m[3] = (u[1] * best->scale[1]) >> 12;
    best->m[6] = (u[2] * best->scale[2]) >> 12;
    best->m[1] = (w[0] * best->scale[0]) >> 12;
    best->m[4] = (w[1] * best->scale[1]) >> 12;
    best->m[7] = (w[2] * best->scale[2]) >> 12;
    best->m[2] = (t[0] * best->scale[0]) >> 12;
    best->m[5] = (t[1] * best->scale[1]) >> 12;
    best->m[8] = (t[2] * best->scale[2]) >> 12;
}
