/** Snd_StopWarbleLoop @ 0x800CD160 (GAME.OVL) [confirmed]
 * Read: if active: Snd_KeyOffWarbleVoices, null callback (0x80030514), Obj_Destroy, Snd_ResetWarbleLoop; called
 * by Borg_EndCoreBattle.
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

M2C_UNK Obj_Destroy(void *);                        /* extern */
M2C_UNK Snd_KeyOffWarbleVoices();                   /* extern */
M2C_UNK Snd_ResetWarbleLoop();                      /* extern */
extern M2C_UNK Callback_Nop;
extern void *D_80117140;

void Snd_StopWarbleLoop(void) {
    if (D_80117140 != NULL) {
        Snd_KeyOffWarbleVoices();
        M2C_FIELD(D_80117140, M2C_UNK **, 0x48) = &Callback_Nop;
        Obj_Destroy(D_80117140);
        Snd_ResetWarbleLoop();
    }
}
