/** Ai_ClearOrders @ 0x800A13B0 (GAME.OVL) [confirmed]
 * Clears the order queue (ext+0x70/0x72, ext+0x74=-1, 14 free slots), clears obj+0xFC 0x200000/0x800, frees the
 * list ext+0x94 with Mem_Free, if not in cockpit/attached sets obj+0x48 = 0x800A1628 and Obj_Detach. Called by
 * Cutscene_FastForwardTimers 80085490 (cutscene skip), not by a script command.
 */
#include "common.h"

typedef struct ListNode {
    u8 pad0[8];
    struct ListNode *next;
} ListNode;

typedef struct Entry {
    u8 pad0[2];
    u8 flag;
    u8 pad3[0x24 - 3];
} Entry;

typedef struct Data {
    u8 pad0[0x5C];
    Entry *entries;
    u8 pad60[0x94 - 0x60];
    ListNode *list;
} Data;

typedef struct Rec {
    u8 pad0[0x70];
    s16 f70;
    s16 f72;
    s16 f74;
} Rec;

typedef struct Obj {
    Data *data;
    s16 f4;
    s16 f6;
    s16 f8;
    u8 padA[2];
    s8 type;
    u8 padD[0x48 - 0xD];
    void *cb48;
    u8 pad4C[0x58 - 0x4C];
    struct Obj *owner;
    void *cb5C;
    u8 pad60[0xFC - 0x60];
    u32 flags;
    u8 pad100[0x130 - 0x100];
    struct Obj *next;
} Obj;

typedef struct Ship {
    u8 pad0[0x1C];
    Obj *obj;
} Ship;

extern void Callback_Nop(void);
extern void func_800A1628(void);
s32 Ai_IsPlacedObjectAlive();
Obj *Obj_GetListHead(s32);
void Mem_Free(void *);
void Obj_Detach(Obj *);

s32 Ai_ClearOrders(Ship *ship) {
    Obj *obj;
    Obj *p;
    ListNode *n;
    ListNode *next;
    s32 i;

    if (Ai_IsPlacedObjectAlive()) {
        obj = ship->obj;
        ((Rec *)obj->data)->f70 = 0;
        ((Rec *)obj->data)->f72 = 0;
        ((Rec *)obj->data)->f74 = -1;
        for (i = 0; i < 14; i++) {
            obj->data->entries[i].flag = 0;
        }
        if (obj->flags & 0x200000) {
            obj->flags ^= 0x200000;
        }
        if (obj->flags & 0x800) {
            obj->flags ^= 0x800;
        }
        if ((obj->flags & 0x61000) == 0x1000) {
            p = Obj_GetListHead(1);
            while (p != 0) {
                if (p->type == 0x69 && p->owner == obj) {
                    p->cb5C = Callback_Nop;
                }
                p = p->next;
            }
        }
        if (obj->data->list != 0) {
            n = obj->data->list->next;
            if (n != 0) {
                do {
                    next = n;
                    n = n->next;
                    Mem_Free(next);
                } while (n != 0);
            }
            Mem_Free(obj->data->list);
            obj->data->list = 0;
        }
        if (!(obj->flags & 0x60000)) {
            obj->cb48 = func_800A1628;
            Obj_Detach(ship->obj);
        }
        if (!(obj->flags & 0x1000)) {
            obj->flags &= 0xFDFFFFFF;
        }
        obj->f8 = 0;
        obj->f6 = 0;
        obj->f4 = 0;
    }
    return 1;
}
