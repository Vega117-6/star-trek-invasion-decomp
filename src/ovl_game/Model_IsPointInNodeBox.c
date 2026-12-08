#include "common.h"
/** Model_IsPointInNodeBox @ 0x800D0020 (GAME.OVL) [confirmed]
 * Node = 8005c9c8[model+0x160]+idx*0x30; center = node+8..+0x10 plus short (sub+4,+6,+8) with sub=*(node+0x2c),
 * rotated with +0x10c; half-side = short sub+2; cube test |d|<half-side; callers BorgTube_UpdatePlayerNode and
 * Element.
 */

typedef struct NodeBox {
    s16 pad0;
    s16 radius;
    s16 x;
    s16 y;
    s16 z;
} NodeBox;

typedef struct ModelNode {
    s32 pad0;
    s32 pad4;
    s32 x;
    s32 y;
    s32 z;
    u8 pad14[0x18];
    NodeBox *box;
} ModelNode;

typedef struct ModelDef {
    ModelNode *nodes;
    u8 pad[0x60];
} ModelDef;

typedef struct Obj {
    u8 pad0[0xD];
    s8 shift;
    u8 padE[6];
    s32 x;
    s32 y;
    s32 z;
    u8 pad20[0xEC];
    u8 matrix[0x54];
    s16 modelId;
} Obj;

extern ModelDef D_8005C9C8[];
void ApplyMatrixLV(void *m, s32 *in, s32 *out);

#define ABS(x) ((x) < 0 ? -(x) : (x))

s32 Model_IsPointInNodeBox(Obj *obj, s32 nodeIdx, s32 *pos) {
    s32 local[3];
    s32 rel[3];
    ModelNode *node;
    NodeBox *box;
    s32 r;
    s32 res;

    node = (ModelNode *)(nodeIdx * 48 + (s32)D_8005C9C8[obj->modelId].nodes);
    box = node->box;
    r = box->radius;
    rel[0] = pos[0] - obj->x;
    rel[1] = pos[1] - obj->y;
    rel[2] = pos[2] - obj->z;
    rel[0] = rel[0] >> obj->shift;
    rel[1] = rel[1] >> obj->shift;
    rel[2] = rel[2] >> obj->shift;
    local[0] = node->x + box->x;
    local[1] = node->y + box->y;
    local[2] = node->z + box->z;
    ApplyMatrixLV(&obj->matrix, local, local);
    rel[0] -= local[0];
    rel[1] -= local[1];
    rel[2] -= local[2];
    if (ABS(rel[0]) < r && ABS(rel[1]) < r && ABS(rel[2]) < r) {
        return 1;
    }
    return 0;
}
