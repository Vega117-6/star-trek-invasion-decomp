/** Game_InitGlobals @ 0x800190FC (SLUS_009.24) [confirmed]
 * called from main (80019188): sets 0x80058DCA=1 (number of players), 0x80058C98=&0x8005B538 (current camera
 * pointer), clears 0x80058DCC (viewport index), 0x80059044 and the player fields 0x8005BD8E..BD9A; no other
 * code.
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

extern s16 D_80058DCA;
extern s16 D_80058DCC;
extern s16 D_80058DD6;
extern s16 D_80058DE2;
extern s16 D_80058DEE;
extern s16 D_80058DF0;
extern s16 D_80058DF8;
extern s16 D_80058DFA;
extern s16 D_80059044;
extern M2C_UNK D_8005B538;
extern s16 D_8005BD8E;
extern s16 D_8005BD90;
extern s16 D_8005BD94;
extern s16 D_8005BD96;
extern s16 D_8005BD9A;
extern M2C_UNK *g_CurrentCamera;

void Game_InitGlobals(void) {
    D_80058DCA = 1;
    D_80058DCC = 0;
    D_80058DE2 = 0;
    D_80058DEE = 0;
    D_80058DF0 = 0;
    g_CurrentCamera = &D_8005B538;
    D_80058DF8 = 0;
    D_80058DFA = 0;
    D_80059044 = 0;
    D_80058DD6 = 0;
    D_8005BD9A = 0;
    D_8005BD8E = 0;
    D_8005BD90 = 0;
    D_8005BD94 = 0;
    D_8005BD96 = 0;
}
