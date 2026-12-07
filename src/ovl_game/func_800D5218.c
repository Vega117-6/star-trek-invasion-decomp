/** BorgTube_DrawVisibleNodes @ 0x800D5218 (GAME.OVL) [confirmed]
 * If tube+0x5a != -1 collects the nodes at depth from table 8005c9d0 and for each calls Model_DrawNode, with
 * door offset (GetNodeDoorOffset) if node flag 0x10; caller Borg_DrawInterior.
 */
#include "common.h"

typedef struct { s32 x, y, z; } Vec3;

typedef struct {
    u16 flags;
    u8 pad02[0x14];
    s16 kind;
    u8 pad18[0x4];
} TubeNode; /* 0x1C */

typedef struct {
    u8 pad00[0x160];
    s16 slot;
} Model;

typedef struct {
    Model *model;
    u8 pad04[0x8];
    TubeNode *nodes;
    u8 pad10[0x4A];
    s16 id5A;
} BorgTube;

typedef struct {
    u8 pad00[0x30];
} ModelNode; /* 0x30 */

typedef struct {
    u8 pad00[0x18];
    ModelNode *nodes;
    u8 pad1C[0x4];
    s32 *info;
    u8 pad24[0x40];
} ModelSlot; /* 0x64 */

typedef struct {
    s32 list[20];
    s32 count;
} NodeList;

extern ModelSlot D_8005C9B0[];
extern NodeList *D_80117144;
extern BorgTube D_8011DD58;
extern s32 D_801186BC;
extern s32 D_80056AF8;
extern s32 D_80056964;

void BorgTube_CollectNearbyNodes(BorgTube *tube, NodeList *list, s32 *count, s32 info);
void BorgTube_GetNodeDoorOffset(BorgTube *tube, s32 node, Vec3 *out);
void Model_DrawNode(Model *model, ModelNode *node, Vec3 *offset, s32 a, s32 b, s32 c);

void BorgTube_DrawVisibleNodes(BorgTube *tube)
{
    Model *model;
    ModelSlot *slot;
    ModelNode *mnode;
    s32 visible;
    s32 i;
    s32 node;
    s32 flag;
    Vec3 offset;
    s32 a;
    s32 b;

    visible = 0;
    if (tube->id5A == -1) {
        return;
    }
    model = tube->model;
    slot = &D_8005C9B0[model->slot];
    BorgTube_CollectNearbyNodes(tube, D_80117144, &D_80117144->count, *slot->info);
    if (tube == &D_8011DD58) {
        if (D_801186BC & 0x20) {
            visible = 0;
        } else {
            visible = 1;
        }
    }
    for (i = 0; i < D_80117144->count; i++) {
        node = D_80117144->list[i];
        D_80056AF8 = 0x1068;
        mnode = &slot->nodes[node];
        if (tube->nodes[node].flags & 0x10) {
            BorgTube_GetNodeDoorOffset(tube, node, &offset);
        } else {
            offset.x = 0;
            offset.y = 0;
            offset.z = 0;
        }
        if (tube->nodes[D_80117144->list[i]].kind < 2) {
            a = 1;
            b = 1;
        } else {
            a = 0;
            b = 0;
        }
        Model_DrawNode(model, mnode, &offset, a, b, visible);
        D_80056964 = 0;
    }
}
