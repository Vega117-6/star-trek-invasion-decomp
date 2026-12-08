#include "common.h"
/** Backdrop_Draw @ 0x8008ABDC (GAME.OVL) [confirmed]
 * Draw callback Obj+0x40 installed by Backdrop_Spawn and Backdrop_SpawnClass9. Draws the model and, depending on
 * object data, the halo (jal to 0x8008AD20) and the ring. For the halo it passes a ring pair at 0x800661D8 or
 * 0x800663E8, prepared by Frontend_BuildRingTables (FE 0x8008DC40).
 */

typedef struct Fx {
    u8 pad0[8];
    s32 haloKind;
    s32 ringKind;
    u8 pad10[0x14 - 0x10];
    s32 angleY;
    s32 angleX;
    u8 pad1C[0x20 - 0x1C];
    s32 haloColor[2];
    s32 ringColor[2];
} Fx;

typedef struct Ship {
    u8 pad0[0xA];
    u8 haloOn[2];
    u8 pad0C[0x54 - 0x0C];
    Fx fx;
    u8 pad_after_fx[0x84 - 0x54 - sizeof(Fx)];
    s32 scale;
    s32 haloScale;
} Ship;

typedef struct Draw {
    s32 value;
    u8 pad[0x1C0 - 4];
} Draw;

void Math_CopyMatrixRot(void *src, void *dst);
void Math_ScaleMatrixRot(void *src, void *dst, s32 scale);
void Obj_DrawModel(Ship *ship);
void Backdrop_DrawHalo(Ship *ship, void *tab, s32 color, s32 scale);
void Backdrop_DrawRing(Ship *ship, void *mat, s32 color);
void Math_SetIdentityMatrix(void *mat);
void Math_RotateMatrixYXZ(void *mat, s32 a, s32 y, s32 x);
void Math_ShiftMatrixRot(void *src, void *dst, s32 amount);
void MulMatrix0(void *a, void *b, void *out);
void Math_RotateMatrixX(void *src, void *dst, s32 angle);

extern s32 D_80056970;
extern s32 D_80056AF0;
extern s16 D_80058DCC[];
extern u8 D_8005B400[];
extern Draw D_8005BF2C[];
extern u8 D_80065FC8[];
extern u8 D_800663E8[];
extern u8 D_800661D8[];
extern s16 D_8011C36C;
extern s16 D_8011E164;

void func_8008ABDC(Ship *ship) {
    u8 ringMat[0x20];
    u8 tmpMat[0x20];
    u8 savedMat[0x20];
    s32 scale;
    s32 haloScale;
    u8 *mat;
    Fx *fx;

    if (D_8005BF2C[D_80058DCC[0]].value != 0 && D_8011E164 == 0 && D_8011C36C == 0) {
        return;
    }
    mat = (u8 *)ship + 0x10C;
    Math_CopyMatrixRot(mat, savedMat);
    Math_ScaleMatrixRot(mat, mat, ship->scale);
    D_80056970 = 1;
    Obj_DrawModel(ship);
    D_80056970 = 0;
    fx = &ship->fx;
    if (ship->haloOn[D_80058DCC[0]] != 0) {
        haloScale = ship->scale;
        if (ship->haloScale != 0x100) {
            haloScale = (haloScale * ship->haloScale) >> 8;
        }
        if (fx->haloKind == 2) {
            Backdrop_DrawHalo(ship, D_80065FC8, fx->haloColor[D_80058DCC[0]], haloScale);
        } else if (fx->ringKind == 1) {
            Backdrop_DrawHalo(ship, D_800663E8, fx->haloColor[D_80058DCC[0]], haloScale);
        } else {
            Backdrop_DrawHalo(ship, D_800661D8, fx->haloColor[D_80058DCC[0]], haloScale);
        }
        if (fx->ringColor[D_80058DCC[0]] != 0) {
            Math_SetIdentityMatrix(ringMat);
            Math_RotateMatrixYXZ(ringMat, -0xEB, fx->angleY, fx->angleX);
            Math_ShiftMatrixRot(ringMat, ringMat, D_80056AF0);
            MulMatrix0(D_8005B400, ringMat, tmpMat);
            Math_RotateMatrixX(tmpMat, ringMat, -0x400);
            Backdrop_DrawRing(ship, ringMat, fx->ringColor[D_80058DCC[0]]);
        }
    }
    Math_CopyMatrixRot(savedMat, (u8 *)ship + 0x10C);
}
