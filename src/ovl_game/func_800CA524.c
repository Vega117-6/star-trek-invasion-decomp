/** Hazard_CreateGravityWell @ 0x800CA524 (GAME.OVL) [confirmed]
 * At the script record position (+8) or the living entity (+0x1C -> +0x14) creates a particle object
 * (Vortex_AttachParticles, state +0x166=1, update Vortex_UpdateParticles, draw Vortex_Draw) and an object with
 * model Trk_LoadByIndex(0xD7) with update Hazard_UpdateGravityWell and +0x5C = particle object; the script's 2nd
 * argument is not read; sole caller command 77.
 */
#include "common.h"

extern void *Obj_Create(s32, s32, s32, s32, s32);
extern s32 Trk_LoadByIndex(s32, s32);
extern void Vortex_AttachParticles(void *, s32, s32);
extern void Vortex_UpdateParticles(void);
extern void Vortex_Draw(void);
extern void Hazard_UpdateGravityWell(void);
extern void func_800CA8AC(void);

void Hazard_CreateGravityWell(void *arg0) {
    s32 spawn[3];
    s32 trackId;
    void *obj;
    void *obj2;

    trackId = Trk_LoadByIndex(0xD7, 1);
    if (*(void **)((u8 *)arg0 + 0x1C) != NULL) {
        spawn[0] = *(s32 *)(*(u8 **)((u8 *)arg0 + 0x1C) + 0x14);
        spawn[1] = *(s32 *)(*(u8 **)((u8 *)arg0 + 0x1C) + 0x18);
        spawn[2] = *(s32 *)(*(u8 **)((u8 *)arg0 + 0x1C) + 0x1C);
    } else {
        spawn[0] = *(s32 *)((u8 *)arg0 + 0x8);
        spawn[1] = *(s32 *)((u8 *)arg0 + 0xC);
        spawn[2] = *(s32 *)((u8 *)arg0 + 0x10);
    }
    obj = Obj_Create(0, spawn[0], spawn[1], spawn[2], 1);
    Vortex_AttachParticles(obj, 0x1E, 0);
    *(s8 *)((u8 *)obj + 0x166) = 1;
    *(void **)((u8 *)obj + 0x48) = Vortex_UpdateParticles;
    *(void **)((u8 *)obj + 0x40) = Vortex_Draw;
    obj2 = Obj_Create(trackId, spawn[0], spawn[1], spawn[2], 1);
    *(void **)((u8 *)obj2 + 0x48) = Hazard_UpdateGravityWell;
    *(void **)((u8 *)obj2 + 0x40) = func_800CA8AC;
    *(s32 *)((u8 *)obj2 + 0x54) = 0;
    *(void **)((u8 *)obj2 + 0x5C) = obj;
}
