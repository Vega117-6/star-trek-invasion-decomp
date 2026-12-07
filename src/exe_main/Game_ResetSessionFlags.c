/** Game_ResetSessionFlags @ 0x800294F0 (SLUS_009.24) [confirmed]
 * sets the block 0x8005BD30..0x8005BD4C (0x8005BD30/31=0, BD32=1, BD34=BD38=0x1C, BD44=1, rest 0); called from
 * Game_InitSettings and Game_ResetSession; the meaning of the fields is not verified.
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

extern s8 D_8005BD30;
extern s8 D_8005BD31;
extern s8 D_8005BD32;
extern s32 D_8005BD34;
extern s32 D_8005BD38;
extern s32 D_8005BD3C;
extern s32 D_8005BD40;
extern s32 D_8005BD44;
extern s32 D_8005BD48;
extern s32 D_8005BD4C;

void Game_ResetSessionFlags(void) {
    D_8005BD34 = 0x1C;
    D_8005BD38 = 0x1C;
    D_8005BD44 = 1;
    D_8005BD3C = 0;
    D_8005BD40 = 0;
    D_8005BD48 = 0;
    D_8005BD4C = 0;
    D_8005BD30 = 0;
    D_8005BD31 = 0;
    D_8005BD32 = 1;
}
