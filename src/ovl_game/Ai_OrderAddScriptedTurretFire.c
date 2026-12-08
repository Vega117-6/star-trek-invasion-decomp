#include "common.h"
/** Ai_OrderAddScriptedTurretFire @ 0x800AB2CC (GAME.OVL) [confirmed]
 * Order 36: if the model has a type 1 weapon point (table 8005C9EC, +0x12==1) adds an 0x18-byte entry (radius
 * arg1*3000, period arg2*30, variation arg3/arg4, set arg5) to the turret list ext+0x98, used by
 * Ai_FireTurretAtSet.
 */

typedef struct Node { s32 f0; s32 f4; struct Node *next; s16 fC; s16 pad; s16 f10; s16 f12; s16 f14; s16 f16; } Node;
typedef struct Ship { u8 pad[0x98]; Node *orders; } Ship;
typedef struct Obj { Ship *ship; u8 pad[0x15C]; s16 type; } Obj;
typedef struct Entry { u8 pad[0x12]; s16 f12; } Entry;
typedef struct Def { u8 pad[0x36]; s16 count; u8 pad38[4]; Entry *entries; u8 pad40[0x24]; } Def;
typedef struct Args { s32 pad0; Obj *target; s32 f8; s32 fC; s32 f10; s32 f14; s32 f18; } Args;
extern Def D_8005C9B0[];
extern s32 Ai_IsPlacedObjectAlive(Obj *);
extern Node *Mem_Alloc(s32);
extern s16 Math_RandRange(s32, s32);
extern void Ai_FinishOrder(Obj *);

void Ai_OrderAddScriptedTurretFire(Args *a) {
    s32 unused[2];
    Obj *target;
    Obj *s1;
    Node *n;
    Node *p;
    Def *def;
    Entry *e;
    s32 i;
    s32 found;
    s16 count;
    s32 f8, f10, f14, f18, idx;
    s32 f1E;
    target = a->target;
    f8 = a->f8;
    f1E = a->fC * 30;
    f10 = a->f10;
    f14 = a->f14;
    f18 = a->f18;
    if (Ai_IsPlacedObjectAlive(target)) {
        i = 0;
        s1 = *(Obj **)((u8 *)target + 0x1C);
        def = &D_8005C9B0[s1->type];
        count = def->count;
        e = def->entries;
        found = 0;
        if (count > 0) {
            do {
                if (e->f12 == 1) found = 1;
                i++;
                e = (Entry *)((u8 *)e + 0x14);
            } while (i < count);
        }
        if (found) {
            n = Mem_Alloc(0x18);
            n->next = 0;
            p = s1->ship->orders;
            if (p == 0) {
                s1->ship->orders = n;
            } else {
                while (p->next != 0) p = p->next;
                p->next = n;
            }
            n->fC = 1;
            n->f0 = f8 * 0xBB8;
            n->f10 = f1E;
            n->f12 = Math_RandRange(0, f1E);
            n->f14 = f10;
            n->f16 = f14;
            n->f4 = f18;
            Ai_FinishOrder(s1);
        } else {
            Ai_FinishOrder(s1);
        }
    }
}
