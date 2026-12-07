/** Databank_FreeModels @ 0x8008F638 (FRONTEND.OVL) [confirmed]
 * Frees the models loaded in 0x8009890C/0x80098910 and restores the graphics state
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

M2C_UNK Databank_Nop();                             /* extern */
M2C_UNK Model_FreeAll();                            /* extern */
M2C_UNK Model_FreeSlot(s32);                        /* extern */
M2C_UNK Vram_AddPages(s32);                         /* extern */
M2C_UNK Vram_Reset();                               /* extern */
extern s32 D_800AAA40;
extern M2C_UNK Text_DrawSplitLine;

void Databank_FreeModels(void) {
    if (M2C_FIELD(&Text_DrawSplitLine, s32 *, 0x5C) != -1) {
        Model_FreeSlot(M2C_FIELD(&Text_DrawSplitLine, s32 *, 0x5C));
    }
    if (M2C_FIELD(&Text_DrawSplitLine, s32 *, 0x60) != -1) {
        Model_FreeSlot(M2C_FIELD(&Text_DrawSplitLine, s32 *, 0x60));
    }
    Model_FreeAll();
    Vram_Reset();
    Vram_AddPages(D_800AAA40);
    M2C_FIELD(&Text_DrawSplitLine, s32 *, 0x5C) = -1;
    M2C_FIELD(&Text_DrawSplitLine, s32 *, 0x60) = -1;
    Databank_Nop();
}
