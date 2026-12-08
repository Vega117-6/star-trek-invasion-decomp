#include "common.h"
/** Obj_Destroy @ 0x80030BF8 (SLUS_009.24) [confirmed]
 * Frees with Mem_Free the ext buffers (+0x4,+0x5C,+0xA4,+0x15C..+0x168, lists +0x94/+0x98/+0x9C), Trail_FreeAll,
 * Obj_UnregisterModel and the object blocks at +0x144..+0x154; if class!=0 goes to Obj_UpdateCountdownDestroy,
 * otherwise queues at 0x80065E30.
 */

typedef struct ListNode8 {
    u8 pad0[8];
    struct ListNode8 *next;
} ListNode8;

typedef struct ListNode48 {
    u8 pad0[0x48];
    struct ListNode48 *next;
} ListNode48;

typedef struct ListNode10 {
    u8 pad0[0x10];
    struct ListNode10 *next;
} ListNode10;

typedef struct ObjDef {
    u8 pad0[4];
    void *buf4;
    u8 pad8[0x44];
    s32 trail;
    u8 pad50[0xC];
    void *buf5C;
    u8 pad60[0x1C];
    void *buf7C;
    u8 pad80[0x14];
    ListNode8 *list94;
    ListNode8 *list98;
    ListNode48 *list9C;
    u8 padA0[4];
    void *bufA4;
    u8 padA8[0xB4];
    void *buf15C;
    void *buf160;
    void *buf164;
    void *buf168;
} ObjDef;

typedef struct ObjBuf {
    u8 pad0[4];
    void *data;
} ObjBuf;

typedef struct ObjEntry {
    u8 pad0[4];
    void *data;
    u8 pad8[8];
} ObjEntry;

typedef struct Obj {
    ObjDef *def;
    u8 pad4[8];
    s8 flag;
    u8 padD[0x33];
    void (*onUpdate)();
    u8 pad44[4];
    void (*onDestroy)();
    u8 pad4C[0x6C];
    s32 state;
    u8 padBC[0x40];
    s32 fC;
    s32 f100;
    s32 f104;
    u8 pad108[0x3C];
    ObjEntry *entries;
    ObjBuf *buf148;
    ObjBuf *buf14C;
    ObjBuf *buf150;
    ListNode10 *list154;
    u8 pad158[8];
    s16 slot;
    u8 pad162[2];
    s16 f164;
} Obj;

typedef struct ModelSlot {
    u8 pad0[0x10];
    s16 numParts;
    u8 pad12[0x52];
} ModelSlot;

extern ModelSlot D_8005C9B0[];
extern s16 D_80065FA6[];
extern void Obj_UpdateCountdownDestroy();
extern void Callback_Nop();
void Mem_Free(void *);
void Trail_FreeAll(Obj *);
void Obj_UnregisterEngineMesh(Obj *);

void Obj_Destroy(Obj *obj) {
    s32 unused[2];
    ObjDef *def;
    ListNode8 *n8;
    ListNode48 *n48;
    ListNode10 *n10;
    ObjEntry *e;
    s32 i;
    u16 tmp;

    obj->f104 = 0;
    obj->f100 = 0;
    obj->fC = 0;
    if (obj->def != 0) {
        if (obj->def->buf7C != 0) {
            Mem_Free(obj->def->buf7C);
        }
        if (obj->def->buf4 != 0) {
            Mem_Free(obj->def->buf4);
        }
        if (obj->def->trail != 0) {
            Trail_FreeAll(obj);
        }
        if (obj->def->buf5C != 0) {
            Mem_Free(obj->def->buf5C);
        }
        if (obj->def->bufA4 != 0) {
            Mem_Free(obj->def->bufA4);
        }
        if (obj->def->buf15C != 0) {
            Mem_Free(obj->def->buf15C);
        }
        if (obj->def->buf160 != 0) {
            Mem_Free(obj->def->buf160);
        }
        if (obj->def->buf164 != 0) {
            Mem_Free(obj->def->buf164);
        }
        if (obj->def->buf168 != 0) {
            Mem_Free(obj->def->buf168);
            obj->def->buf168 = 0;
        }
        if (obj->def->list9C != 0) {
            n48 = obj->def->list9C->next;
            if (n48 != 0) {
                do {
                    ListNode48 *cur = n48;
                    n48 = n48->next;
                    Mem_Free(cur);
                } while (n48 != 0);
            }
            Mem_Free(obj->def->list9C);
            obj->def->list9C = 0;
        }
        if (obj->def->list94 != 0) {
            n8 = obj->def->list94->next;
            if (n8 != 0) {
                do {
                    ListNode8 *cur = n8;
                    n8 = n8->next;
                    Mem_Free(cur);
                } while (n8 != 0);
            }
            Mem_Free(obj->def->list94);
            obj->def->list94 = 0;
        }
        if (obj->def->list98 != 0) {
            n8 = obj->def->list98->next;
            if (n8 != 0) {
                do {
                    ListNode8 *cur = n8;
                    n8 = n8->next;
                    Mem_Free(cur);
                } while (n8 != 0);
            }
            Mem_Free(obj->def->list98);
            obj->def->list98 = 0;
        }
        Obj_UnregisterEngineMesh(obj);
        Mem_Free(obj->def);
        obj->def = 0;
    }
    if (obj->entries != 0) {
        e = obj->entries;
        i = 0;
        if (D_8005C9B0[obj->slot].numParts > 0) {
            do {
                if (e->data != 0) {
                    Mem_Free(e->data);
                }
                i++;
                e++;
            } while (i < D_8005C9B0[obj->slot].numParts);
        }
        Mem_Free(obj->entries);
        obj->entries = 0;
    }
    if (obj->buf148 != 0) {
        Mem_Free(obj->buf148->data);
        Mem_Free(obj->buf148);
        obj->buf148 = 0;
    }
    if (obj->buf150 != 0) {
        Mem_Free(obj->buf150->data);
        Mem_Free(obj->buf150);
        obj->buf150 = 0;
    }
    if (obj->buf14C != 0) {
        Mem_Free(obj->buf14C->data);
        Mem_Free(obj->buf14C);
        obj->buf14C = 0;
    }
    if (obj->list154 != 0) {
        n10 = obj->list154->next;
        if (n10 != 0) {
            do {
                ListNode10 *cur = n10;
                n10 = n10->next;
                Mem_Free(cur);
            } while (n10 != 0);
        }
        Mem_Free(obj->list154);
        obj->list154 = 0;
    }
    obj->f164 = 0;
    if (obj->flag != 0) {
        obj->state = 1;
        obj->onDestroy = Obj_UpdateCountdownDestroy;
        obj->flag = 0;
        obj->onUpdate = Callback_Nop;
        return;
    }
    *(Obj **)((u8 *)D_80065FA6 - 0x176 + D_80065FA6[0] * 4) = obj;
    tmp = (u16)D_80065FA6[0];
    D_80065FA6[0] = tmp + 1;
    if (D_80065FA6[0] >= 0x46) {
        D_80065FA6[0] = tmp;
    }
}
