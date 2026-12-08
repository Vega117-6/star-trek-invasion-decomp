#include "common.h"
/** Trail_Register @ 0x80025488 (SLUS_009.24) [confirmed]
 * adds the triple (pointer to position obj+0x14, pointer to trail chain obj_dati+0x4C, pointer to matrix
 * obj+0x10C) to the table 0x8005B708 with stride 12; condition (n+1)<0x32 so at most 49 entries (not 50, the old
 * note is off by one); counter 0x80058DE6 cleared by Game_Main each frame (line 192) and filled by Obj_UpdateAll
 * for each object with a trail; callers Obj_UpdateAll, Proj_UpdateHoming, Proj_UpdateMissile.
 */

extern s16 D_80058DE6[];
extern s32 D_8005B708;
extern s32 D_8005B70C;
extern s32 D_8005B710;

void Trail_Register(s32 arg0, s32 arg1, s32 arg2) {
    s32 idx = D_80058DE6[0];
    s16 old = D_80058DE6[0];

    D_80058DE6[0] = old + 1;
    if (D_80058DE6[0] >= 0x32) {
        D_80058DE6[0] = old;
        return;
    }
    *(s32 *)((u8 *)&D_8005B708 + idx * 12) = arg0;
    *(s32 *)((u8 *)&D_8005B70C + idx * 12) = arg1;
    *(s32 *)((u8 *)&D_8005B710 + idx * 12) = arg2;
}
