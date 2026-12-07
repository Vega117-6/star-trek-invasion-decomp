/** Ai_OrderBeamBarrage @ 0x800A9278 (GAME.OVL) [confirmed]
 * Order 13: slot+8 = target ship, slot+0xC*30 = period, slot+0x10..0x18 = beam parameters; creates object
 * Ai_UpdateBeamBarrage (sender obj+0xD0, target obj+0xD8, with serials), mode obj+0x64 = 1 unless the sender is
 * hostile (+0xFC&0x4000) against a target with +0xFC&0x100. Corrects the previous note (arg1 is the target, not
 * a number of bursts).
 */
#include "common.h"

typedef struct Ent { u8 pad0[0x164]; s16 id164; } Ent;
typedef struct Placed { u8 pad0[0x1C]; struct EntW *ent; } Placed;
typedef struct EntW { u8 pad0[0xFC]; s32 flags; u8 pad100[0x64]; s16 id164; } EntW;
typedef struct Args { s32 pad0; Placed *a; Placed *b; s32 n; s32 p0; s32 p1; s32 p2; } Args;
typedef struct Barrage {
    u8 pad0[0x48];
    void *update;
    u8 pad4C[0x54 - 0x4C];
    s32 f54, f58, f5C, f60, f64, f68, f6C, f70;
    u8 pad74[0xB8 - 0x74];
    s32 fB8;
    u8 padBC[0xD0 - 0xBC];
    EntW *entA; s32 idA; EntW *entB; s32 idB;
} Barrage;
extern s32 Ai_IsPlacedObjectAlive();
extern Barrage *Obj_Create(s32 a, s32 b, s32 c, s32 d, s32 e);
extern s32 Math_RandRange(s32 lo, s32 hi);
extern void Ai_UpdateBeamBarrage(void);

void Ai_OrderBeamBarrage(Args *args)
{
    Placed *a = args->a;
    s32 n = args->n;
    Placed *b = args->b;
    s32 total = n * 30;
    s32 p0 = args->p0;
    s32 p1 = args->p1;
    s32 p2 = args->p2;
    Barrage *o;
    s32 *q;

    if (Ai_IsPlacedObjectAlive(a, n) && Ai_IsPlacedObjectAlive(b)) {
        o = Obj_Create(0, 0, 0, 0, 1);
        o->update = Ai_UpdateBeamBarrage;
        o->entA = a->ent;
        o->idA = a->ent->id164;
        o->entB = b->ent;
        o->idB = b->ent->id164;
        o->fB8 = Math_RandRange(total >> 1, total);
        o->f54 = total;
        o->f58 = p0;
        o->f5C = p1;
        o->f60 = p2;
        o->f68 = 0;
        q = &o->f54;
        o->f6C = Math_RandRange(1, 4);
        if ((a->ent->flags & 0x4000) && (b->ent->flags & 0x100)) {
            o->f64 = 0;
            o->f70 = 15;
            o->f6C = Math_RandRange(1, 4);
        } else {
            q[4] = 1;
        }
        q[5] = 0;
    }
}
