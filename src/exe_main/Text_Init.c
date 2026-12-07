/** Text_Init @ 0x800321D4 (SLUS_009.24) [confirmed]
 * Sets the text state 0x80065FB0: font=param, colour 0xFF00 (+4), space 5 (+0xA), semi-transparency flag 1
 * (+0xC), letter spacing 1 (+0xE), OT index 0 (+0x10) and 0x80058DFA=1. Called from Game_Main and Frontend_Init.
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

extern s16 D_80058DFA;
extern s32 D_80065FB0;
extern s32 D_80065FB4;
extern s16 D_80065FB8;
extern s16 D_80065FBA;
extern s16 D_80065FBC;
extern s16 D_80065FBE;
extern s16 D_80065FC0;

void Text_Init(s32 arg0) {
    D_80065FB4 = 0xFF00;
    D_80065FBA = 5;
    D_80065FB0 = arg0;
    D_80065FB8 = 0;
    D_80065FBC = 1;
    D_80065FBE = 1;
    D_80065FC0 = 0;
    D_80058DFA = 1;
}
