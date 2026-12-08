#include "common.h"
/** Anim_UpdateNode @ 0x8001A19C (SLUS_009.24) [confirmed]
 * node: +0 flags, +4 time 16.16, +8 step, +0xC animation index, +0x10 matrix, +0x30 position; with flag 0x20
 * calls Anim_InterpolateKeyframe, Math_EulerToMatrix(+0x46,+0x48,+0x4A), MulMatrix0 and ApplyMatrixLV; then
 * advances time: 1 forward-stop, 2 backward-stop, 4 loop, 8 ping-pong, 0x10 hold, 0x40 becomes hold.
 */

typedef struct AnimNode {
    s32 flags;
    s32 time;
    s32 speed;
    s32 index;
    s32 matrix[8];
    s32 pos[3];
    s32 pad;
    s16 base[3];
    s16 rot[3];
} AnimNode;

typedef struct AnimRig {
    s32 matrix[8];
    s16 ofs[3];
    s16 pad;
    s32 pad2[1];
    s16 *table;
} AnimRig;

typedef struct AnimOwner {
    s32 pad0[2];
    s32 pos[3];
    s32 pad1[3];
    AnimRig *rig;
} AnimOwner;

typedef struct AnimRef {
    s32 pad;
    AnimNode *node;
} AnimRef;

void Anim_InterpolateKeyframe(void *, void *);
void ApplyMatrixLV(void *, s32 *, s32 *);
void Math_EulerToMatrix(void *, s16, s16, s16);
void Math_TransposeMatrixRot(void *, void *);
void MulMatrix0(void *, void *, void *);

void Anim_UpdateNode(AnimOwner *owner, AnimRef *ref) {
    s32 m0[8];
    s32 m1[8];
    s32 p[3];
    s32 d[3];
    AnimNode *node;
    AnimRig *rig;
    s16 *tbl;

    node = ref->node;
    rig = owner->rig;
    if (node != 0) {
        if (rig != 0) {
            tbl = (s16 *)((u8 *)rig->table + node->index * 8);
            if (node->flags & 0x20) {
                Anim_InterpolateKeyframe(owner, ref);
                Math_EulerToMatrix(m0, node->rot[0], node->rot[1], node->rot[2]);
                Math_TransposeMatrixRot(rig, m1);
                MulMatrix0(m1, m0, m0);
                MulMatrix0(m0, rig, node->matrix);
                p[0] = owner->pos[0] + rig->ofs[0];
                p[1] = owner->pos[1] + rig->ofs[1];
                p[2] = owner->pos[2] + rig->ofs[2];
                d[0] = rig->ofs[0] - node->base[0];
                d[1] = rig->ofs[1] - node->base[1];
                d[2] = rig->ofs[2] - node->base[2];
                ApplyMatrixLV(node->matrix, d, d);
                node->pos[0] = p[0] - d[0];
                node->pos[1] = p[1] - d[1];
                node->pos[2] = p[2] - d[2];
                node->flags &= ~0x20;
            }
            if (!(node->flags & 0x10)) {
                if (node->flags & 4) {
                    node->time = node->time + node->speed;
                    if (((node->time * tbl[0]) >> 16) >= 100) {
                        node->time = 0;
                    }
                } else if (node->flags & 1) {
                    node->time = node->time + node->speed;
                    if (((node->time * tbl[0]) >> 16) >= 100) {
                        node->time = 0x10000;
                        node->flags = (node->flags | 0x10) & ~1;
                    }
                } else if (node->flags & 2) {
                    node->time = node->time - node->speed;
                    if (node->time <= 0) {
                        node->time = 0;
                        node->flags = (node->flags | 0x10) & ~2;
                    }
                } else if (node->flags & 8) {
                    node->time = node->time + node->speed;
                    if (node->speed < 0) {
                        if (node->time <= 0) {
                            node->time = 0;
                            node->speed = -node->speed;
                        }
                    } else if (((node->time * tbl[0]) >> 16) >= 100) {
                        node->time = 0x10000;
                        node->speed = -node->speed;
                    }
                } else if (node->flags & 0x40) {
                    node->flags = (node->flags & ~0x40) | 0x10;
                }
                node->flags |= 0x20;
            }
        }
    }
}
