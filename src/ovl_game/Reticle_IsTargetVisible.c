#include "common.h"
/** Reticle_IsTargetVisible @ 0x800F4C08 (GAME.OVL) [confirmed]
 * Returns 0 if (obj+0xFC&0x8000000)==0 and 8005BE3A==0, if flag 0x10, if hull obj+0x3C<1 or if the projected
 * depth exceeds 549999; without obj+0xD bit7 checks the box param_3/4 and on first exit from view 1 calls
 * Voice_Queue(0x772).
 */

typedef struct Slot {
    u8 pad0[0xC];
    s16 mode;
    u8 padE[0x92 - 0xE];
    s16 f92;
    u8 pad94[0x1BA - 0x94];
    s16 f1BA;
    u8 pad1BC[4];
} Slot;

typedef struct Cam {
    u8 pad[8];
    s32 pos[3];
} Cam;

typedef struct Target {
    u8 pad0[0xD];
    s8 sign;
    u8 padE[6];
    s32 pos[3];
    u8 pad20[0x3C - 0x20];
    s32 life;
    u8 pad40[0xFC - 0x40];
    u32 flags;
} Target;

extern s16 D_80058DCA;
extern s16 D_80058DCC;
extern s32 D_8005B414[];
extern s32 D_8005B418;
extern s32 D_8005B41C;
extern s16 D_8005BD64;
extern Slot D_8005BDA8[];
extern s16 D_8005C36A;
extern s16 D_8005C36E;
extern Cam *g_CurrentCamera;

extern void SetRotMatrix(void *m);
extern void SetTransMatrix(void *m);
extern s32 RotTransPers(s16 *v, s16 *xy, s32 *a, s32 *b);
extern void Voice_Queue(s32 id);

s32 Reticle_IsTargetVisible(Target *t, s16 *xy, s32 rx, s32 ry) {
    s32 d[3];
    s16 sv[3];
    s16 ab[2];
    s32 sp30, sp34;
    Slot *slot;
    Cam *cam;
    s32 sh, m, dx, dy, dz;
    s32 *mat;
    s32 *p;
    s32 ax, ay;
    s16 cx, cy;
    u32 flags;

    slot = &D_8005BDA8[D_80058DCC];
    flags = t->flags;
    if (!(flags & 0x08000000) && slot->f92 == 0) return 0;
    if (flags & 0x10) return 0;
    if (t->life <= 0) goto ret0;
    if (slot->mode == 1) {
        if (D_80058DCA == 2) {
            if (D_8005BD64 == 0) {
                rx += 0x1E;
                ry -= 0x36;
            } else {
                rx -= 0x50;
                ry += 0xF;
            }
        } else {
            rx += 0x1E;
            ry += 0xF;
        }
    }
    cam = g_CurrentCamera;
    d[0] = t->pos[0] - cam->pos[0];
    sh = 0;
    d[1] = t->pos[1] - cam->pos[1];
    d[2] = t->pos[2] - cam->pos[2];
    m = (__builtin_abs(d[0]) | __builtin_abs(d[1]) | __builtin_abs(d[2])) >> 14;
    if (m != 0) {
        do {
            m >>= 1;
            sh++;
        } while (m != 0);
    }
    p = D_8005B414;
    mat = p - 5;
    p[0] = 0;
    D_8005B418 = 0;
    D_8005B41C = 0;
    sv[0] = d[0] >> sh;
    sv[1] = d[1] >> sh;
    sv[2] = d[2] >> sh;
    SetRotMatrix(mat);
    SetTransMatrix(mat);
    if ((RotTransPers(sv, xy, &sp30, &sp34) << (sh + 2)) > 0x8646F) return 0;
    if (t->sign >= 0) return 1;
    ab[0] = __builtin_abs(xy[0] - D_8005C36A);
    ab[1] = __builtin_abs(xy[1] - D_8005C36E);
    if (!(rx < ab[0] || ry < ab[1])) return 1;
    if (slot->mode != 1) return 1;
    if (slot->f1BA != 0) return 1;
    slot->f1BA = 1;
    Voice_Queue(0x772);
ret0:
    return 0;
}
