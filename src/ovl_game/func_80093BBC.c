#include "common.h"
/** Fx_DrawAttachedGlowPair @ 0x80093BBC (GAME.OVL) [confirmed]
 * Verified: if object +0x54 is dead (+0xC==0) or at end of duration calls +0x4C; otherwise position =
 * ApplyMatrixLV(matrix +0x58, offset +0x5C) + object position, and two Fx_AddSprite(pos, size +0x78 / +0x7A,
 * color +0x6C / +0x70 per channel * (+0x76/+0x74), 0): linear color fade over +0x74 frames. Primitives emitted
 * by Fx_AddSprite (other batch).
 */

typedef struct GlowOwner {
    u8 pad0[0xC];
    s8 active;
    u8 pad1[7];
    s32 x;
    s32 y;
    s32 z;
} GlowOwner;

typedef struct GlowFx {
    u8 pad0[0x4C];
    void (*onDone)(struct GlowFx *);
    u8 pad1[4];
    GlowOwner *owner;
    s32 matrix;
    u8 offset[0x10];
    s32 colorA;
    s32 colorB;
    s16 maxTimer;
    s16 timer;
    s16 sizeA;
    s16 sizeB;
} GlowFx;

extern void ApplyMatrixLV(s32, void *, s32 *);
extern void Fx_QueueGlowDisc(s32 *, s32, s32, s32);

void Fx_DrawAttachedGlowPair(GlowFx *fx) {
    s32 pos[3];
        s32 col;

    if (fx->owner->active == 0) {
        fx->onDone(fx);
        return;
    }
    ApplyMatrixLV(fx->matrix, &fx->offset[0], pos);
    pos[0] += fx->owner->x;
    pos[1] += fx->owner->y;
    pos[2] += fx->owner->z;
    Fx_QueueGlowDisc(pos, fx->sizeA, (((fx->colorA & 0xFF) * fx->timer) / fx->maxTimer + ((((fx->colorA & 0xFF00) >> 8) * fx->timer) / fx->maxTimer << 8) + ((((fx->colorA & 0xFF0000) >> 16) * fx->timer) / fx->maxTimer << 16)), 0);
    Fx_QueueGlowDisc(pos, fx->sizeB, (((fx->colorB & 0xFF) * fx->timer) / fx->maxTimer + ((((fx->colorB & 0xFF00) >> 8) * fx->timer) / fx->maxTimer << 8) + ((((fx->colorB & 0xFF0000) >> 16) * fx->timer) / fx->maxTimer << 16)), 0);
    fx->timer--;
    if (fx->timer <= 0) {
        fx->onDone(fx);
    }
}
