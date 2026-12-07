/** Gfx_UpdateLightTransition @ 0x80092B60 (GAME.OVL) [confirmed]
 * Adds the steps to direction +0x54..+0x5c and color +0x7c..+0x84, calls Light_SetDirection/Light_SetColor
 * (color>>12), copies the normalized direction into light+0x298..+0x29c (table 8005bbc0); when the duration runs
 * out calls +0x4c.
 */
#include "common.h"

typedef struct LightObj {
    u8 pad[0x298];
    s16 dir[3]; /* 0x298 */
} LightObj;

typedef struct LightTransition {
    u8 pad00[0x4C];
    void (*onDone)(struct LightTransition *); /* 0x4C */
    u8 pad50[0x4];
    s32 dir[3];      /* 0x54 */
    u8 pad60[0x4];
    s32 dirStep[3];  /* 0x64 */
    u8 pad70[0x4];
    s32 frames;      /* 0x74 */
    s32 lightIndex;  /* 0x78 */
    s32 color[3];    /* 0x7C */
    s32 colorStep[3]; /* 0x88 */
} LightTransition;

extern LightObj *D_8005BBC0[];
extern void Light_SetDirection(s32 index, s32 *dir);
extern void Light_SetColor(s32 index, s32 r, s32 g, s32 b);
extern void Math_NormalizeVector(s32 *in, s32 *out);

void Gfx_UpdateLightTransition(LightTransition *t) {
    s32 *dir = t->dir;
    LightObj *obj;
    s32 norm[3];

    t->dir[0] += t->dirStep[0];
    t->dir[1] += t->dirStep[1];
    t->dir[2] += t->dirStep[2];
    t->color[0] += t->colorStep[0];
    t->color[1] += t->colorStep[1];
    t->color[2] += t->colorStep[2];
    obj = D_8005BBC0[t->lightIndex];
    Light_SetDirection(t->lightIndex, dir);
    Light_SetColor(t->lightIndex, t->color[0] >> 12, t->color[1] >> 12, t->color[2] >> 12);
    Math_NormalizeVector(dir, norm);
    obj->dir[0] = norm[0];
    obj->dir[1] = norm[1];
    obj->dir[2] = norm[2];
    if (--t->frames <= 0) {
        t->onDone(t);
    }
}
