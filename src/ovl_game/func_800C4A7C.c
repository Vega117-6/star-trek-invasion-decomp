#include "common.h"
/** Mission_LoadObjectivesText @ 0x800C4A7C (GAME.OVL) [confirmed]
 * Called by Game_Main: if mission id 0x8005bcf8 is in 0xD9..0xFB (<0x23) and Res_GetSize(id+0x2a)!=0 loads the
 * resource (the objectives .BUL, docs/missions.md) into a Mem_Alloc(0x1000) buffer and passes it to
 * Text_ParseMissionTextFile (words ls_num/ls_str), then Mem_Free.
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

s32 Mem_Alloc(M2C_UNK);                             /* extern */
M2C_UNK Mem_Free(s32);                              /* extern */
s32 Res_GetSize(s32);                               /* extern */
M2C_UNK Res_Load(s32, s32, M2C_UNK);                /* extern */
M2C_UNK Text_ParseMissionTextFile(M2C_UNK, s32, s32); /* extern */
extern s32 D_8005BCF8;

void Mission_LoadObjectivesText(void) {
    s32 temp_s0;
    s32 temp_v0;
    s32 temp_v0_2;

    if ((u32) (D_8005BCF8 - 0xD9) < 0x23U) {
        temp_s0 = D_8005BCF8 + 0x2A;
        temp_v0 = Res_GetSize(temp_s0);
        if (temp_v0 != 0) {
            temp_v0_2 = Mem_Alloc(0x1000);
            Res_Load(temp_s0, temp_v0_2, 0);
            Text_ParseMissionTextFile(0, temp_v0_2, temp_v0);
            Mem_Free(temp_v0_2);
        }
    }
}
