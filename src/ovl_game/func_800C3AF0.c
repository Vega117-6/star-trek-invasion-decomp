/** PauseMenu_ToggleAudioOptions @ 0x800C3AF0 (GAME.OVL) [confirmed]
 * Entry 'Audio Options' (index 0x83, 0x80116e08) and 'Main Menu' (index 0x86, 0x80116e40): switches from the
 * main menu to the audio submenu (0x80116e24, 4 entries) and back.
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

M2C_UNK Snd_Play(M2C_UNK, M2C_UNK);                 /* extern */
extern M2C_UNK D_80116E24;
extern void *D_8011D8C0;
extern s16 D_8011D8EA;
extern s16 D_8011D914;
extern M2C_UNK *D_8011D918;
extern u16 D_8011D91C;
extern u16 D_8011D91E;
extern u16 D_8011D920;
extern M2C_UNK *D_8011D924;
extern u16 D_8011D928;
extern u16 D_8011D92A;
extern u16 D_8011D92C;
extern s16 D_8011D92E;

void PauseMenu_ToggleAudioOptions(s32 arg0, s32 arg1) {
    if ((arg1 != 0) && (M2C_FIELD(D_8011D8C0, s32 *, 8) & 0x4000)) {
        D_8011D914 = 1;
        if (D_8011D8EA == 0) {
            D_8011D924 = &D_80116E24;
            D_8011D92E = 1;
            D_8011D928 = 4;
            D_8011D92A = 4;
            D_8011D92C = 0;
        } else {
            D_8011D92E = 0;
            D_8011D924 = D_8011D918;
            D_8011D928 = D_8011D91E;
            D_8011D92A = D_8011D91C;
            D_8011D92C = D_8011D920;
        }
        Snd_Play(0xA, 0xF);
    }
}
