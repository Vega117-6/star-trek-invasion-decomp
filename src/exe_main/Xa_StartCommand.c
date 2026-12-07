/** Xa_StartCommand @ 0x800412BC (SLUS_009.24) [confirmed]
 * Read: state 1, sets the XA level/volume (+5/+6) from +0xC and +0xA, Snd_SetCdVolume(0) and CdControl with the
 * command param_2. Called from Xa_DrvStart.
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

s32 CdControl(s32, void *, u8 *);                   /* extern */
M2C_UNK Cd_SetResult(void *, u8);                   /* extern */
M2C_UNK Snd_SetCdVolume(M2C_UNK);                   /* extern */
extern s32 D_80056C74;

void Xa_StartCommand(void *arg0, s32 arg1) {
    u8 sp10;
    void *temp_a0;

    temp_a0 = M2C_FIELD(arg0, void **, 0x10);
    M2C_FIELD(arg0, s8 *, 9) = 1;
    if (M2C_FIELD(temp_a0, s32 *, 0xC) != 0) {
        M2C_FIELD(temp_a0, s8 *, 6) = 0;
        M2C_FIELD(temp_a0, s8 *, 5) = 0;
    } else {
        M2C_FIELD(temp_a0, s8 *, 7) = 3;
        M2C_FIELD(temp_a0, s8 *, 5) = 0x7F;
        M2C_FIELD(temp_a0, s8 *, 6) = (s8) (-(M2C_FIELD(temp_a0, u16 *, 0xA) == 0) & 0x7F);
    }
    Snd_SetCdVolume(0);
    D_80056C74 = 1;
    if (CdControl(arg1 & 0xFF, arg0 + 0xC, &sp10) == 0) {
        Cd_SetResult(arg0, sp10);
    }
}
