/** Proj_SpawnAt @ 0x800727F8 (GAME.OVL) [confirmed]
 * Proj_Alloc(0,class,type) with no owner (+0xc=+0x10=0), pos param_1 into +0x2c and +0x38, velocity =
 * param_2*param_4>>12 in +0x44..4c, lifetime +6=param_6, +0x6c=0; sole caller Proj_SpawnClass5.
 */
#include "common.h"

void *Proj_Alloc(s32, s32, s32);

void *Proj_SpawnAt(s32 *pos, s32 *vel, s32 type, s32 scale, s32 allocArg, s32 param) {
    s32 *proj;
    s32 px;
    s32 py;
    s32 pz;

    proj = Proj_Alloc(0, type, allocArg);
    if (proj != NULL) {
        px = pos[0];
        proj[0x38 / 4] = px;
        proj[0x2C / 4] = px;
        py = pos[1];
        proj[0x3C / 4] = py;
        proj[0x30 / 4] = py;
        pz = pos[2];
        proj[0x40 / 4] = pz;
        proj[0x34 / 4] = pz;
        proj[0x44 / 4] = (vel[0] * scale) >> 12;
        proj[0x48 / 4] = (vel[1] * scale) >> 12;
        proj[0x4C / 4] = (vel[2] * scale) >> 12;
        *(s8 *)proj = type;
        *(s16 *)((u8 *)proj + 6) = param;
        proj[0x6C / 4] = 0;
        proj[0x10 / 4] = 0;
        proj[0xC / 4] = 0;
    }
    return proj;
}
