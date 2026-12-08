#include "common.h"
/** Obj_UpdateAll @ 0x80031084 (SLUS_009.24) [confirmed]
 * For each active object (list 0x80065F4C, link +0x130): saves pos +0x14 to +0x20 if (+0xFC&0x60000)==0,
 * Trail_Register, update callback +0x48, integrates rotation deltas +0xE/+0x10/+0x12 into MATRIX +0x10C
 * (RotMatrixYXZ/MulMatrix0), counter +0x162. Called from Game_Main.
 */

typedef struct Owner {
    u8 pad00[0x4C];
    void *f4C;
    u8 pad50[0x8A];
    u16 counter;
    u8 padDC[0x9C];
    u16 f178;
    u16 f17A;
    u16 f17C;
    u16 f17E;
    u16 f180;
    u16 f182;
} Owner;

typedef struct Obj {
    Owner *owner;
    u16 spin04;
    u16 spin06;
    u16 spin08;
    u8 pad0A[2];
    s8 active;
    u8 pad0D;
    u16 ang0E;
    u16 ang10;
    u16 ang12;
    s32 pos[3];
    s32 prev[3];
    u8 pad2C[0x1C];
    void (*update)(struct Obj *);
    u8 pad4C[0x94];
    s16 matE0[9];
    u8 padF2[2];
    u16 fadeRot;
    s16 delay;
    u8 padF8[4];
    u32 flags;
    u8 pad100[4];
    u32 flags2;
    u8 pad108[4];
    s16 mat[9];
    u8 pad11E[0x12];
    struct Obj *next;
    u8 pad134[0x2E];
    u16 wobble;
} Obj;

extern Obj *D_80065F4C;
extern s32 D_8005695C;

void Trail_Register(s32 *pos, void *a, s16 *mat);
void RotMatrixYXZ(s16 *rot, s16 *m);
void MulMatrix0(s16 *a, s16 *b, s16 *c);
void Math_MulMatrixTransposeRight(s16 *a, s16 *b, s16 *c);
void Math_OrthonormalizeMatrix(s16 *m);

void Obj_UpdateAll(void) {
    Obj *o;
    s16 rot[3];
    s16 m[16];
    s16 a;

    for (o = D_80065F4C; o != 0; o = o->next) {
        if (o->active != 0) {
            if (!(o->flags & 0x60000)) {
                o->prev[0] = o->pos[0];
                o->prev[1] = o->pos[1];
                o->prev[2] = o->pos[2];
            }
            if (o->owner != 0) {
                if (o->owner->counter != 0) {
                    o->owner->counter = o->owner->counter - 1;
                }
                if (o->owner->f4C != 0) {
                    Trail_Register(o->pos, o->owner->f4C, o->mat);
                }
                if (o->flags2 & 0x1000000) {
                    o->owner->f17E = o->owner->f17E + o->owner->f178;
                    o->owner->f180 = o->owner->f180 + o->owner->f17A;
                    o->owner->f182 = o->owner->f182 + o->owner->f17C;
                }
            }
            o->update(o);
            if (o->flags & 1) {
                a = o->fadeRot;
                if (a != 0) {
                    o->fadeRot = a - (a >> 4);
                    if ((s16)o->fadeRot < 0x100) {
                        o->fadeRot = 0;
                    }
                    rot[0] = -((s16)o->fadeRot >> 8);
                    rot[1] = 0;
                    rot[2] = 0;
                    RotMatrixYXZ(rot, m);
                    MulMatrix0(o->matE0, m, m);
                    Math_MulMatrixTransposeRight(m, o->matE0, m);
                    MulMatrix0(m, o->mat, o->mat);
                    Math_OrthonormalizeMatrix(o->mat);
                }
                o->ang0E = o->ang0E + o->spin04;
                o->ang10 = o->ang10 + o->spin06;
                o->ang12 = o->ang12 + o->spin08;
                if ((s16)o->ang0E != 0 || *(s32 *)&o->ang10 != 0) {
                    rot[0] = o->ang10;
                    rot[1] = o->ang0E;
                    rot[2] = o->ang12;
                    RotMatrixYXZ(rot, m);
                    MulMatrix0(o->mat, m, o->mat);
                    o->ang12 = 0;
                    o->ang10 = 0;
                    o->ang0E = 0;
                    o->wobble = o->wobble - 1;
                    if ((s16)o->wobble <= 0) {
                        Math_OrthonormalizeMatrix(o->mat);
                        D_8005695C = (-D_8005695C >> 3) ^ (D_8005695C << 5);
                        o->wobble = (D_8005695C & 7) + 4;
                    }
                }
            }
            if (o->delay > 0) {
                o->delay = o->delay - 1;
            }
        } else {
            o->update(o);
        }
    }
}
