#include "common.h"
/** Frontend_BuildRingTables @ 0x8008DC40 (FRONTEND.OVL) [confirmed]
 * Fills six tables of 33 SVECTOR (0x80065FC8-0x800664F0) with rsin/rcos circles of different radii (0x4FB,
 * 0x401, 0xC67/2, 0x5C3, 0x465)
 */

extern u8 D_800661D8[];
extern u8 D_800662E0[];
extern u8 D_80065FC8[];
extern u8 D_800660D0[];
extern u8 D_800663E8[];
extern u8 D_800664F0[];

extern u32 rsin(s32 angle);
extern u32 rcos(s32 angle);

#define PUT(arr, off, v) (*(s16 *)((u8 *)(arr) + i + (off)) = (v))

void Frontend_BuildRingTables(void)
{
    s32 i;
    s32 angle;

    for (angle = 0, i = 0; i < 0x108; i += 8, angle += 0x80) {
        PUT(D_800661D8, 0, (rsin(angle) * 1275) >> 10);
        PUT(D_800661D8, 2, (rcos(angle) * 1275) >> 10);
        PUT(D_800661D8, 4, 0);
        PUT(D_800662E0, 0, (rsin(angle) * 1025) >> 10);
        PUT(D_800662E0, 2, (rcos(angle) * 1025) >> 10);
        PUT(D_800662E0, 4, 0);
        PUT(D_80065FC8, 0, (rsin(angle) * 3175) >> 11);
        PUT(D_80065FC8, 2, (rcos(angle) * 3175) >> 11);
        PUT(D_80065FC8, 4, 0);
        PUT(D_800660D0, 0, (rsin(angle) * 1275) >> 10);
        PUT(D_800660D0, 2, (rcos(angle) * 1275) >> 10);
        PUT(D_800660D0, 4, 0);
        PUT(D_800663E8, 0, (rsin(angle) * 1475) >> 10);
        PUT(D_800663E8, 2, (rcos(angle) * 1475) >> 10);
        PUT(D_800663E8, 4, 0);
        PUT(D_800664F0, 0, (rsin(angle) * 1125) >> 10);
        PUT(D_800664F0, 2, (rcos(angle) * 1125) >> 10);
        PUT(D_800664F0, 4, 0);
    }
}
