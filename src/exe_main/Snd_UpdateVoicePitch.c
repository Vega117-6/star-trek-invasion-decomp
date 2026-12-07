/** Snd_UpdateVoicePitch @ 0x8003ECD0 (SLUS_009.24) [confirmed]
 * Read: writes the frequency (channel +4) to the voice's VOICE_00_ADPCM_SAMPLE_RATE.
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

void Snd_UpdateVoicePitch(s32 arg0, void *arg1, s32 arg2) {
    M2C_FIELD(((M2C_FIELD((arg0 + arg2), s8 *, 0x14) * 0x10) + 0x1F800000), u16 *, 0x1C04) = (u16) M2C_FIELD(arg1, u16 *, 4);
}
