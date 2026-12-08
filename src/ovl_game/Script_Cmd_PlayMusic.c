#include "common.h"
/** Script_Cmd_PlayMusic @ 0x800A0F0C (GAME.OVL) [confirmed]
 * Command 9 (1 arg = track 1..N, 0 = fade-out stop): if an XA voice is playing (8006661c!=0, 80066626==0) the
 * request goes to 80066628 and Voice_Update 800340a4 starts it when the voice ends; otherwise Music_Play (XA
 * table 8004f638). 223 uses/39 files.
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

s32 Music_Play(s32);                                /* extern */
extern s32 D_8006661C;
extern s16 D_80066626;
extern s16 D_80066628;

s32 Script_Cmd_PlayMusic(s32 arg0, s32 *arg1) {
    s32 temp_a0;

    temp_a0 = *arg1;
    if ((D_80066626 == 0) && (D_8006661C != 0)) {
        D_80066628 = (s16) temp_a0;
        return 1;
    }
    return Music_Play(temp_a0);
}
