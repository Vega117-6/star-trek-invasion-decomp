#include "common.h"
/** Debris_UpdateChunk @ 0x800883D4 (GAME.OVL) [confirmed]
 * Verified, previous note corrected (does not call Debris_UpdateDrift: Ship_UpdateBreakApartController does):
 * each seam has 4 states: 0 = the two cursors advance (Fx_StepSeamCrawler) and widths grow +0xF/frame (max 800)
 * until all are non-zero -> state 1 (timer 0x2D, Snd_PlayExplosion(pos,3)); 1 = widths and colors +0x50
 * (Gfx_ScaleColor with factor +0x54 decreasing by 2) until colors are zero or timer 0 -> state 2 (timer 10,
 * colors 0x88DD, section velocity +0x58..+0x60 random x600>>12, Fx_AddScreenFlash(0xCC,0xCC,0xCC)); 2 = widths
 * -0x1E and factor -0x80 per frame, at widths<=0 zeroes and goes to state 3 (final, +0xB8=0). Then the section
 * follows the parent (+0xD0, copies matrix and offset +0x7C..+0x84) or moves with +0xAC..*(+0x70>>8). Installed
 * in +0x48 by Ship_BreakApart (r.139)
 */

typedef struct {
    s32 x, y, z;
} Vec3;

typedef struct Piece {
    s16 state;                  /* 0x00 */
    s16 timer;                  /* 0x02 */
    u8 crawlerA[0x0C];          /* 0x04 */
    s32 *info;                  /* 0x10 */
    u8 pad14[0x28 - 0x14];
    u8 crawlerB[0x4C - 0x28];   /* 0x28 */
    s16 *size;                  /* 0x4C */
    u32 *color;                 /* 0x50 */
    s16 *fade;                  /* 0x54 */
    struct Piece *next;         /* 0x58 */
} Piece;

typedef struct Obj {
    u8 pad0[0xD];
    s8 shift;                   /* 0x0D */
    u8 pad0E[6];
    Vec3 vel;                   /* 0x14 */
    u8 pad20[0x48 - 0x20];
    void *update;               /* 0x48 */
    u8 pad4C[0x54 - 0x4C];
    Piece *pieces;              /* 0x54 */
    Vec3 dir;                   /* 0x58 */
    u8 pad64[0x70 - 0x64];
    s32 f70;                    /* 0x70 */
    u8 pad74[0x7C - 0x74];
    Vec3 base;                  /* 0x7C */
    u8 pad88[0xAC - 0x88];
    Vec3 push;                  /* 0xAC */
    s32 fB8;                    /* 0xB8 */
    u8 padBC[0xC4 - 0xBC];
    u8 matA[0x0C];              /* 0xC4 */
    u8 padD0a[0xD0 - 0xD0];
    u8 padC4b[0xD0 - 0xD0];
    struct Obj *parent;         /* 0xD0 */
    u8 padD4[0xFC - 0xD4];
    u32 flags;                  /* 0xFC */
    u8 pad100[0x10C - 0x100];
    u8 mat[0x20];               /* 0x10C */
} Obj;

extern void Debris_UpdateDrift();
extern void Fx_StepSeamCrawler(void *crawler, s16 *size);
extern u32 Gfx_ScaleColor(u32 color, s32 scale);
extern void Snd_PlayExplosion(Vec3 *pos, s32 kind);
extern void ApplyMatrix(void *m, void *v, Vec3 *out);
extern void ApplyMatrixLV(void *m, Vec3 *v, Vec3 *out);
extern s32 Math_RandRange(s32 lo, s32 hi);
extern void VectorNormal(Vec3 *in, Vec3 *out);
extern void Fx_AddScreenFlash(s32 r, s32 g, s32 b);
extern void memset_80042F00(void *p, s32 v, s32 n);
extern void Math_CopyMatrixRot(void *src, void *dst);

