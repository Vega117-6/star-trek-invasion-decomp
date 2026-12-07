/** Databank_UpdateAutoRotation @ 0x8008E5A0 (FRONTEND.OVL) [confirmed]
 * Advances the angle 0x800AF670 by 0x800AFAC0 and rebuilds the model matrix 0x800AFAD8 (order depends on the
 * flag of entry 0x80098934)
 */
#include "common.h"

void Math_SetIdentityMatrix(void *);
void Math_RotateMatrixY(void *, void *, s32);
void Math_OrthonormalizeMatrix(void *);
void MulMatrix0(void *, void *, void *);
extern s32 D_800AF670;
extern s32 D_800AFAC0;
extern s32 D_800AFAA0[];
extern s32 D_800AFB00[];
extern s32 D_800AFAD8[];
extern s32 D_80099748;
extern u8 D_80098934[];

void Databank_UpdateAutoRotation(void) {
    void *var_a0;
    void *var_a1;

    D_800AF670 = (D_800AF670 + D_800AFAC0) & 0xFFF;
    Math_SetIdentityMatrix(D_800AFAA0);
    if (*(u16 *)(D_80098934 + D_80099748 * 36) & 1) {
        Math_RotateMatrixY(D_800AFAA0, D_800AFAA0, D_800AF670);
        Math_OrthonormalizeMatrix(D_800AFAA0);
        var_a1 = D_800AFB00;
        var_a0 = D_800AFAA0;
    } else {
        Math_RotateMatrixY(D_800AFAA0, D_800AFAA0, D_800AF670);
        Math_OrthonormalizeMatrix(D_800AFAA0);
        var_a0 = D_800AFB00;
        var_a1 = D_800AFAA0;
    }
    MulMatrix0(var_a0, var_a1, D_800AFAD8);
}
