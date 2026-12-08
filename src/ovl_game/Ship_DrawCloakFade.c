#include "common.h"
/** Ship_DrawCloakFade @ 0x800A5BF0 (GAME.OVL) [confirmed]
 * Read: Obj_CopyTransform from the ship, SetBackColor and light colours 8005c490 scaled by +0xb8/0x5a,
 * transparency DAT_80056990, Obj_DrawModel, restores.
 */

typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    s8 pad0[0xC];
    s8 cloaked;
} ShipModel;

typedef struct Obj {
    s8 pad0[0xD];
    s8 bright;
    s8 pad1[0x4C - 0xE];
    void (*draw)(struct Obj *);
    s8 pad2[0xB8 - 0x50];
    s32 fade;
    s8 pad3[0xD0 - 0xBC];
    ShipModel *model;
} Obj;

typedef struct {
    s16 r, g, b;
    s16 pad[9];
} LightColor;

extern s16 D_8005C484;
extern s16 D_8005C486;
extern s16 D_8005C488;
extern LightColor D_8005C490[];
extern s32 D_800569A4;
extern s32 D_80056990;
extern s32 g_FrameCounter;
extern s32 D_80056AE4;

void Obj_CopyTransform(ShipModel *m, Obj *o);
void SetBackColor(s32 r, s32 g, s32 b);
void ReadColorMatrix(MATRIX *m);
void SetColorMatrix(MATRIX *m);
void Obj_DrawModel(Obj *o);
void Light_SetColor(s32 i, s32 r, s32 g, s32 b);

void Ship_DrawCloakFade(Obj *s)
{
    MATRIX m;
    s32 i;
    s32 r, g, b;
    s32 t;

    if (s->model->cloaked == 0) {
        s->draw(s);
        return;
    }
    Obj_CopyTransform(s->model, s);
    r = D_8005C484 * s->fade / 90;
    g = D_8005C486 * s->fade / 90;
    b = D_8005C488 * s->fade / 90;
    SetBackColor(r, g, b);
    for (i = 0; i < D_800569A4; i++) {
        r = D_8005C490[i].r * s->fade / 90;
        g = D_8005C490[i].g * s->fade / 90;
        b = D_8005C490[i].b * s->fade / 90;
        ReadColorMatrix(&m);
        m.m[0][i] = (r << 12) >> 8;
        m.m[1][i] = (g << 12) >> 8;
        m.m[2][i] = (b << 12) >> 8;
        SetColorMatrix(&m);
    }
    if (s->bright > 0) {
        D_80056990 = s->fade * 100 / 90;
    } else {
        D_80056990 = s->fade * 220 / 90;
    }
    D_80056AE4 = g_FrameCounter << 7;
    Obj_DrawModel(s);
    SetBackColor(D_8005C484, D_8005C486, D_8005C488);
    for (i = 0; i < D_800569A4; i++) {
        Light_SetColor(i, D_8005C490[i].r, D_8005C490[i].g, D_8005C490[i].b);
    }
    D_80056990 = 0;
}
