/** Fx_CreateAttachedSparkJets @ 0x80027560 (SLUS_009.24) [confirmed]
 * Obj_Create(0,0,0,0) with callback +0x40 = Fx_UpdateAttachedSparkJets and destructor +0x4C =
 * Fx_DestroyAttachedSparkJets; Mem_Alloc(0x248) at +0x9C: parent (param_1), local offset (param_2, 3 words at
 * +4), colour param_3 with channel*256/10 steps (shorts +0x24/26/28), number of jets param_6 (if >15 becomes 14;
 * jets of 0x24 bytes from +0x2C), param_4 at +0x1C, max wait param_5 at +0x20 with initial timer
 * Math_RandRange(1,param_5), jet duration +0x2A=10; no caller found in the decompile (neither in exe nor
 * overlay).
 */
#include "common.h"

typedef struct Jet {
    s32 pad[5];
    s32 delay;
    s32 pad1;
    s16 a;
    s16 b;
    s16 c;
    s16 pad2;
} Jet;

typedef struct SparkJets {
    s32 owner;
    s32 x;
    s32 y;
    s32 z;
    s32 pad10;
    s32 flags;
    s32 count;
    s32 arg3;
    s32 arg4;
    s16 step24;
    s16 step26;
    s16 step28;
    s16 divisor;
    s32 pad2c[0];
    Jet jets[16];
} SparkJets;

void *Obj_Create(s32, s32, s32, s32, s32);
void *Mem_Alloc(s32);
s32 Math_RandRange(s32, s32);
extern void Fx_UpdateAttachedSparkJets();
extern void Fx_DestroyAttachedSparkJets();

void *Fx_CreateAttachedSparkJets(s32 owner, s32 *pos, s32 flags, s32 a3, s32 a4, s32 count) {
    u8 *obj;
    SparkJets *d;
    s32 i;
    s32 ten;
    s32 q1;
    s32 z;

    if (count >= 0x10) {
        count = 0xE;
    }
    obj = Obj_Create(0, 0, 0, 0, 1);
    *(void **)(obj + 0x40) = Fx_UpdateAttachedSparkJets;
    *(void **)(obj + 0x4C) = Fx_DestroyAttachedSparkJets;
    d = Mem_Alloc(0x248);
    q1 = (flags & 0xFF) << 8;
    ten = 10;
    q1 = q1 / ten;
    *(SparkJets **)(obj + 0x9C) = d;
    d->owner = owner;
    d->x = pos[0];
    d->y = pos[1];
    z = pos[2];
    d->divisor = 0xA;
    d->flags = flags;
    d->count = count;
    d->arg3 = a3;
    d->arg4 = a4;
    d->z = z;
    d->step24 = q1;
    d->step26 = (flags & 0xFF00) / d->divisor;
    d->step28 = (s32)(((u32)flags >> 8) & 0xFF00) / d->divisor;
    for (i = 0; i < count; i++) {
        d->jets[i].delay = Math_RandRange(1, a4);
        d->jets[i].c = 0;
        d->jets[i].b = 0;
        d->jets[i].a = 0;
    }
    return obj;
}
