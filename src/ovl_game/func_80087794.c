#include "common.h"
/** Fx_EmitSeamRandomSpark @ 0x80087794 (GAME.OVL) [confirmed]
 * Verified: picks a random index Rand(0,n-1) of the polyline; if the width +0x4C[i] is non-zero builds on the
 * stack a fake cursor (vertex, polyline +0x10, ship +0x14, index) and calls Fx_EmitSeamSparks; called by
 * Debris_DrawChunk in states 0 and 1
 */

typedef struct SeamInfo {
    s32 count;
    u16 *points;
} SeamInfo;

typedef struct SeamObj {
    u8 pad0[0x10];
    SeamInfo *seam;
    s32 pos;
    u8 pad1[0x4C - 0x18];
    s16 *enabled;
} SeamObj;

typedef struct SeamSpark {
    u16 x, y, z;
    u16 pad;
    s32 pad1;
    s32 seam;
    s32 pos;
    s16 pad2;
    s16 index;
} SeamSpark;

s32 Math_RandRange(s32 lo, s32 hi);
void Fx_EmitSeamSparks(SeamSpark *s);

void Fx_EmitSeamRandomSpark(SeamObj *obj) {
    SeamSpark spark;
    s32 unused[4];
    s32 i;

    i = Math_RandRange(0, obj->seam->count - 1);
    if (obj->enabled[i] != 0) {
        spark.pos = obj->pos;
        spark.x = obj->seam->points[i * 4];
        spark.y = obj->seam->points[i * 4 + 1];
        spark.z = obj->seam->points[i * 4 + 2];
        spark.seam = (s32)obj->seam;
        spark.index = i;
        Fx_EmitSeamSparks(&spark);
    }
}
