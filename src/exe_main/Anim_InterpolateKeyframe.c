#include "common.h"
/** Anim_InterpolateKeyframe @ 0x80019E18 (SLUS_009.24) [confirmed]
 * 16-byte keys at (skeleton+0x2c)+animIdx*8: shorts 0..2 translation, shorts 3..5 rotation (Euler), int time in
 * percent; interpolates in 4.12 between two keys and writes node+0x40..44 (translation) and +0x46..4A
 * (rotation); the old note had the order inverted.
 */

typedef struct AnimKey {
    s16 a[3];
    s16 b[3];
    s32 time;
} AnimKey;

typedef struct AnimTrack {
    s16 pad;
    s16 count;
    AnimKey *keys;
} AnimTrack;

typedef struct AnimSet {
    s32 pad[11];
    AnimTrack *tracks;
} AnimSet;

typedef struct AnimOwner {
    s32 pad[8];
    AnimSet *set;
} AnimOwner;

typedef struct AnimNode {
    s32 flags;
    s32 time;
    s32 pad;
    s32 index;
    u8 pad2[0x30];
    s16 base[3];
    s16 rot[3];
} AnimNode;

typedef struct AnimRef {
    s32 pad;
    AnimNode *node;
} AnimRef;

void Anim_InterpolateKeyframe(AnimOwner *owner, AnimRef *ref) {
    s16 prevB[3];
    s16 curB[3];
    s16 prevA[3];
    s16 curA[3];
    AnimNode *node;
    AnimTrack *track;
    AnimKey *key;
    s32 cur;
    s32 prev;
    s32 i;
    s32 t;
    s32 inv;

    prevB[0] = 0;
    prevB[1] = 0;
    prevB[2] = 0;
    curB[0] = 0;
    curB[1] = 0;
    curB[2] = 0;
    prevA[0] = 0;
    prevA[1] = 0;
    prevA[2] = 0;
    curA[0] = 0;
    curA[1] = 0;
    curA[2] = 0;
    prev = 0;
    node = ref->node;
    track = &owner->set->tracks[node->index];
    cur = 0;
    for (i = 0; i < track->count; i++) {
            key = &track->keys[i];
            curB[0] = key->b[0];
            curB[1] = key->b[1];
            curB[2] = key->b[2];
            curA[0] = key->a[0];
            curA[1] = key->a[1];
            curA[2] = key->a[2];
            cur = key->time;
            if (!(((cur << 8) / 100) < (node->time >> 8))) {
                break;
            }
            prevB[0] = curB[0];
            prevB[1] = curB[1];
            prevB[2] = curB[2];
            prevA[0] = curA[0];
            prevA[1] = curA[1];
            prevA[2] = curA[2];
            prev = cur;
    }
    if (prev == cur) {
        node->rot[0] = curB[0];
        node->rot[1] = curB[1];
        node->rot[2] = curB[2];
        node->base[0] = curA[0];
        node->base[1] = curA[1];
        node->base[2] = curA[2];
        return;
    }
    t = ((((node->time * 100) >> 16) - prev) << 12) / (cur - prev);
    inv = 0x1000 - t;
    prevB[0] = (prevB[0] * inv) >> 12;
    prevB[1] = (prevB[1] * inv) >> 12;
    prevB[2] = (prevB[2] * inv) >> 12;
    curB[0] = (curB[0] * t) >> 12;
    curB[1] = (curB[1] * t) >> 12;
    curB[2] = (curB[2] * t) >> 12;
    prevA[0] = (prevA[0] * inv) >> 12;
    prevA[1] = (prevA[1] * inv) >> 12;
    prevA[2] = (prevA[2] * inv) >> 12;
    curA[0] = (curA[0] * t) >> 12;
    curA[1] = (curA[1] * t) >> 12;
    curA[2] = (curA[2] * t) >> 12;
    node->rot[0] = prevB[0] + curB[0];
    node->rot[1] = prevB[1] + curB[1];
    node->rot[2] = prevB[2] + curB[2];
    node->base[0] = prevA[0] + curA[0];
    node->base[1] = prevA[1] + curA[1];
    node->base[2] = prevA[2] + curA[2];
}
