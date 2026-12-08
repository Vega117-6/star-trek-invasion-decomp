#include "common.h"
/** Script_Cmd_EnablePlayerWeapons @ 0x800A2440 (GAME.OVL) [confirmed]
 * Native command 38 (2 args): writes 0x80058de8 / 0x80058dea, which Player_UpdateWeapons checks before firing
 * (strings 'Primary Weapons Disabled' / 'Secondary Weapons Disabled').
 */

/* identical to Script_Cmd_SetSkyWave (matched), with its names changed by decomp.wtf */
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
extern s16 D_80058DE8;
extern s16 D_80058DEA;
extern s16 D_80058DD4;

s32 Script_Cmd_EnablePlayerWeapons(void *self, s32 *args) {
    D_80058DE8 = args[0];
    D_80058DEA = args[1];
    return 1;
}

s32 Script_Cmd_ScreenFlash(void *self, s32 *args);

s32 Script_Cmd_SpinSky(void *self, s32 *args);

s32 Script_Cmd_LoadNebula(void *self, s32 *args);

s32 Script_AttachShipTo(Placed *self, s32 *args);

void func_800A1628(Obj *obj);
