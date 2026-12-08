#include "common.h"
/** Obj_Create @ 0x8003064C (SLUS_009.24) [confirmed]
 * Obj_AllocFromPool(class param_5), then clears fields, pos +0x14..+0x1C and +0x20..+0x28 (previous), class
 * +0xC, update +0x48 and +0x50 = Callback_Nop, destructor +0x4C = Obj_Destroy, draw +0x40 = Obj_DrawModel,
 * MATRIX +0x10C = identity, model +0x160, serial +0x164 from 0x80065FA8; allocates ext and part tables.
 */

typedef struct AnimBuf {
    s32 size;
    s32 f4;
    s32 f8;
    s32 fC;
} AnimBuf;

typedef struct PartInfo {
    AnimBuf *buf;
    s16 v8;
    s16 vA;
    s16 vC;
    s8 vE;
    s8 vF;
} PartInfo;

typedef struct Part {
    s32 kind;
    PartInfo info;
} Part;

typedef struct SrcPart {
    u8 pad0[0x20];
    s32 hasBuf;
    s32 f4;
    u8 pad28[0xC];
    s32 flags;
    u8 pad38[0x3C - 0x38];
} SrcPart;

typedef struct Slot {
    s32 a;
    s16 b;
    s16 c;
} Slot;

typedef struct SlotList {
    s32 count;
    Slot *slots;
} SlotList;

typedef struct ModelDef {
    u8 pad0[8];
    s32 hasParts;
    u8 padC[4];
    s16 partCount;
    s16 partsStatic;
    SrcPart *src;
    u8 pad18[0x40 - 0x18];
    s16 slotCount1;
    s16 slotCount2;
    u8 pad44[0x64 - 0x44];
} ModelDef;

typedef struct Obj {
    s32 f0;
    s16 f4;
    s16 f6;
    s16 f8;
    s8 fA;
    s8 fB;
    s8 cls;
    s8 fD;
    s16 fE;
    s16 f10;
    s16 f12;
    s32 x;
    s32 y;
    s32 z;
    s32 x2;
    s32 y2;
    s32 z2;
    s32 f2C;
    s32 f30;
    s32 f34;
    u8 pad38[8];
    void *drawFn;
    u8 pad44[4];
    void *fn48;
    void *fn4C;
    void *fn50;
    u8 pad54[0x9C - 0x54];
    s32 f9C;
    u8 padA0[0xD8 - 0xA0];
    s32 fD8;
    u8 padDC[0xF4 - 0xDC];
    s16 fF4;
    u8 padF6[2];
    s32 fF8;
    s32 fFC;
    s32 f100;
    s32 f104;
    s32 f108;
    u8 matrix[0x30];
    s32 f13C;
    s32 f140;
    Part *parts;
    SlotList *list148;
    s32 f14C;
    SlotList *list150;
    s32 f154;
    s16 f158;
    s16 f15A;
    s16 f15C;
    s16 f15E;
    s16 model;
    s16 f162;
    u16 id;
    u8 pad166;
    u8 f167;
    u8 pad168;
    u8 f169;
} Obj;

extern ModelDef D_8005C9B0[];
extern u16 D_80065FA8[];
extern Obj *Obj_AllocFromPool(s32 cls);
extern void *Mem_Alloc(s32 size);
extern void Math_SetIdentityMatrix(void *m);
extern void Obj_UpdateModelAnims(Obj *o);
extern void Callback_Nop(void);
extern void Obj_Destroy(void);
extern void Obj_DrawModel(void);

