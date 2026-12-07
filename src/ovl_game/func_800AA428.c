/** Ai_UpdateSpinDown @ 0x800AA428 (GAME.OVL) [confirmed]
 * Decrement callback: mode obj+0x60==0 brings obj+4/6/8 to zero with Math_ApproachZero(.., 0x19); angle mode
 * waits for ext+0x17E/0x180/0x182; closes at zero rotations or when the ship dies.
 */
#include "common.h"

typedef struct Inner {
    u8 pad0[0x178];
    s16 a178, a17A, a17C, a17E, a180, a182;
} Inner;
typedef struct Tgt {
    Inner *inner;
    u8 pad4[8];
    s8 alive;
} Tgt;
typedef struct Obj {
    u8 pad0[4];
    s16 x4, x6, x8;
    u8 padA[0x4C - 0xA];
    void (*fn)(struct Obj *);
    u8 pad50[4];
    s32 v[3];
    s32 w60;
    u8 pad64[0xD0 - 0x64];
    Tgt *tgt;
} Obj;
extern s16 Math_ApproachZero(s16 v, s32 amt);

void Ai_UpdateSpinDown(Obj *self)
{
    Tgt *t = self->tgt;
    s32 *v;
    s32 a;
    Inner *in;

    if (t->alive == 0) {
        self->fn(self);
    } else {
        v = self->v;
        if (self->w60 == 0) {
            if (self->x4 != 0) self->x4 = Math_ApproachZero(self->x4, 25);
            if (self->x6 != 0) self->x6 = Math_ApproachZero(self->x6, 25);
            if (self->x8 != 0) self->x8 = Math_ApproachZero(self->x8, 25);
            if (*(s32 *)&self->x4 == 0 && self->x8 == 0) self->fn(self);
        } else {
            in = t->inner;
            if (in->a17E != 0) {
                a = in->a17E & 0xFFF;
                if (a < self->v[0]) { in->a178 = 0; in->a17E = 0; }
                else self->v[0] = a;
            }
            in = t->inner;
            if (in->a180 != 0) {
                a = in->a180 & 0xFFF;
                if (a < v[1]) { in->a17A = 0; in->a180 = 0; }
                else v[1] = a;
            }
            in = t->inner;
            if (in->a182 != 0) {
                a = in->a182 & 0xFFF;
                if (a < v[2]) { in->a17C = 0; in->a182 = 0; }
                else v[2] = a;
            }
            if (t->inner->a17E == 0 && *(s32 *)&t->inner->a180 == 0) self->fn(self);
        }
    }
}
