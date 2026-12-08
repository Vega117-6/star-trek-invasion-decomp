#include "common.h"
/** Shield_GetParams @ 0x800ED234 (GAME.OVL) [confirmed]
 * Returns the record from 0x1c: 80119240 if obj==dome 8011e544; 80119080 if obj+0x100 & 0x2000; otherwise
 * 80118fbc + (model type +0x6e *2, +1 if scale +0xd<=0)*0x1c, or 80118fbc if the model is null; 6 callers (Draw,
 * Color, SpawnHit, TestPoint, IntersectSegment, Coll_SegmentVsObjectShield).
 */

extern s32 D_8011E544;
extern u8 D_80118FBC[];
extern u8 D_80119080[];
extern u8 D_80119240[];

void *Shield_GetParams(u8 *shield) {
    u8 *info;
    s32 rate;
    s32 index;

    if ((s32)shield == D_8011E544) {
        return D_80119240;
    }
    if (*(s32 *)(shield + 0x100) & 0x2000) {
        return D_80119080;
    }
    info = *(u8 **)shield;
    if (info == NULL) {
        return D_80118FBC;
    }
    rate = *(s16 *)(info + 0x6E);
    if (*(s8 *)(shield + 0xD) <= 0) {
        index = rate * 2 + 1;
    } else {
        index = rate * 2;
    }
    return D_80118FBC + index * 0x1C;
}
