/** cd_read @ 0x80046A9C (SLUS_009.24) [confirmed]
 * string 'Read error in cd_read(PVD)' in CD_newmedia; CdIntToPos + CdControl(Setloc) + CdRead + CdReadSync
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

M2C_UNK CdControl(M2C_UNK, M2C_UNK *, M2C_UNK);     /* extern */
M2C_UNK CdIntToPos(M2C_UNK, M2C_UNK *);             /* extern */
M2C_UNK CdRead(s32, M2C_UNK, M2C_UNK);              /* extern */
s32 CdReadSync(M2C_UNK, M2C_UNK);                   /* extern */

s32 cd_read(s32 arg0, M2C_UNK arg1, M2C_UNK arg2) {
    M2C_UNK sp10;

    CdIntToPos(arg1, &sp10);
    CdControl(2, &sp10, 0);
    CdRead(arg0, arg2, 0x80);
    return CdReadSync(0, 0) == 0;
}
