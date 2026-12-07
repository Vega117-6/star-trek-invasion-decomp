/** BorgTube_UpdatePlayerNode @ 0x800D4920 (GAME.OVL) [confirmed]
 * Writes tube+0x5a: if -1 tries the initial nodes +0x54/+0x56 with Model_IsPointInNodeBox, otherwise neighboring
 * nodes (depth 1) without flags 0x30, the nearest to player 0 (80115ed4+0x14); callers Borg_UpdateState1..8
 */
#include "common.h"

typedef struct BorgTubeSegment {
    s32 flags;
    s32 unk04[6];
} BorgTubeSegment;

typedef struct BorgTubePlayer {
    void *body;
    s32 unk04[2];
    BorgTubeSegment *segments;
    u8 unk10[0x54 - 0x10];
    s16 candidate54;
    s16 candidate56;
    s16 unk58;
    s16 nodeIndex;
} BorgTubePlayer;

typedef struct BorgTubeState {
    u8 unk00[0x54];
    s32 nearbyNodes[20];
    s32 nearbyCount;
} BorgTubeState;

extern BorgTubeState *D_80117144;
extern u8 *D_80115ED4;

void BorgTube_CollectNearbyNodes(BorgTubePlayer *p, s32 *nodes, s32 *count, s32 flag);
s32 Model_NodeDistanceToPoint(void *body, s32 node, void *points);
s32 Model_IsPointInNodeBox(void *body, s32 node, void *points);

void BorgTube_UpdatePlayerNode(BorgTubePlayer *p) {
    s32 cur; s32 t;
    void *body = p->body;

    t = p->nodeIndex;
    cur = t;
    if (t != -1) {
        s32 i;
        s32 bestIndex;
        u32 bestDistance;

        BorgTube_CollectNearbyNodes(p, D_80117144->nearbyNodes, &D_80117144->nearbyCount, 1);
        bestDistance = 0x80000000;
        bestIndex = -1;
        for (i = 0; i < D_80117144->nearbyCount; i++) {
            s32 node = D_80117144->nearbyNodes[i];
            if ((p->segments[node].flags & 0x30) == 0) {
                u32 distance = Model_NodeDistanceToPoint(body, node, D_80115ED4 + 0x14);
                if (distance < bestDistance) {
                    bestIndex = node;
                    bestDistance = distance;
                }
            }
        }
        if (Model_IsPointInNodeBox(body, bestIndex, D_80115ED4 + 0x14)) {
            p->nodeIndex = bestIndex;
        } else {
            p->nodeIndex = -1;
        }
        return;
    }

    if (Model_IsPointInNodeBox(body, p->candidate54, D_80115ED4 + 0x14)) {
        p->nodeIndex = p->candidate54;
        return;
    }
    if (Model_IsPointInNodeBox(body, p->candidate56, D_80115ED4 + 0x14)) {
        p->nodeIndex = p->candidate56;
        return;
    }
    p->nodeIndex = cur;
}
