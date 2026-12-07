/** Fx_DrawParticles @ 0x80033790 (SLUS_009.24) [confirmed]
 * Verified: if 0x80056B78!=0 zeroes translation 0x8005B414..1C, SetRotMatrix/SetTransMatrix(0x8005B400), sets
 * 0x80056B74=0x8005905E, clears 0x80056B78 and calls Fx_UpdateDrawParticles(pool 0x80056B70, UV model
 * 0x800665F8, camera position cam+8, viewport index 0x80058DCC). Called from Game_Main.
 */
#include "common.h"

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;

void SetRotMatrix(MATRIX *m);
void SetTransMatrix(MATRIX *m);
void Fx_UpdateDrawParticles(void *list, void *ot, void *camPos, s32 viewport);

s32 D_80056B70;
s32 D_80056B74;
s32 D_80056B78;
extern u8 *g_CurrentCamera;
extern s16 D_80058DCC;
extern s16 D_8005905E;
extern MATRIX D_8005B400;
extern s32 D_800665F8;

void Fx_DrawParticles(void) {
    if (D_80056B78 != 0) {
        D_8005B400.t[0] = 0;
        D_8005B400.t[1] = 0;
        D_8005B400.t[2] = 0;
        SetRotMatrix(&D_8005B400);
        SetTransMatrix(&D_8005B400);
        D_80056B78 = 0;
        D_80056B74 = D_8005905E;
        Fx_UpdateDrawParticles((void *)D_80056B70, &D_800665F8, g_CurrentCamera + 8, D_80058DCC);
    }
}
