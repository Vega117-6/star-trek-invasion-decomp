#include "common.h"
/** Coll_SegmentVsObjectShield @ 0x800E6E8C (GAME.OVL) [confirmed]
 * Wrapper of Coll_SegmentVsObjectEllipsoid with position obj+0x14, matrix +0x10C, model +0x160, scale +0xD and
 * short radius +0x18 from the Shield_GetParams structure (800ED234); only caller Beam_HitTestObjects.
 */

void Coll_SegmentVsObjectEllipsoid(s32 a, s32 b, void *c, void *d, s32 e, s32 f, s32 g, s32 h);
void *Shield_GetParams(void *obj);

void Coll_SegmentVsObjectShield(s32 seg, s32 segEnd, u8 *obj, s32 arg3) {
    s16 *params;

    params = Shield_GetParams(obj);
    Coll_SegmentVsObjectEllipsoid(seg, segEnd, obj + 0x14, obj + 0x10C, *(s16 *)(obj + 0x160), *(s8 *)(obj + 0xD), arg3, params[0xC]);
}
