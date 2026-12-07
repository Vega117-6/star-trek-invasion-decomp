/** Script_Cmd_SpinSky @ 0x800A17B8 (GAME.OVL) [confirmed]
 * Command 18 (5 args), 0 uses in the DSMs: writes 8005fa30 (base duration in frames, reloaded into fa32 by
 * Sky_Draw 8002e998:324 when the nebula restarts), fa34/fa38/fa3c (X/Y/Z angle increments), fa40 (randomness
 * 1..10), fa42=1.
 */
#include "common.h"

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

s32 Script_Cmd_SetSkyWave(void *self, s32 *args) {
    D_8005FA44 = args[0];
    D_8005FA46 = args[1];
    return 1;
}

s32 Script_Cmd_ScreenFlash(void *self, s32 *args) {
    Fx_AddScreenFlash(*args++, args[0], args[1]);
    return 1;
}

s32 Script_Cmd_SpinSky(void *self, s32 *args) {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    u32 speed;

    a = *args++;
    b = *args++;
    c = *args++;
    speed = args[1];
    d = args[0];
    D_8005FA42 = 1;
    D_8005FA30 = a;
    D_8005FA34 = b;
    D_8005FA38 = c;
    D_8005FA3C = d;
    if (speed == 0) {
        speed = 1;
    } else if (speed > 10) {
        speed = 10;
    }
    D_8005FA40 = speed;
    return 1;
}

s32 Script_Cmd_LoadNebula(void *self, s32 *args) {
    Nebula_LoadFrames(*args++, args[0], args[1]);
    D_80058DD4 = 1;
    return 1;
}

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

void func_800A1628(Obj *obj) {
    if (obj->pos.vx == obj->goal.vx && obj->pos.vy == obj->goal.vy && obj->pos.vz == obj->goal.vz) {
        obj->update = Callback_Nop;
        return;
    }
    obj->pos.vx += (obj->pos.vx - obj->goal.vx) >> 4;
    obj->pos.vy += (obj->pos.vy - obj->goal.vy) >> 4;
    obj->pos.vz += (obj->pos.vz - obj->goal.vz) >> 4;
}
