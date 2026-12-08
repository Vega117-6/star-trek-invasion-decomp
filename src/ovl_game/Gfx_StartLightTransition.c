#include "common.h"
/** Gfx_StartLightTransition @ 0x800928C4 (GAME.OVL) [confirmed]
 * Only caller Script_Cmd_LightTransition 800a3c08: Obj_Create with update +0x48, duration +0x74 (min 1), light
 * +0x78, direction from/to in +0x54..+0x5c with step +0x64..+0x6c, 8-bit RGB color in 12.12 at +0x7c..+0x84 with
 * step +0x88..+0x90.
 */

typedef struct LightTransition {
    u8 pad0[0x48];
    void *update;
    u8 pad1[0x54 - 0x4C];
    s32 posX;
    s32 posY;
    s32 posZ;
    u8 pad2[0x64 - 0x60];
    s32 stepX;
    s32 stepY;
    s32 stepZ;
    u8 pad3[0x74 - 0x70];
    s32 frames;
    s32 owner;
    s32 r;
    s32 g;
    s32 b;
    s32 stepR;
    s32 stepG;
    s32 stepB;
} LightTransition;

extern LightTransition *Obj_Create(s32, s32, s32, s32, s32);
extern void Gfx_UpdateLightTransition(void);

void Gfx_StartLightTransition(s32 owner, s32 *from, s32 *to, s32 colorFrom, s32 colorTo, s32 frames) {
    LightTransition *t;
    s32 z;

    if (frames == 0) {
        frames = 1;
    }
    t = Obj_Create(0, 0, 0, 0, 1);
    t->update = Gfx_UpdateLightTransition;
    t->frames = frames;
    t->owner = owner;
    t->stepX = (to[0] - from[0]) / t->frames;
    t->stepY = (to[1] - from[1]) / t->frames;
    t->stepZ = (to[2] - from[2]) / t->frames;
    t->posX = from[0];
    t->posY = from[1];
    t->posZ = from[2];
    t->r = colorFrom & 0xFF;
    t->g = (colorFrom >> 8) & 0xFF;
    t->b = (colorFrom >> 16) & 0xFF;

    t->stepR = ((colorTo & 0xFF) - t->r << 12) / t->frames;
    t->stepG = ((((colorTo >> 8) & 0xFF) - t->g) << 12) / t->frames;
    t->stepB = ((((colorTo >> 16) & 0xFF) - t->b) << 12) / t->frames;

    t->r = t->r << 12;
    t->g = t->g << 12;
    t->b = t->b << 12;
}
