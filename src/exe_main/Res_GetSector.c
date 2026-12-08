#include "common.h"
/** Res_GetSector @ 0x80040E98 (SLUS_009.24) [confirmed]
 * Returns *Res_GetEntry(): first field of the TOC entry (LBA/sector). Used by Movie_Open, Snd_LoadBank,
 * Xa_LoadBank, Briefing_CheckSecretCode and Frontend_Main.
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

s32 *Res_GetEntry();                                /* extern */

s32 Res_GetSector(void) {
    return *Res_GetEntry();
}
