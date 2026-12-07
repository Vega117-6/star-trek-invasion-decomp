/** Fx_UpdateWreckSound @ 0x800C07E0 (GAME.OVL) [confirmed]
 * Verified: callback +0x48 of the pieces created by Fx_SpawnWreckageChunk; keeps the sound loop 0x81 in +0x74:
 * in frames with (DAT_800569BC&0xF)!=0 updates with Snd_SetVoice3D(pos,voice,8000), otherwise stops and restarts
 * with Snd_PlayAtPosition(0x81); every 8 frames ((&7)==0) a random impact sound via Snd_PickImpactSound.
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

s32 Snd_PickImpactSound();                          /* extern */
s32 Snd_PlayAtPosition(void *, s32);                /* extern */
M2C_UNK Snd_SetVoice3D(void *, s32, M2C_UNK);       /* extern */
M2C_UNK Snd_Stop(s32, s32);                         /* extern */
extern s32 g_FrameCounter;

void Fx_UpdateWreckSound(void *arg0) {
    s32 temp_a1;
    void *var_a0;

    temp_a1 = M2C_FIELD(arg0, s32 *, 0x74);
    if (temp_a1 != 0) {
        if (!(g_FrameCounter & 0xF)) {
            Snd_Stop(temp_a1, temp_a1);
            var_a0 = arg0 + 0x14;
            goto block_5;
        }
        Snd_SetVoice3D(arg0 + 0x14, temp_a1, 0x1F40);
    } else {
        var_a0 = arg0 + 0x14;
block_5:
        M2C_FIELD(arg0, s32 *, 0x74) = Snd_PlayAtPosition(var_a0, 0x81);
    }
    if (!(g_FrameCounter & 7)) {
        Snd_PlayAtPosition(arg0 + 0x14, Snd_PickImpactSound());
    }
}
