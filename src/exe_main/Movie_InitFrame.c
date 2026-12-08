#include "common.h"
/** Movie_InitFrame @ 0x800421F4 (SLUS_009.24) [confirmed]
 * Read: Pool_Alloc(4), ClearOTag and 4 AddPrim (the 4 frame lines) for a movie buffer. Called from Movie_Open.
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

M2C_UNK AddPrim(s32, void *);                       /* extern */
M2C_UNK ClearOTag(s32, M2C_UNK);                    /* extern */
void *Pool_Alloc(M2C_UNK);                          /* extern */
extern M2C_UNK D_800699E0;

void Movie_InitFrame(s32 arg0, s32 arg1) {
    s32 temp_s1;
    void *temp_s0;
    void *temp_v0;

    temp_v0 = Pool_Alloc(4);
    temp_s1 = temp_v0 + 0x10;
    M2C_FIELD(((arg1 * 4) + arg0), void **, 0x18) = temp_v0;
    temp_s0 = (arg1 << 6) + (u8 *)&D_800699E0;
    M2C_FIELD(temp_v0, s32 *, 0x18) = arg0;
    M2C_FIELD(temp_v0, void **, 0x14) = temp_s0;
    ClearOTag(temp_s1, 1);
    AddPrim(temp_s1, temp_s0);
    AddPrim(temp_s1, temp_s0 + 0x10);
    AddPrim(temp_s1, temp_s0 + 0x20);
    AddPrim(temp_s1, temp_s0 + 0x30);
}
