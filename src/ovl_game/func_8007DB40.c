/** Cloak_StartDecloak @ 0x8007DB40 (GAME.OVL) [confirmed]
 * RENAMED: the sole caller is Cloak_Update, operates on the cloak object at +0x130 of the player state: clears
 * flag 0x10 on the ship (+0x58 of object, +0xfc &= ~0x10), sets state +0x5C=2, resets the target color to 0x8000
 * per channel and recomputes the steps (color and scale +0x138 toward 0) over (0x2D - counter +0x84) frames
 * (minimum 1), then Snd_Play(0x13,0xf). This is the uncloaking phase, not a generic 'inverse scale'.
 */
#include "common.h"

typedef struct CloakFx {
    s32 pad0[0x16];
    s32 *owner;
    s32 state;
    s32 from[3];
    s32 to[3];
    s32 step[3];
    s16 frames;
    s16 alpha;
} CloakFx;
typedef struct CloakObj {
    s32 pad0[0x4C];
    CloakFx *fx;
    s32 pad[1];
    s32 speed;
} CloakObj;
extern void Snd_Play(s32, s32);

void Cloak_StartDecloak(CloakObj *obj) {
    CloakFx *fx = obj->fx;
    s32 n;

    fx->owner[0xFC / 4] &= ~0x10;
    fx->state = 2;
    fx->to[0] = 0x8000;
    fx->to[1] = 0x8000;
    fx->to[2] = 0x8000;
    n = 0x2D - fx->frames;
    if (n == 0) {
        n = 1;
    }
    fx->frames = n;
    fx->step[0] = (fx->to[0] - fx->from[0]) / n;
    fx->step[1] = (fx->to[1] - fx->from[1]) / n;
    fx->step[2] = (fx->to[2] - fx->from[2]) / n;
    fx->alpha = -(obj->speed / n);
    Snd_Play(0x13, 0xF);
}
