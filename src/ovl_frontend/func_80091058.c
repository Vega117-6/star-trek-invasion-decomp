/** MDEC_in @ 0x80091058 (FRONTEND.OVL) [confirmed]
 * PsyQ libpress: MDEC_in_sync, enables DMA0 in DPCR, MADR/BCR and starts the MDEC in channel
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

M2C_UNK MDEC_in_sync();                             /* extern */
extern M2C_UNK Mission_UpdateResultsScreen;

void MDEC_in(s32 *arg0, u32 arg1) {
    MDEC_in_sync();
    *M2C_FIELD(&Mission_UpdateResultsScreen, s32 **, 0xF58) |= 0x88;
    *M2C_FIELD(&Mission_UpdateResultsScreen, s32 **, 0xF20) = (s32 *)((u8 *)arg0 + 4);
    *M2C_FIELD(&Mission_UpdateResultsScreen, s32 **, 0xF24) = ((arg1 >> 5) << 0x10) | 0x20;
    *M2C_FIELD(&Mission_UpdateResultsScreen, s32 **, 0xF50) = *arg0;
    *M2C_FIELD(&Mission_UpdateResultsScreen, s32 **, 0xF28) = 0x01000201;
}
