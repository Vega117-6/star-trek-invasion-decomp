/** BorgTube_OnSpinnerHit @ 0x800D153C (GAME.OVL) [confirmed]
 * Callback +0x50 of bgtutu (type 0x800): if element+0x48 lacks 0x40, white flash, DisableSpinner, sets 0x40 and
 * Snd_PlayExplosion; installed by SpawnElementShip.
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

M2C_UNK BorgTube_DisableSpinner(void *, void *);    /* extern */
M2C_UNK Fx_AddScreenFlash(M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK Snd_PlayExplosion(void *, M2C_UNK);         /* extern */

void BorgTube_OnSpinnerHit(void *arg0) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x58);
    if (!(M2C_FIELD(temp_s0, s32 *, 0x48) & 0x40)) {
        Fx_AddScreenFlash(0xFF, 0xFF, 0xFF);
        BorgTube_DisableSpinner(arg0, temp_s0);
        M2C_FIELD(temp_s0, s32 *, 0x48) = (s32) (M2C_FIELD(temp_s0, s32 *, 0x48) | 0x40);
        Snd_PlayExplosion(arg0 + 0x14, 1);
    }
}
