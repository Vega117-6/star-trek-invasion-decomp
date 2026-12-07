/** Script_Cmd_StartButtonEvents @ 0x800A41B8 (GAME.OVL) [confirmed]
 * Obj_Create(0,0,0,0,1) and installs Script_PostButtonEvents (+0x48), returns 1; 0 arguments. DSM uses: 2 (MISS1
 * SequenceFinished(1stExerciseStart), MISS16 ButtonPress/Message), with the per-frame callback sending button
 * events 0x34-0x3B.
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

void *Obj_Create(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
extern M2C_UNK Script_PostButtonEvents;

s32 Script_Cmd_StartButtonEvents(void) {
    M2C_FIELD(Obj_Create(0, 0, 0, 0, 1), M2C_UNK **, 0x48) = &Script_PostButtonEvents;
    return 1;
}
