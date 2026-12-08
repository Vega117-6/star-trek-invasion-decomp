#include "common.h"
/** Fx_DrawShockwave @ 0x80092438 (GAME.OVL) [confirmed]
 * Verified: draws the ship itself with Model_DrawAt(model +0x72, ship pos, matrix, byte scale +0xD,1,0,0) with
 * color fade tint +0x5C (white -> 0x303030); in state 1: if +0x74==2 Fx_AddScreenFlash(200,0x5A,0x5A); factor
 * +0x74 grows by +0x78 per frame up to +0x7A frames (then restarts from 2, +0x7A=0x20); draws with Model_DrawAt
 * the shell model DAT_8011A19C with the ship matrix scaled by +0x74/256 on the X/Z columns and 0x55/256 on Y,
 * tint 0xFF (type 'd') or 0x303030, fading over the last 16 frames; and a sprite Fx_AddSprite(pos,
 * +0x60-Rand(1000,16000), color +0x84, 1). Installed in +0x40 by Fx_StartShockwave.
 */

typedef struct ShockMatrix {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} ShockMatrix;

typedef struct ShockModel {
    u8 pad0[0xD];
    s8 id;
    u8 pad1[6];
    s32 base[1];
    u8 pad2[0xF4];
    s16 mat[9];
} ShockModel;

typedef struct ShockTail {
    u8 pad0[0xC];
    s32 depth;
    u8 pad1[0x26 - 0x10];
    s16 timer;
    u8 pad2[0x30 - 0x28];
    s32 color;
} ShockTail;

typedef struct Shockwave {
    u8 pad0[0x54];
    ShockModel *model;
    u8 pad1[4];
    s32 *colors;
    u8 pad2[0x68 - 0x60];
    s16 state;
    u8 pad3[0x72 - 0x6A];
    s16 modelId;
    s16 scale;
    s16 pad4;
    s16 delta;
    s16 timer;
    s16 dark;
} Shockwave;

extern s32 D_80056964;
extern s16 D_8011A19C;

extern void Model_DrawAt(s32, void *, void *, s32, s32, s32, s32);
extern void Fx_AddScreenFlash(s32, s32, s32);
extern s32 Gfx_ScaleColor(s32, s32);
extern s32 Math_RandRange(s32, s32);
extern void Fx_QueueGlowDisc(void *, s32, s32, s32);

void Fx_DrawShockwave(Shockwave *fx) {
    ShockMatrix m;
    ShockModel *model;
    s32 *colors;
    ShockTail *tail;
    s32 col;
    s32 one;

    colors = fx->colors;
    model = fx->model;
    D_80056964 = ((colors[2] >> 8) << 16) + ((colors[1] >> 8) << 8) + (colors[0] >> 8);
    one = 1;
    Model_DrawAt(fx->modelId, &model->base[0], &model->mat[0], model->id, one, 0, 0);
    D_80056964 = 0;
    tail = (ShockTail *)&fx->model;
    if (fx->state != one) {
        return;
    }
    if (fx->scale == 2) {
        Fx_AddScreenFlash(0xC8, 0x5A, 0x5A);
    }
    fx->scale += fx->delta;
    fx->timer--;
    if (fx->timer <= 0) {
        fx->scale = 2;
        fx->timer = 0x20;
    }
    m.m[0][0] = (model->mat[0] * fx->scale) >> 8;
    m.m[1][0] = (model->mat[3] * fx->scale) >> 8;
    m.m[2][0] = (model->mat[6] * fx->scale) >> 8;
    m.m[0][1] = (model->mat[1] * 0x55) >> 8;
    m.m[1][1] = (model->mat[4] * 0x55) >> 8;
    m.m[2][1] = (model->mat[7] * 0x55) >> 8;
    m.m[0][2] = (model->mat[2] * fx->scale) >> 8;
    m.m[1][2] = (model->mat[5] * fx->scale) >> 8;
    m.m[2][2] = (model->mat[8] * fx->scale) >> 8;
    if (fx->dark != 0) {
        D_80056964 = 0x303030;
    } else {
        D_80056964 = 0xFF;
    }
    if (tail->timer < 0x10) {
        D_80056964 = Gfx_ScaleColor(D_80056964, tail->timer << 8);
    }
    Model_DrawAt(D_8011A19C, &model->base[0], &m, model->id + 2, 0, 1, 0);
    col = tail->color;
    D_80056964 = 0;
    if (tail->timer < 0x10) {
        col = Gfx_ScaleColor(col, tail->timer << 8);
    }
    Fx_QueueGlowDisc(&model->base[0], tail->depth - Math_RandRange(0x3E8, 0x3E80), col, 1);
}
