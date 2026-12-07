/** Databank_SetPage @ 0x8007C1B8 (FRONTEND.OVL) [confirmed]
 * Read: 0x800AB2F4 = page, clears 0x800AB2FC and sets the factors 0x800AAB04 and 0x80093DA4 to 0x10000; called
 * from Screen_Databank_Handler.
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

extern s32 D_800AAB04;
extern s32 D_800AB2F4;
extern s32 D_800AB2FC;
extern M2C_UNK Fx_DrawAttachedGlowPair;

void Databank_SetPage(s32 arg0) {
    D_800AAB04 = 0x10000;
    D_800AB2F4 = arg0;
    M2C_FIELD(&Fx_DrawAttachedGlowPair, s32 *, 0x1E8) = 0x10000;
    D_800AB2FC = 0;
}
