#include "common.h"
/** Cloak_Start @ 0x8007D970 (GAME.OVL) [confirmed]
 * Verified: Obj_Create(0,0,0,0,1) with +0x48=Cloak_Update and +0x50=Cloak_End, ship flag +0xfc|=0x10, player
 * state +0x130=object, +0x134=color (initial 0x808080), +0x138=scale; param_4==0 starts from state 0 (fade-in
 * over 45 frames of +0x60/+0x64/+0x68 from 0x8000 to 0x1000/0x1000/0x5000, i.e. RGB 10,10,50 bluish, scale
 * +0x138 from 0 to ~0x6400 in steps of 0x238), param_4!=0 jumps to state 1 already cloaked (scale 0x6400);
 * duration +0x88 = param_3 (0 = no limit, drains energy) or 0x276 (630 frames) if param_3==0 and
 * DAT_8011daf6!=0; Snd_Play(0x13,0xf). In the decompile the only caller is Versus_SpawnPlayerShips (800c8c58)
 * with param_3=1 and param_4=1 (entry effect); the other callers in the previous note do not appear in the
 * caller list and were not verified.
 */

typedef struct CloakData {
    void *target;
    void *owner;
    s32 mode;
    s32 scale[3];
    s32 from[3];
    s32 step[3];
    s16 frames;
    s16 a;
    s16 b;
} CloakData;

typedef struct CloakObj {
    u8 pad0[0x48];
    void *update;
    s32 unk4C;
    void *end;
    CloakData d;
} CloakObj;

typedef struct CloakTarget {
    u8 pad[0x130];
    CloakObj *obj;
    s32 color;
    s32 value;
} CloakTarget;

extern void *Cloak_Update;
extern void *Cloak_End;
extern struct { s16 value; } D_8011DAF6;
CloakObj *Obj_Create(s32, s32, s32, s32, s32);
void Snd_Play(s32, s32);

void Cloak_Start(u8 *owner, CloakTarget *target, s32 arg2, s32 arg3) {
    CloakObj *obj;
    CloakData *d;

    obj = Obj_Create(0, 0, 0, 0, 1);
    obj->update = &Cloak_Update;
    obj->end = &Cloak_End;
    d = &obj->d;
    *(s32 *)(owner + 0xFC) |= 0x10;
    target->obj = obj;
    target->color = 0x808080;
    d->target = target;
    d->owner = owner;
    if (arg3 != 0) {
        d->scale[0] = 0x1000;
        d->scale[1] = 0x1000;
        d->scale[2] = 0x5000;
        d->mode = 1;
        d->frames = 0;
        target->value = 0x6400;
    } else {
        d->from[0] = 0x1000;
        d->from[1] = 0x1000;
        d->from[2] = 0x5000;
        d->scale[0] = 0x8000;
        d->scale[1] = 0x8000;
        d->scale[2] = 0x8000;
        d->mode = 0;
        d->frames = 0x2D;
        target->value = 0;
    }
    d->step[0] = (d->from[0] - d->scale[0]) / 45;
    d->step[1] = (d->from[1] - d->scale[1]) / 45;
    d->step[2] = (d->from[2] - d->scale[2]) / 45;
    d->a = 0x238;
    if (D_8011DAF6.value == 0) goto use_arg;
    if (arg2 != 0) goto use_arg;
    d->b = 0x276;
    goto done_b;
use_arg:
    d->b = arg2;
done_b:
    Snd_Play(0x13, 0xF);
}
