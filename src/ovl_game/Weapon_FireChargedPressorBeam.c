#include "common.h"
/** Weapon_FireChargedPressorBeam @ 0x800FA5BC (GAME.OVL) [confirmed]
 * Read: WeaponCharge_Stop, Beam_CreatePlayerType1 (type 1 beam), 8005BF28[p]=1, sounds 0x9F and 0x7F.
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

M2C_UNK Beam_CreatePressorBeam(s32);                /* extern */
M2C_UNK Snd_Play(M2C_UNK, M2C_UNK);                 /* extern */
M2C_UNK WeaponCharge_Stop();                        /* extern */
extern s16 D_80058DCC;
extern M2C_UNK D_8005BF28;

void Weapon_FireChargedPressorBeam(s32 arg0) {
    WeaponCharge_Stop();
    Beam_CreatePressorBeam(arg0);
    *(&D_8005BF28 + (D_80058DCC * 0x70)) = 1;
    Snd_Play(0x9F, 0xF);
    Snd_Play(0x7F, 0xF);
}
