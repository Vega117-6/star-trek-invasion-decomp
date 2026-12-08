#include "common.h"
/** Ai_PushOrder @ 0x800982B4 (GAME.OVL) [confirmed]
 * Read: if the object is alive, copies type (+0), priority (+3), object (+4) and 7 arguments (+8..+0x20) into
 * the slot; the index queue is ext+0x60..0x6D: if ext+0x74 != current frame (DAT_800569BC) ext+0x72 = 0, and the
 * index is inserted at position ext+0x72 shifting older ones forward (orders of the same frame stay in order and
 * precede older ones); ext+0x70++; sets obj+0xFC|=0x200000.
 */

typedef struct OrderList {
    u8 pad0[0x5C];
    u8 *slots;
    u8 order[0x10];
    s16 count;
    s16 pos;
    s16 frame;
} OrderList;
typedef struct Entity {
    u8 pad[0x1C];
    OrderList *list;
} Entity;
typedef struct Owner {
    OrderList *list;
    u8 pad[0xF8];
    u32 flags;
} Owner;
typedef struct Slot {
    s16 id;
    u8 pad2;
    u8 kind;
    void *owner;
    s32 w[7];
} Slot;

s32 Ai_AllocOrderSlot(void *);
void Ai_ClearOrderFlags(void *);
s32 Ai_IsPlacedObjectAlive();
extern s16 D_80058DCA;
extern s16 D_80058DCE;
extern struct { s16 value; } D_80058DDE;
extern s16 D_80059066;
extern s32 g_FrameCounter;

void func_800982B4(void *arg0, s32 arg1, s32 *arg2, s8 arg3) {
    Owner *o;
    Slot *s;
    s32 idx;
    s32 i;

    if (D_80058DCE == 0 && D_80059066 < D_80058DCA && Ai_IsPlacedObjectAlive() != 0) {
        o = *(Owner **)((u8 *)arg0 + 0x1C);
        if (o->list->frame != g_FrameCounter) {
            D_80058DDE.value = 1;
            o->list->frame = g_FrameCounter;
            o->list->pos = 0;
            *(u32 *)((u8 *)o + 0xFC) |= 0x200000;
        }
        idx = Ai_AllocOrderSlot(o);
        s = (Slot *)(o->list->slots + idx * 0x24);
        s->id = arg1;
        s->kind = arg3;
        do { s->owner = arg0; } while (0);
        s->w[0] = *arg2++;
        s->w[1] = *arg2++;
        s->w[2] = *arg2++;
        s->w[3] = *arg2++;
        s->w[4] = *arg2++;
        s->w[5] = arg2[0];
        s->w[6] = arg2[1];
        Ai_ClearOrderFlags(o);
        i = o->list->count;
        if (i != 0) {
            for (;;) {
                i--;
                if (i < o->list->pos) break;
                o->list->order[i + 1] = o->list->order[i];
            }
        }
        o->list->order[o->list->pos] = idx;
        o->list->pos++;
        o->list->count++;
    }
}
