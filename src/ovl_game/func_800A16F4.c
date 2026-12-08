#include "common.h"
/** Script_AttachShipTo @ 0x800A16F4 (GAME.OVL) [confirmed]
 * Command 16 callback on (ship, args[parent,mode]): if both are alive (Ai_IsOrderTargetAlive) detaches the ship
 * (Script_DetachShip), sets callback +0x48=0x80030514 and Obj_AttachTo(child entity, parent entity, mode) which
 * takes one of the 45 slots at 0x8011b800.
 */

typedef struct { s32 vx, vy, vz; } SVEC3;

typedef struct Obj {
    u8 pad0[0x14];
    SVEC3 pos;          /* 0x14 */
    SVEC3 goal;         /* 0x20 */
    u8 pad2C[0x1C];
    void (*update)();   /* 0x48 */
} Obj;

typedef struct {
    u8 pad0[0x1C];
    Obj *obj;           /* 0x1C */
} Placed;

void Fx_AddScreenFlash(s32 a, s32 b, s32 c);
void Nebula_LoadFrames(s32 a, s32 b, s32 c);
s32 Ai_IsPlacedObjectAlive(Placed *p);
void Script_DetachShip(Placed *p, s32 a);
void Obj_AttachTo(Obj *obj, Obj *parent, s32 slot);
void Callback_Nop();

extern s16 D_8005FA30;
extern s16 D_8005FA34;
extern s16 D_8005FA38;
extern s16 D_8005FA3C;
extern s16 D_8005FA40;
extern s16 D_8005FA42;
extern s16 D_8005FA44;
extern s16 D_8005FA46;
extern s16 D_80058DD4;

s32 Script_Cmd_SetSkyWave(void *self, s32 *args);

s32 Script_Cmd_ScreenFlash(void *self, s32 *args);

s32 Script_Cmd_SpinSky(void *self, s32 *args);

s32 Script_Cmd_LoadNebula(void *self, s32 *args);

s32 Script_AttachShipTo(Placed *self, s32 *args) {
    Placed *parent;
    s32 slot;
    Obj *obj;
    Obj *parentObj;

    parent = (Placed *)args[0];
    slot = args[1];
    if (Ai_IsPlacedObjectAlive(self) && Ai_IsPlacedObjectAlive(parent)) {
        obj = self->obj;
        parentObj = parent->obj;
        Script_DetachShip(self, 0);
        obj->update = Callback_Nop;
        Obj_AttachTo(obj, parentObj, slot);
    }
    return 1;
}

void func_800A1628(Obj *obj);
