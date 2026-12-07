/** BorgTube_Init @ 0x800D35C0 (GAME.OVL) [confirmed]
 * One-line wrapper: calls CreateElements; called by Borg_InitLevel (800d3690).
 */
#include "common.h"

/* identical to CdFlush (matched), with its names changed by decomp.wtf */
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

M2C_UNK BorgTube_CreateElements();                                 /* extern */

void BorgTube_Init(void) {
    BorgTube_CreateElements();
}
