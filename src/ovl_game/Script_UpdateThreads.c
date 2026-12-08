#include "common.h"
/** Script_UpdateThreads @ 0x8009D67C (GAME.OVL) [confirmed]
 * Game_Main per frame and Mission_PostLoadInit: runs the active threads (pc +0x10 !=0, in 24 slots, count
 * 8011d594) and calls Script_StepThread if bit 1 of +0x8e is off (1 = suspended waiting for an event).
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

M2C_UNK Script_StepThread(u32);                     /* extern */
extern u32 D_80116144;
extern u16 D_8011D564;
extern u32 D_8011D570;
extern u8 D_8011D594;
extern u16 D_8011D596;

void Script_UpdateThreads(void) {
    D_8011D564 = 0;
    D_8011D570 = D_80116144;
    D_8011D596 = (u16) D_8011D594;
    if (D_8011D594 != 0) {
loop_1:
        if ((u32) D_8011D570 < (u32) (D_80116144 + 0xE40)) {
            if (M2C_FIELD(D_8011D570, s32 *, 0x10) != 0) {
                if (!(M2C_FIELD(D_8011D570, u8 *, 0x8E) & 1)) {
                    Script_StepThread(D_8011D570);
                }
                D_8011D564 += 1;
            }
            D_8011D570 += 0x98;
            if ((u16) D_8011D564 < (u16) D_8011D596) {
                goto loop_1;
            }
        }
    }
}
