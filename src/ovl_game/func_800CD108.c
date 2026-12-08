#include "common.h"
/** Snd_StartWarbleLoop @ 0x800CD108 (GAME.OVL) [confirmed]
 * Read: if the object 0x80117140 does not exist creates it (Obj_Create) with callback Snd_UpdateWarbleLoop and
 * calls Snd_KeyOnWarbleVoices; called by Borg_StartCoreBattle.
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

void *Obj_Create(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK Snd_KeyOnWarbleVoices();                    /* extern */
extern void *D_80117140;
extern M2C_UNK Snd_UpdateWarbleLoop;

void Snd_StartWarbleLoop(void) {
    void *temp_v0;

    if (D_80117140 == NULL) {
        temp_v0 = Obj_Create(0, 0, 0, 0, 1);
        D_80117140 = temp_v0;
        M2C_FIELD(temp_v0, M2C_UNK **, 0x48) = &Snd_UpdateWarbleLoop;
        Snd_KeyOnWarbleVoices();
    }
}
