/** Tractor_Start @ 0x800E0980 (GAME.OVL) [confirmed]
 * Called from Weapon_FireTractorBeam: picks structure 8011e1d0+DAT_80058dcc*200, sets +0x5c=1, saves ship +4 and
 * emitter offset, 9 random strips (+0x8c/+0x9e/+0xb0, colors from 80116b10), Obj_Create with +0x40 draw 800e0d34
 * and +0x54 structure, sound 0x39.
 */
#include "common.h"

typedef struct TractorObj {
    u8 pad0[0x40];
    void *update;
    u8 pad44[0x10];
    void *owner;
} TractorObj;

typedef struct Tractor {
    TractorObj *obj;
    s32 target;
    u16 vec[3];
    u8 pad0E[2];
    s32 f10;
    s32 sound;
    s32 f18;
    u8 pad1C[0x38];
    s32 f54;
    u8 pad58[4];
    s16 active;
    u8 pad5E[2];
    s16 f60;
    s16 f62;
    u8 pad64[4];
    s32 table[9];
    s16 lo[9];
    s16 hi[9];
    s16 speed[9];
    s16 fC2;
    u8 padC4[4];
} Tractor;

s32 Math_RandRange(s32, s32);
s16 Math_RandRangeSigned(s32, s32);
TractorObj *Obj_Create(s32, s32, s32, s32, s32);
s32 Snd_PlayAtPosition(s32, s32);
void func_800E0D34(void);

extern s16 D_80058DCC;
extern s32 D_80116B10[];
extern Tractor D_8011E1D0[];

void Tractor_Start(s32 target, u16 *vec) {
    s32 i;
    s32 k = 0;
    s32 *src;
    s32 *base;
    s32 len;
    s16 v;
    s32 tv;
    u8 *pa;
    u8 *pb;
    Tractor *t = &D_8011E1D0[D_80058DCC];
    TractorObj *obj;

    t->active = 1;
    t->target = target;
    if (vec != 0) {
        t->vec[0] = vec[0];
        t->vec[1] = vec[1];
        t->vec[2] = vec[2];
    } else {
        t->vec[0] = 0;
        t->vec[1] = 0;
        t->vec[2] = 0;
    }
    i = 0;
    pa = (u8 *)t;
    pb = (u8 *)t;
    base = D_80116B10;
    src = base + k;
    t->f18 = 0;
    t->f54 = 0;
    t->f60 = 0;
    t->f62 = 0;
    t->f10 = 0;
    for (; i < 9; i++) {
        len = Math_RandRange(-100, 0x640) + 200;
        v = Math_RandRange(-0x1004, 0x1004 - len);
        *(s16 *)(pb + 0x8C) = v;
        *(s16 *)(pb + 0x9E) = v + len;
        *(s16 *)(pb + 0xB0) = Math_RandRangeSigned(0x3C, 200);
        tv = *src;
        src++;
        if (++k >= 4) {
            src = base;
            k = 0;
        }
        *(s32 *)(pa + 0x68) = tv;
        pa += 4;
        pb += 2 + ((u32)pb >> 31 >> 1);
    }
    obj = Obj_Create(0, 0, 0, 0, 1);
    obj->update = func_800E0D34;
    obj->owner = t;
    t->obj = obj;
    t->fC2 = 0;
    t->sound = Snd_PlayAtPosition(t->target + 0x14, 0x39);
}
