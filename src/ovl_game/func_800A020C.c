/** Script_NopPostCommandHook @ 0x800A020C (GAME.OVL) [confirmed]
 * Empty body. Called after every native command (Script_OpCallNative jal 8009de48), after every order
 * (Script_Op_IssueOrder 8009df40) and at the end of Script_Init (8009f028): not an init hook. The Ghidra comment
 * 'SsUtVibrate' is a false match.
 */
#include "common.h"

/* identical to func_80023524 (matched), with its names changed by decomp.wtf */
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

void Script_NopPostCommandHook(void) {

}
