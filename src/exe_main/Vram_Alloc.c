#include "common.h"
/** Vram_Alloc @ 0x8003C760 (SLUS_009.24) [confirmed]
 * (w,h,shift): w<<shift, Vram_FindFreeRect, used node with +4 shift, +6 page, +8 x>>shift, +10 y, +0xC w, +0xE
 * h; then Vram_LinkUsed, Vram_UnlinkFree, Vram_SplitNeighbour and Vram_SplitRect. Called from Tim_Upload and
 * Frontend_LoadSprites.
 */

typedef struct VramNode {
    u8 pad0[4];
    s16 shift;
    u16 attrA;
    s16 attrB;
    u16 attrC;
    s16 width;
    s16 height;
} VramNode;

void *Pool_Alloc(s32 size);
VramNode *Vram_FindFreeRect(s16 width, s16 height);
void Vram_LinkUsed(VramNode *node);
void Vram_UnlinkFree(VramNode *node);
void Vram_SplitNeighbour(VramNode *node, s16 width, s16 height);
void Vram_SplitRect(VramNode *node, s16 width, s16 height);

VramNode *Vram_Alloc(s16 width, s16 height, s16 shift) {
    s16 scaledWidth;
    VramNode *found;
    VramNode *node;

    scaledWidth = (s16)(width << shift);
    found = Vram_FindFreeRect(scaledWidth, height);
    if (found == NULL) {
        return NULL;
    }
    node = Pool_Alloc(2);
    if (node == NULL) {
        return NULL;
    }
    node->shift = shift;
    node->attrA = found->attrA;
    node->attrB = (s16)(found->attrB >> shift);
    node->attrC = found->attrC;
    node->width = (s16)(scaledWidth >> shift);
    node->height = height;
    Vram_LinkUsed(node);
    Vram_UnlinkFree(found);
    if (found->shift != 0) {
        Vram_SplitNeighbour(found, scaledWidth, height);
    }
    Vram_SplitRect(found, scaledWidth, height);
    return node;
}
