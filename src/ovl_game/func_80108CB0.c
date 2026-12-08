#include "common.h"
/** Borg_UpdateCoreRemnant @ 0x80108CB0 (GAME.OVL) [confirmed]
 * Object created by OnCoreDestroyed (+0xFC|=0x20002000, tractorable): rotates +0xE and waits for +0xFC&0x1000
 * (caught by tractor beam); then creates controller 80108A78, Ship_StartVanish, BorgTube_OpenDoor, event 0x3C,
 * 80058DE4=2; no wait timer.
 */

/* machine draft (m2c), tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK BorgTube_OpenDoor(s32 *);                   /* extern */
M2C_UNK Mission_PostShipEvent(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
void *Obj_Create(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK Ship_StartVanish(void *);                   /* extern */
extern M2C_UNK Borg_UpdateEscapeSequence;
extern M2C_UNK Borg_UpdateLifetime;
extern M2C_UNK Callback_Nop;
extern M2C_UNK D_80058DE2;
extern s32 D_801186BC[];
extern void *g_CurrentCamera;

void Borg_UpdateCoreRemnant(void *arg0) {
    void *temp_v0;

    M2C_FIELD(arg0, u16 *, 0xE) = (u16) (M2C_FIELD(arg0, u16 *, 0xE) + 0xA);
    if ((M2C_FIELD(arg0, s32 *, 0xFC) & 0x1000) && (M2C_FIELD(arg0, s32 *, 0x54) == 0)) {
        M2C_FIELD(arg0, s32 *, 0x54) = 1;
        M2C_FIELD(arg0, s32 *, 0x3C) = 0;
        temp_v0 = Obj_Create(0, 0, 0, 0, 1);
        M2C_FIELD(temp_v0, M2C_UNK **, 0x48) = &Borg_UpdateEscapeSequence;
        M2C_FIELD(temp_v0, s32 *, 0xB8) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x5C) = 0;
        Ship_StartVanish(arg0);
        M2C_FIELD(arg0, M2C_UNK **, 0x48) = &Borg_UpdateLifetime;
        M2C_FIELD(arg0, s32 *, 0xB8) = 0x5A;
        M2C_FIELD(arg0, M2C_UNK **, 0x40) = &Callback_Nop;
        D_801186BC[0] &= ~0x20;
        BorgTube_OpenDoor(D_801186BC);
        Mission_PostShipEvent(M2C_FIELD(*M2C_FIELD(g_CurrentCamera, void ***, 4), s32 *, 0x50), 0x3C, 0, 0, 0);
        M2C_FIELD(&D_80058DE2, s16 *, 2) = 2;
    }
}
