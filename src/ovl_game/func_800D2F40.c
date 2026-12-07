/** BorgTube_CreateElements @ 0x800D2F40 (GAME.OVL) [confirmed]
 * Counts the elements from the node flags (0x40 0x80 0x400 0x800 0x8000 =1, 0x100 =2, 0x200 =4),
 * Mem_Alloc(n*0x78) in tube+0x50, count short tube+0x58, links to the nodes, RandRange(0,3) in +0x48, buffer
 * +0x74 (0x34 drone, 0x4c sphere)
 */
#include "common.h"

typedef struct BorgShip {
    u8 unused[0x160];
    s16 type;
} BorgShip;

typedef struct BorgNode {
    u16 flags;
    u8 unused[0x16];
    void *head;
} BorgNode;

typedef struct BorgElement {
    s32 kind;
    u8 unused0[0x34];
    s32 hp0;
    s32 hp1;
    u8 unused1[8];
    s32 variant;
    s32 f4C;
    u8 unused2[6];
    s16 f56;
    u8 unused3[4];
    s32 f5C;
    u8 unused4[0x14];
    void *extra;
} BorgElement;

typedef struct BorgTube {
    BorgShip *ship;
    u8 unused0[8];
    BorgNode *nodes;
    s32 f10;
    s32 slots[15];
    BorgElement *elements;
    u8 unused1[4];
    s16 elementCount;
} BorgTube;

extern s16 D_8005C9C2[];
void *Mem_Alloc(s32);
s32 Math_RandRange(s32, s32);
void BorgTube_LinkElement(BorgTube *, s32, BorgElement *, s32);
void BorgTube_InitElementFromNode(BorgElement *, BorgNode *);
void BorgTube_InitSpinnerElement(BorgTube *, BorgElement *, BorgNode *);
void BorgTube_RandomizeElementPos(BorgElement *, s16, s16, s16, s32, BorgNode *);

void BorgTube_CreateElements(BorgTube *tube) {
    s32 unused[4];
    BorgElement *elem;
    BorgNode *node;
    s32 made;
    s32 count;
    s32 temp;
    s32 i;
    s16 nodeCount;

    i = 0;
    count = 0;
    nodeCount = D_8005C9C2[tube->ship->type * 50];
    {
        if (nodeCount > 0) {
        temp = nodeCount;
        node = tube->nodes;
        do {
            u16 flags = node->flags;
            if (flags & 0x40) { count = made = count + 1; }
            if (flags & 0x80) { count = made = count + 1; }
            if (flags & 0x400) { count = made = count + 1; }
            if (flags & 0x8000) { count = made = count + 1; }
            if (flags & 0x800) { count = made = count + 1; }
            if (flags & 0x100) count += 2;
            if (flags & 0x200) count += 4;
            node++;
            i++;
        } while (i < temp);
    }
    }
    if (count == 0) return;

    elem = Mem_Alloc(count * 120);
    tube->elements = elem;
    tube->elementCount = count;
    {
        for (i = 0; i < count; i++) {
            elem->hp0 = 100;
            *(s32 *)((u8 *)elem + 0x34) = 100;
            elem->f5C = 0;
            elem->f4C = 0;
            elem->f56 = 0;
            elem->variant = 0;
            elem++;
        }
    }
    elem = tube->elements;
    made = 0;
    i = 0;
    if (count > 0) {
        do {
            tube->nodes[i].head = 0;
            if (tube->nodes[i].flags & 0x40) {
                elem->kind = 0x40;
                elem->variant = Math_RandRange(0, 3);
                BorgTube_LinkElement(tube, i, elem, 1);
BorgTube_InitElementFromNode(elem, &tube->nodes[i]);
                made++;
                elem++;
            }
            if (tube->nodes[i].flags & 0x80) {
                elem->kind = 0x80;
                elem->variant = Math_RandRange(0, 3);
                BorgTube_LinkElement(tube, i, elem, 1);
BorgTube_InitElementFromNode(elem, &tube->nodes[i]);
                made++;
                BorgTube_RandomizeElementPos(elem, 0, 0, 0, 0, &tube->nodes[i]);
                elem++;
            }
            if (tube->nodes[i].flags & 0x100) {
                elem->kind = 0x80;
                elem->variant = Math_RandRange(0, 3);
                BorgTube_LinkElement(tube, i, elem, 1);
BorgTube_InitElementFromNode(elem, &tube->nodes[i]);
                made++;
                BorgTube_RandomizeElementPos(elem, 500, 0, 0, 250, &tube->nodes[i]);
                elem++;
                elem->kind = 0x80;
                elem->variant = Math_RandRange(0, 3);
                BorgTube_LinkElement(tube, i, elem, 1);
BorgTube_InitElementFromNode(elem, &tube->nodes[i]);
                made++;
                BorgTube_RandomizeElementPos(elem, -500, 0, 0, 250, &tube->nodes[i]);
                elem++;
            }
            if (tube->nodes[i].flags & 0x200) {
                elem->kind = 0x80;
                elem->variant = Math_RandRange(0, 3);
                BorgTube_LinkElement(tube, i, elem, 1);
BorgTube_InitElementFromNode(elem, &tube->nodes[i]);
                made++;
                BorgTube_RandomizeElementPos(elem, 500, 0, 0, 250, &tube->nodes[i]);
                elem++;
                elem->kind = 0x80;
                elem->variant = Math_RandRange(0, 3);
                BorgTube_LinkElement(tube, i, elem, 1);
BorgTube_InitElementFromNode(elem, &tube->nodes[i]);
                made++;
                BorgTube_RandomizeElementPos(elem, -500, 0, 0, 250, &tube->nodes[i]);
                elem++;
                elem->kind = 0x80;
                elem->variant = Math_RandRange(0, 3);
                BorgTube_LinkElement(tube, i, elem, 1);
BorgTube_InitElementFromNode(elem, &tube->nodes[i]);
                made++;
                BorgTube_RandomizeElementPos(elem, 0, 500, 0, 250, &tube->nodes[i]);
                elem++;
                elem->kind = 0x80;
                elem->variant = Math_RandRange(0, 3);
                BorgTube_LinkElement(tube, i, elem, 1);
BorgTube_InitElementFromNode(elem, &tube->nodes[i]);
                made++;
                BorgTube_RandomizeElementPos(elem, 0, -500, 0, 250, &tube->nodes[i]);
                elem++;
            }
            if (tube->nodes[i].flags & 0x400) {
                elem->kind = 0x400;
                BorgTube_LinkElement(tube, i, elem, 1);
BorgTube_InitElementFromNode(elem, &tube->nodes[i]);
                made++;
                elem++;
            }
            if ((s16) tube->nodes[i].flags & 0x8000) {
                elem->kind = 0x8000;
                BorgTube_LinkElement(tube, i, elem, 1);
BorgTube_InitElementFromNode(elem, &tube->nodes[i]);
                made++;
                elem++;
            }
            if (tube->nodes[i].flags & 0x800) {
                elem->kind = 0x800;
                BorgTube_LinkElement(tube, i, elem, 1);
BorgTube_InitSpinnerElement(tube, elem, &tube->nodes[i]);
                made++;
                elem++;
            }
            i++;
        } while (made < count);
    }

    tube->f10 = 0;
    for (i = 14; i >= 0; i--) tube->slots[i] = 0;

    elem = tube->elements;
    for (i = 0; i < count; i++) {
        if (elem->kind == 0x40) elem->extra = Mem_Alloc(0x34);
        else if (elem->kind == 0x80) elem->extra = Mem_Alloc(0x4C);
        else elem->extra = 0;
        elem++;
    }
}
