/** Script_Cmd_SetDriftCurrent @ 0x800A28A0 (GAME.OVL) [confirmed]
 * Cmd 46, 3 args: direction = Z axis of the rotation (+0x14..+0x18) of object a0; Mission_StartSetDrift creates
 * 0x80058ce0 with force a2 (>>12) on set a1; a2=0 turns it off. 6 uses in 3 DSMs (a2: 50, 250, 300, 0).
 */
#include "common.h"

typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } Mtx;
typedef struct { s32 pad0[2]; s32 pos[3]; u16 rx; u16 ry; u16 rz; } Ctx;
void Math_SetIdentityMatrix(Mtx *m);
void Math_RotateMatrixYXZ(Mtx *m, s32 a, s32 b, s32 c);
void Mission_StartDriftCurrent(void *pos, s32 *dir, s32 a, s32 b);

s32 Script_Cmd_SetDriftCurrent(void *unused, s32 *args) {
    Ctx *ctx = (Ctx *)*args;
    s32 a, b;
    s32 dir[4];
    Mtx mtx;
    Mtx *mp = &mtx;
    args++;
    a = *args;
    b = args[1];
    Math_SetIdentityMatrix(mp);
    Math_RotateMatrixYXZ(mp, ctx->rx, ctx->ry, ctx->rz);
    dir[0] = mtx.m[0][2];
    dir[1] = mtx.m[1][2];
    dir[2] = mtx.m[2][2];
    Mission_StartDriftCurrent(&ctx->pos, dir, a, b);
    return 1;
}