void Debris_UpdateChunk(Obj *o)
{
    Piece *p;
    s32 i;
    s32 count;
    s32 done;
    s32 one;
    s32 st;
    s32 *info;

    if (o->pieces) {
        p = o->pieces;
        one = 1;
        do {
            p->timer--;
            st = p->state;
            if (st == one) goto c1;
            if (st < 2) {
                if (st == 0) goto c0;
                goto next;
            }
            if (st == 2) goto c2;
            goto next;
            c0:
                Fx_StepSeamCrawler(p->crawlerA, p->size);
                Fx_StepSeamCrawler(p->crawlerB, p->size);
                done = 1;
                for (i = 0; i < *p->info; i++) {
                    if (p->size[i] > 0) {
                        p->size[i] += 15;
                        if (p->size[i] > 0x320) {
                            p->size[i] = 0x320;
                        }
                        p->color[i] = Gfx_ScaleColor(p->color[i], p->fade[i]);
                        p->fade[i] -= 2;
                    }
                    if (p->size[i] == 0) {
                        done = 0;
                        info = 0;
                    }
                }
                if (done == one) {
                    p->state = done;
                    p->timer = 0x2D;
                    Snd_PlayExplosion(&o->vel, 3);
                }
                goto next;
            c1:
                done = 1;
                for (i = 0; i < *p->info; i++) {
                    p->size[i] += 15;
                    if (p->size[i] > 0x320) {
                        p->size[i] = 0x320;
                    }
                    p->color[i] = Gfx_ScaleColor(p->color[i], p->fade[i]);
                    p->fade[i] -= 2;
                    if (p->color[i] != 0) {
                        done = 0;
                        info = 0;
                    }
                }
                if (done == one || p->timer <= 0) {
                    p->state = 2;
                    p->timer = 10;
                    for (i = 0; i < *p->info; i++) {
                        p->color[i] = 0x88DD;
                        p->fade[i] = 0xFFF;
                    }
                    ApplyMatrix(o->mat, o->matA, &o->dir);
                    o->dir.x += Math_RandRange(-300, 300);
                    o->dir.y += Math_RandRange(-300, 300);
                    o->dir.z += Math_RandRange(-300, 300);
                    VectorNormal(&o->dir, &o->dir);
                    o->dir.x = (o->dir.x * 600) >> 12;
                    o->dir.y = (o->dir.y * 600) >> 12;
                    o->dir.z = (o->dir.z * 600) >> 12;
                    o->dir.x += Math_RandRange(-10, 10);
                    o->dir.y += Math_RandRange(-10, 10);
                    o->dir.z += Math_RandRange(-10, 10);
                    Fx_AddScreenFlash(0xCC, 0xCC, 0xCC);
                }
                goto next;
            c2:
                done = 1;
                for (i = 0; i < *p->info; i++) {
                    p->color[i] = Gfx_ScaleColor(p->color[i], p->fade[i]);
                    p->fade[i] -= 0x80;
                    p->size[i] -= 0x1E;
                    if (p->size[i] > 0) {
                        done = 0;
                        info = 0;
                    }
                }
                if (done) {
                    info = p->info;
                    memset_80042F00(p->size, 0, *info * 2);
                    for (i = 0; i < *info; i++) {
                        p->color[i] = 0x88DD;
                    }
                    for (i = 0; i < *info; i++) {
                        p->fade[i] = 0xFFF;
                    }
                    p->state = 3;
                    o->fB8 = 0;
                }
            next:
            p = p->next;
        } while (p);
        if (o->update != Debris_UpdateDrift) {
            p = o->pieces;
            if (p) {
                do {
                    p = p->next;
                } while (p);
            }
        }
    }
    if (o->parent && (o->parent->flags & 0x800)) {
        Math_CopyMatrixRot(o->parent->mat, o->mat);
        o->vel.x = o->base.x;
        o->vel.y = o->base.y;
        o->vel.z = o->base.z;
        if (o->shift > 0) {
            o->vel.x = o->vel.x << o->shift;
            o->vel.y = o->vel.y << o->shift;
            o->vel.z = o->vel.z << o->shift;
        } else {
            o->vel.x = o->vel.x >> o->shift;
            o->vel.y = o->vel.y >> o->shift;
            o->vel.z = o->vel.z >> o->shift;
        }
        ApplyMatrixLV(o->mat, &o->vel, &o->vel);
        o->vel.x += o->parent->vel.x;
        o->vel.y += o->parent->vel.y;
        o->vel.z += o->parent->vel.z;
    } else if (o->f70) {
        o->vel.x += (o->push.x * (o->f70 >> 8)) >> 12;
        o->vel.y += (o->push.y * (o->f70 >> 8)) >> 12;
        o->vel.z += (o->push.z * (o->f70 >> 8)) >> 12;
    }
}
