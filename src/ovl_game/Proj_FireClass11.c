#include "common.h"
/** Proj_FireClass11 @ 0x80075364 (GAME.OVL) [confirmed]
 * Read: Proj_FireFromShip with class 0xb (arg6), +0x54=Proj_OnImpactClass11, +0x74 random rotation 0..0xfff,
 * lifetime +6=0xb4, then Proj_CreateTargetProxy; sole caller AiGroup_Update 800fdf1c.
 */

s32 Math_CopyMatrixRot(s32 *, s32 *);
s32 Math_MatrixFromDirection(s32 *, s32);
s16 Math_RandRange(s32, s32);
s32 Proj_CreateTargetProxy(s32 *, s32);
s32 *Proj_FireFromShip(s32, s32, s32 *, s32, s32, s16 *, s32, s32);
extern s32 Proj_OnImpactClass11;

s32 *Proj_FireClass11(s32 arg0, s32 *arg1, s32 arg2, s32 arg3) {
    s16 vel[4];
    s32 mat[8];
    s32 *proj;

    vel[0] = (s16)arg1[0];
    vel[1] = (s16)arg1[1];
    vel[2] = (s16)arg1[2];
    Math_MatrixFromDirection(mat, arg2);
    proj = Proj_FireFromShip(arg0, arg0 + 0x10C, mat, 0xB, arg3, vel, 0, 2);
    if (proj != NULL) {
        Math_CopyMatrixRot(mat, proj + 0x18 / 4);
        proj[0x54 / 4] = (s32)&Proj_OnImpactClass11;
        *(s16 *)((u8 *)proj + 0x74) = Math_RandRange(0, 0xFFF);
        *(s16 *)((u8 *)proj + 0x76) = 0;
        *(s16 *)((u8 *)proj + 6) = 0xB4;
        Proj_CreateTargetProxy(proj, 0);
    }
    return proj;
}
