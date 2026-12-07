/** Snd_RestartWreckageLoops @ 0x800C0780 (GAME.OVL) [confirmed]
 * Read: scans the object list 6 (next +0x138) and for those with +0xC!=0 restarts sound 0x81 with
 * Snd_PlayAtPosition, saving the handle at +0x74; called by Snd_RestartAllLoops.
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

void *Obj_GetListHead(M2C_UNK);                     /* extern */
s32 Snd_PlayAtPosition(void *, M2C_UNK);            /* extern */

void Snd_RestartWreckageLoops(void) {
    void *var_s0;

    var_s0 = Obj_GetListHead(6);
    if (var_s0 != NULL) {
        do {
            if (M2C_FIELD(var_s0, s8 *, 0xC) != 0) {
                M2C_FIELD(var_s0, s32 *, 0x74) = Snd_PlayAtPosition(var_s0 + 0x14, 0x81);
            }
            var_s0 = M2C_FIELD(var_s0, void **, 0x138);
        } while (var_s0 != NULL);
    }
}
