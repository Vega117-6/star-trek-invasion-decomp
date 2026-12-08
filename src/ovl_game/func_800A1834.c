#include "common.h"
/** Script_Cmd_SetSkyWave @ 0x800A1834 (GAME.OVL) [confirmed]
 * Command 19 (2 args): 8005fa44 = wave amplitude (0 = off), 8005fa46 = maximum of the random phase step
 * (Math_RandRange(4, fa46) in Sky_Draw line 245). Real values (40,120) (80,125) (90,30) (80,70). 5 uses/4 files.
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

s32 Script_Cmd_SetSkyWave(void *self, s32 *args) {
    D_8005FA44 = args[0];
    D_8005FA46 = args[1];
    return 1;
}

s32 Script_Cmd_ScreenFlash(void *self, s32 *args);

s32 Script_Cmd_SpinSky(void *self, s32 *args);

s32 Script_Cmd_LoadNebula(void *self, s32 *args);

s32 Script_AttachShipTo(Placed *self, s32 *args);

void func_800A1628(Obj *obj);