Obj *Obj_Create(s32 model, s32 x, s32 y, s32 z, s32 cls) {
    Obj *o;
    s32 hasAnim = 0;
    s32 i;
    s32 flags;
    u8 *m;
    Part *part;
    SrcPart *src;
    Part *parts;
    s32 neg;
    s32 count;
    PartInfo *inf;

    o = Obj_AllocFromPool(cls);
    o->f14C = 0;
    o->fD8 = 0;
    o->parts = 0;
    o->f169 = 0;
    o->list148 = 0;
    o->list150 = 0;
    o->cls = cls;
    o->x2 = x;
    o->x = x;
    o->y2 = y;
    o->y = y;
    o->z2 = z;
    o->z = z;
    o->f34 = 0;
    o->f30 = 0;
    o->f2C = 0;
    o->fn48 = Callback_Nop;
    o->fn4C = Obj_Destroy;
    o->fn50 = Callback_Nop;
    o->f108 = 0;
    o->fFC = 0;
    o->f100 = 0;
    o->f104 = 0;
    o->f12 = 0;
    o->f10 = 0;
    o->fE = 0;
    o->f8 = 0;
    o->f6 = 0;
    o->f4 = 0;
    o->fF4 = 0;
    o->fD = 0;
    o->f140 = 0;
    o->f167 = 0;
    o->f158 = 0;
    o->f15A = 0;
    o->f15C = 0;
    o->f15E = 0;
    if (model != 0) {
        m = o->matrix;
        Math_SetIdentityMatrix(m);
        o->model = model;
        Math_SetIdentityMatrix(m);
        flags = o->fFC;
        o->f162 = 0;
        o->drawFn = Obj_DrawModel;
        o->fB = 0;
        o->fA = 0;
        o->fFC = flags | 0x41;
        if (D_8005C9B0[o->model].hasParts != 0) {
            o->fFC = flags | 0x141;
        }
        if (D_8005C9B0[o->model].partsStatic == 0) {
                parts = Mem_Alloc(D_8005C9B0[o->model].partCount << 4);
                o->parts = parts;
                count = D_8005C9B0[o->model].partCount;
                do { part = parts; } while (0);
                src = D_8005C9B0[o->model].src;
                do { i = 0; } while (0);
                if (count > hasAnim) do {
                    neg = -1;
                    inf = &part->info;
                    inf->v8 = src->f4;
                    inf->vA = 0;
                    part->kind = 0;
                    inf->vC = neg;
                    inf->vE = neg;
                    inf->vF = neg;
                    if (src->flags & 5) {
                        part->kind = 0;
                    } else if (src->flags & 8) {
                        part->kind = 1;
                    } else {
                        part->kind = 3;
                    }
                    inf->buf = 0;
                    if (src->hasBuf != 0) {
                        inf->buf = Mem_Alloc(0x4C);
                        inf->buf->size = 0x30;
                        inf->buf->f4 = 0;
                        inf->buf->f8 = 0;
                        hasAnim = 1;
                        inf->buf->fC = 0;
                    }
                    src++;
                    part++;
                    i++;
                } while (i < D_8005C9B0[o->model].partCount);
        }
        if (D_8005C9B0[o->model].slotCount1 != 0) {
            o->list148 = Mem_Alloc(8);
            o->list148->count = D_8005C9B0[o->model].slotCount1;
            o->list148->slots = Mem_Alloc(o->list148->count << 3);
            for (i = 0; i < o->list148->count; i++) {
                o->list148->slots[i].a = 0x30;
                o->list148->slots[i].b = 0;
                o->list148->slots[i].c = 0x100;
            }
        }
        if (D_8005C9B0[o->model].slotCount2 != 0) {
            o->list150 = Mem_Alloc(8);
            o->list150->count = D_8005C9B0[o->model].slotCount2;
            o->list150->slots = Mem_Alloc(o->list150->count << 3);
            for (i = 0; i < o->list150->count; i++) {
                o->list150->slots[i].a = 0x30;
                o->list150->slots[i].b = 0;
                o->list150->slots[i].c = 0x40;
            }
        }
        if (hasAnim != 0) {
            Obj_UpdateModelAnims(o);
        }
    } else {
        o->model = 0;
        o->drawFn = Callback_Nop;
    }
    o->id = D_80065FA8[0];
    D_80065FA8[0]++;
    if (o->cls == 0) {
        o->cls = 1;
    }
    o->f0 = 0;
    o->f13C = 0;
    o->fF8 = 0;
    o->f154 = 0;
    o->f9C = 0;
    return o;
}
