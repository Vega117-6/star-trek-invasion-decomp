/** Beam_KillByOwner @ 0x800E5508 (GAME.OVL) [confirmed]
 * Walks the active list 8011E464 and calls Beam_Kill on elements with owner +0x14 == param and flag +8 & 1, then
 * zeroes 8005BF28 (flag 0x20000) or 8005C0E8 (0x40000); callers Beam_Alloc, Cam_UpdateViewTarget,
 * Player_UpdateFlight, Player_UpdateWeapons.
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

M2C_UNK Beam_Kill(void *);                          /* extern */
extern s32 D_8005BF28;
extern M2C_UNK D_8005C042;
extern void *D_8011E464;

void Beam_KillByOwner(void *arg0) {
    s32 temp_a0;
    void *var_s0;

    var_s0 = D_8011E464;
    if (var_s0 != NULL) {
        do {
            if ((M2C_FIELD(var_s0, s32 *, 0x14) == arg0) && (M2C_FIELD(var_s0, s32 *, 8) & 1)) {
                Beam_Kill(var_s0);
            }
            var_s0 = M2C_FIELD(var_s0, void **, 0xF4);
        } while (var_s0 != NULL);
    }
    temp_a0 = M2C_FIELD(arg0, s32 *, 0xFC);
    if (temp_a0 & 0x20000) {
        D_8005BF28 = 0;
        return;
    }
    if (temp_a0 & 0x40000) {
        M2C_FIELD(&D_8005C042, s32 *, 0xA6) = 0;
    }
}
