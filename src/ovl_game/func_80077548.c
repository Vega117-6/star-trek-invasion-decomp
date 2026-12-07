/** Cam_SetViewMode @ 0x80077548 (GAME.OVL) [confirmed]
 * Writes 80058e08[player]=param_3 and camera 8005b470 (stride 0x5c): +0x00=1, +0x58=mode; mode 0:
 * state+0xE=param_4 and obj+0x100 |=1; otherwise camera pos +8 = Obj_GetCameraOffset + ship pos, +0x28 = -Y
 * column, obj+0x100 &=~1. Which mode is internal/external is not verified; called by Mission_SpawnPlayer and the
 * Select button.
 */
#include "common.h"

typedef struct Owner { u8 pad[0x100]; s32 flags; } Owner;
typedef struct Rig { s32 *pad0; Owner *owner; } Rig;
typedef struct Cam {
    s16 mode;
    u8 pad2[6];
    s32 pos[3];
    u8 pad14[0x14];
    s32 rot[3];
    u8 pad34[0x24];
    s16 viewMode;
} Cam;
typedef struct Target { u8 pad[0xE]; s16 f0E; u8 pad10[0xA6]; s16 slot; } Target;
typedef struct Src { u8 pad[0x14]; s32 x, y, z; u8 pad20[0xEE]; s16 r0; u8 pad110[4]; s16 r1; u8 pad116[4]; s16 r2; } Src;
typedef struct RigS { Src *src; Owner *owner; } RigS;
extern s16 D_80058E08[];
extern Cam D_8005B470[];
extern void Cam_SaveState(s16 slot);
extern void Obj_GetCameraOffset(Src *src, s32 *out);

void Cam_SetViewMode(RigS *rig, Target *t, s32 mode, s32 arg) {
    Cam *c;
    D_80058E08[t->slot] = mode;
    Cam_SaveState(t->slot);
    c = &D_8005B470[t->slot];
    c->mode = 1;
    c->viewMode = mode;
    if (mode == 0) {
        t->f0E = arg;
        rig->owner->flags |= 1;
        return;
    }
    Obj_GetCameraOffset(rig->src, c->pos);
    c->pos[0] += rig->src->x;
    c->pos[1] += rig->src->y;
    c->pos[2] += rig->src->z;
    c->rot[0] = -rig->src->r0;
    c->rot[1] = -rig->src->r1;
    c->rot[2] = -rig->src->r2;
    rig->owner->flags &= ~1;
}
