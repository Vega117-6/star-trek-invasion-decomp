#include "common.h"
/** ModelScreen_Close @ 0x8007F110 (FRONTEND.OVL) [confirmed]
 * Partly read: for each label in list 0x80093C28 (terminated by 0xFFFF) schedules the exit with delay and widget
 * 0xA3; counter +0x12.
 */

typedef struct ModelScreenEntry {
    s16 index;
    s16 anim;
    s16 value;
} ModelScreenEntry;

typedef struct Part {
    u8 pad0[4];
    s32 f4;
    u8 pad1[8];
    s32 f10;
    u8 pad2[4];
    s32 f18;
    s32 f1C;
    u8 pad3[0];
} Part;

typedef struct Node {
    u8 pad0[4];
    u16 flags;
    u8 pad1[0xA];
    Part *part;
} Node;

typedef struct Slot {
    u8 pad0[0xC];
    Node *node;
} Slot;

typedef struct Screen {
    u8 pad0[4];
    Slot *slots;
} Screen;

typedef struct Ctx {
    u8 pad0[0x12];
    u8 count;
} Ctx;

extern u8 Fx_DrawAttachedGlowPair[];

void ModelScreen_Close(Screen *arg0, Ctx *arg1) {
    ModelScreenEntry *entry = (ModelScreenEntry *)(Fx_DrawAttachedGlowPair + 0x6C);
    Node *obj;

    while (entry->index != -1) {
        Part *ptr = arg0->slots[entry->index].node->part;
        ptr->f1C = 0;
        ptr->f18 = entry->value;
        ptr->f4 = 0xC00000;
        entry++;
        arg1->count++;
    }
    obj = arg0->slots[0xA3C / 16].node;
    obj->flags |= 1;
    obj->part->f10 = -*(s16 *)((u8 *)obj->part + 0x1E) << 16;
    arg1->count++;
}
