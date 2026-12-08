#include "common.h"
/** Cutscene_Abort @ 0x80085A14 (GAME.OVL) [confirmed]
 * Clears active, 80059044, the queue (8011C36E/70/72) and 8011C544, then Cutscene_End. No CameraReached. Called
 * by Cutscene_UpdateSkip and Script_Cmd_EndCutscene (modes 0 with empty queue and 2).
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

M2C_UNK Cutscene_End();                             /* extern */
extern s16 D_80059044;
extern s16 D_8011C36C;
extern s16 D_8011C36E;
extern s16 D_8011C370;
extern s16 D_8011C372;
extern s16 D_8011C544;

void Cutscene_Abort(void) {
    D_8011C36C = 0;
    D_80059044 = 0;
    D_8011C36E = 0;
    D_8011C370 = 0;
    D_8011C372 = 0;
    D_8011C544 = 0;
    Cutscene_End();
}
