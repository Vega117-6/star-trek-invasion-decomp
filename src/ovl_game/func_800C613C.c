/** Asteroid_DrawBackdropSprites @ 0x800C613C (GAME.OVL) [confirmed]
 * Zeroes the translation of camera matrix 8005B400, SetRotMatrix/SetTransMatrix, empties buffer da80 and calls
 * Fx_DrawSpinningSpriteList on list da30/da3c with the angle +0x12 of the camera ship; called by
 * Asteroid_DrawAll if da40!=0.
 */
#include "common.h"

/* Resets the asteroid background counters, prepares the matrices and draws the sprite list */
typedef struct CameraInfo {
    u8 unk00[0x12];
    s16 field12;            /* 0x12 */
} CameraInfo;

typedef struct CameraCtl {
    u8 unk00[4];
    CameraInfo *info;       /* 0x04 */
} CameraCtl;

extern void SetRotMatrix(void *);
extern void SetTransMatrix(void *);
extern void Fx_DrawSpinningSpriteList(void *, s32, s32);
extern s32 D_8005B414[];
extern s32 D_8005B418;
extern s32 D_8005B41C;
extern CameraCtl *g_CurrentCamera;
extern s32 D_8011DA80[];
extern u8 D_8011DA30[];

void Asteroid_DrawBackdropSprites(void) {
    s32 empty;
    s32 *slot;
    s32 i;
    s32 *base;
    void *matrix;
    s32 scale;

    base = D_8005B414;
    matrix = base - 5;
    *base = 0;
    D_8005B418 = 0;
    D_8005B41C = 0;
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    scale = g_CurrentCamera->info->field12;
    empty = -1;
    i = 0xF;
    slot = &D_8011DA80[0];
    do {
        *slot = empty;
        i -= 1;
        slot = (s32 *) ((u8 *) slot - 4);
    } while (i >= 0);
    Fx_DrawSpinningSpriteList(D_8011DA30, scale, empty);
}
