#include "common.h"
/** Beam_UpdateEndpoints @ 0x800E5A10 (GAME.OVL) [confirmed]
 * For each beam in list 0x8011E464 (next +0xF4): with flag +8 bit 0 origin +0x70 = M(+0x18) * +0x1C plus the
 * owner position (+0x14, or +0x20 if cam+0x98 == 0); with bit 1 direction = M * +0x40, otherwise +0x40 is
 * already in world space; with bits 2/3 direction toward the target +0x2C/+0x50; endpoints +0x60/+0x80 at length
 * +0x94/+0x98. Hook for the phaser lock-on mod (F044): writing +0x40 before this function orients the beam.
 */

typedef struct V4 { s32 x, y, z, w; } V4;

typedef struct Ship {
    u8 pad0[0x14];
    s32 x, y, z;
    s32 px, py, pz;
    u8 pad2C[0xFC - 0x2C];
    s32 flags;
} Ship;

typedef struct Beam {
    s32 active;
    u8 pad4[4];
    s32 flags;
    u8 pad0C[8];
    Ship *ship;
    void *matrix;
    V4 start;
    Ship *src;
    V4 vec30;
    V4 dir;
    V4 end;
    V4 p60;
    V4 pos;
    V4 p80;
    s32 pad90;
    s32 f94;
    s32 f98;
    u8 pad9C[0xD8 - 0x9C];
    s32 voice;
    u8 padDC[8];
    s32 timer;
    u8 padE8[0xF4 - 0xE8];
    struct Beam *next;
} Beam;

extern void ApplyMatrixLV(void *, void *, void *);
extern s32 Math_ApproxDistance3(s32, s32, s32);
extern void Math_NormalizeVector(void *, void *);
extern void Snd_SetVoice3D(void *, s32, s32);
extern s16 D_8005B5D0;
extern s16 D_8005B680;
extern s32 D_80118884;
extern Beam *D_8011E464;

void Beam_UpdateEndpoints(void) {
    V4 sp;
    Beam *b;
    Ship *ship;
    s32 fl;
    s32 fl2;
    s32 fl3;
    s32 d;

    for (b = D_8011E464; b != 0; b = b->next) {
        if (b->active == 0 || b->ship == 0) {
            continue;
        }
        if (b->voice != 0) {
            Snd_SetVoice3D(&b->pos, b->voice, 8000);
        }
        if (b->timer != 0) {
            b->timer--;
        }
        ship = b->ship;
        if (b->flags & 1) {
            ApplyMatrixLV(b->matrix, &b->start, &b->pos);
            fl = ship->flags;
            if (((fl & 0x20000) && D_8005B5D0 == 0) || ((fl & 0x40000) && D_8005B680 == 0)) {
                b->pos.x += ship->px;
                b->pos.y += ship->py;
                b->pos.z += ship->pz;
            } else {
                b->pos.x += ship->x;
                b->pos.y += ship->y;
                b->pos.z += ship->z;
            }
        } else {
            b->pos = b->start;
        }
        fl2 = b->flags;
        if (fl2 & 8) {
            b->flags = fl2 & ~2;
            ApplyMatrixLV((u8 *)b->src + 0x10C, &b->vec30, &b->end);
            b->end.x += b->src->x;
            b->end.y += b->src->y;
            b->end.z += b->src->z;
            b->flags = (b->flags | 4) & ~8;
        }
        fl3 = b->flags;
        if (fl3 & 0xC) {
            b->flags = fl3 & ~2;
            sp.x = b->end.x - b->pos.x;
            sp.y = b->end.y - b->pos.y;
            sp.z = b->end.z - b->pos.z;
            d = Math_ApproxDistance3(sp.x, sp.y, sp.z);
            b->f94 = d;
            if (b->flags & 0x4000) {
                b->f94 = d * 2;
            }
            Math_NormalizeVector(&sp, &b->dir);
        }
        if (b->flags & 2) {
            ApplyMatrixLV(b->matrix, &b->dir, &sp);
        } else {
            sp = b->dir;
        }
        if ((b->flags & 4) && b->f94 == b->f98) {
            b->p60 = b->end;
            b->p80 = b->end;
        } else {
            b->p60.x = b->pos.x + ((sp.x * b->f94) >> 12);
            b->p60.y = b->pos.y + ((sp.y * b->f94) >> 12);
            b->p60.z = b->pos.z + ((sp.z * b->f94) >> 12);
            b->p80.x = b->pos.x + ((sp.x * b->f98) >> 12);
            b->p80.y = b->pos.y + ((sp.y * b->f98) >> 12);
            b->p80.z = b->pos.z + ((sp.z * b->f98) >> 12);
        }
    }
    D_80118884 = 0;
}
