#include "common.h"
/** Borg_DrawCoreAssembly @ 0x80109214 (GAME.OVL) [confirmed]
 * Draw +0x40 of +0x5C8: frees ext+0x160 of 5C8/5CC, animates lights 0..2 (direction rotated from 801206E4, color
 * 801206D0..D4, off if 80117FC8&2) and draws 5C8, 5CC, the core +0x5D0 and the 6 pods, restoring matrices.
 */

extern void ApplyMatrixLV(s32 *, s32 *, s32 *);
extern void Light_SetColor(s32, s16, s16, s16);
extern void Light_SetDirection(s32, s32 *);
extern void Math_EulerToMatrix(s32 *, s32, s32, s32);
extern void Mem_Free(void *);
extern void Obj_DrawModel(void *);
extern void ReadColorMatrix(s32 *);
extern void ReadLightMatrix(s32 *);
extern void SetColorMatrix(s32 *);
extern void SetLightMatrix(s32 *);
extern s32 D_80056984;
extern u8 *D_80117144;
extern s32 D_80117FC8;
extern void *D_8011FDA0[];
extern s32 D_801206CC;
extern s16 D_801206D0;
extern u16 D_801206D2;
extern s16 D_801206D4;
extern s32 D_801206E0;
extern s32 D_801206E4;

void Borg_DrawCoreAssembly(u8 **a0) {
    s32 lightMtx[8];
    s32 colorMtx[8];
    s32 rotMtx[8];
    s32 dir[3];
    s32 i;
    s32 cnt;
    s32 t;
    s32 v;
    void **p;
    void *obj;
    s32 *m;
    s32 *d;

    if (*(void **)(*a0 + 0x160) != 0) {
        Mem_Free(*(void **)(*a0 + 0x160));
        *(s32 *)(*a0 + 0x160) = 0;
    }
    if (*(void **)(**(u8 ***)(D_80117144 + 0x5CC) + 0x160) != 0) {
        Mem_Free(*(void **)(**(u8 ***)(D_80117144 + 0x5CC) + 0x160));
        *(s32 *)(**(u8 ***)(D_80117144 + 0x5CC) + 0x160) = 0;
    }
    ReadLightMatrix(lightMtx);
    ReadColorMatrix(colorMtx);
    if (!(D_80117FC8 & 2)) {
        cnt = D_801206CC + 1;
        D_801206CC = cnt;
        if (cnt == 0x96) {
            D_801206D2 += 0x14;
        }
        if (cnt == 0xA5) {
            D_801206D2 += 0x28;
        }
        if (cnt >= 0xD3) {
            D_801206D2 = 0x78;
            t = D_801206E0 + 2;
            D_801206E0 = t;
            v = 0x3C;
            if (t < 0x3D) {
                v = t;
            }
            D_801206E0 = v;
        }
        dir[0] = 0;
        dir[1] = 0;
        dir[2] = 0x3E8;
        m = rotMtx;
        D_801206E4 += D_801206E0;
        Math_EulerToMatrix(m, 0, D_801206E4, 0);
        d = dir;
        ApplyMatrixLV(m, d, d);
        Light_SetDirection(0, dir);
        Light_SetColor(0, D_801206D4, D_801206D2, D_801206D0);
        Light_SetDirection(1, dir);
        Light_SetColor(1, D_801206D4, D_801206D2, D_801206D0);
        Light_SetDirection(2, dir);
        Light_SetColor(2, D_801206D4, D_801206D2, D_801206D0);
    } else {
        Light_SetDirection(0, dir);
        Light_SetColor(0, 0, 0, 0);
        Light_SetDirection(1, dir);
        Light_SetColor(1, 0, 0, 0);
        Light_SetDirection(2, dir);
        Light_SetColor(2, 0, 0, 0);
    }
    D_80056984 = 1;
    Obj_DrawModel(a0);
    Obj_DrawModel(*(void **)(D_80117144 + 0x5CC));
    obj = *(void **)(D_80117144 + 0x5D0);
    D_80056984 = 0;
    if (obj != 0) {
        Obj_DrawModel(obj);
    }
    for (i = 0, p = D_8011FDA0; i < 6; i++, p++) {
        if (*p != 0) {
            Obj_DrawModel(*p);
        }
    }
    SetLightMatrix(lightMtx);
    SetColorMatrix(colorMtx);
}
