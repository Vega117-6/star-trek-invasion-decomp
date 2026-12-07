/** Mission_Fail @ 0x800A086C (GAME.OVL) [confirmed]
 * Arg = outcome code (4/5). Skips everything if mission 0xf6 (Mission 16) or 80058dce!=0. Stops firing,
 * Xa_Play(99), Voice_Queue(0x7f2), 80058dce=1, 8011d8fa=1, results screen (callback 8009899c) with defeat flag
 * +0x88/+0x8a=1. Does not increment won missions.
 */
#include "common.h"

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

M2C_UNK Color_InitFade(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK Game_StopMediaStreams();                    /* extern */
void *Obj_Create(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK Tractor_ReleaseHeldObjectOfShip(s32);       /* extern */
M2C_UNK Voice_Queue(M2C_UNK);                       /* extern */
M2C_UNK Voice_Stop(M2C_UNK, M2C_UNK);               /* extern */
M2C_UNK Weapon_StopFiring(s32);                     /* extern */
M2C_UNK Xa_Play(M2C_UNK, u16, M2C_UNK, M2C_UNK, s32); /* extern */
extern s16 D_80058DCA;
extern s16 D_80058DCE;
extern s32 D_8005BCF8;
extern s32 D_8005BD10;
extern u16 D_8005BD1C;
extern s16 D_80066626;
extern s32 D_80115ED8;
extern s16 D_8011D8FA;
extern M2C_UNK Mission_UpdateResultsScreen;
extern s32 g_PlayerShips;

void Mission_Fail(s32 arg0) {
    s32 unused[2];
    s32 var_s0;
    void *temp_v0;

    if (D_8005BCF8 == 0xF6) {
        D_8005BD10 = arg0;
        return;
    }
    if (D_80058DCE == 0) {
        var_s0 = 0;
        if (D_80058DCA > 0) {
            do {
                Weapon_StopFiring(var_s0);
                var_s0 += 1;
            } while (var_s0 < D_80058DCA);
        }
        Tractor_ReleaseHeldObjectOfShip(g_PlayerShips);
        if (D_80058DCA == 2) {
            Tractor_ReleaseHeldObjectOfShip(D_80115ED8);
        }
        D_8011D8FA = 1;
        Game_StopMediaStreams();
        Xa_Play(0x63, D_8005BD1C, 1, 0, 1);
        Voice_Stop(1, 1);
        Voice_Queue(0x7F2);
        D_80066626 = 1;
        temp_v0 = Obj_Create(0, 0, 0, 0, 1);
        M2C_FIELD(temp_v0, M2C_UNK **, 0x40) = &Mission_UpdateResultsScreen;
        M2C_FIELD(temp_v0, s32 *, 0xB8) = 0;
        D_80058DCE = 1;
        M2C_FIELD(temp_v0, s16 *, 0x60) = (s16) arg0;
        M2C_FIELD(temp_v0, s32 *, 0x94) = 0;
        M2C_FIELD(temp_v0, s16 *, 0x86) = 0;
        M2C_FIELD(temp_v0, s16 *, 0x84) = 0;
        M2C_FIELD(temp_v0, s16 *, 0x5E) = 0;
        M2C_FIELD(temp_v0, s16 *, 0x5C) = 0;
        M2C_FIELD(temp_v0, s16 *, 0x62) = 0;
        M2C_FIELD(temp_v0, s16 *, 0x8A) = 1;
        M2C_FIELD(temp_v0, s16 *, 0x88) = 1;
        Color_InitFade(temp_v0 + 0x64, 0xFF80FF, 0x800000, 0xF, 0);
    }
}
