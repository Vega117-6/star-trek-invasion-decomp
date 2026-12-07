/** Player_ReadAnalogStick @ 0x80079B6C (GAME.OVL) [confirmed]
 * For schemes 3/4/5 sets yaw (b3fe/a5c0) and pitch (ac24/b400) from the digital d-pad (0x80 left, 0x20 right,
 * 0x10 up, 0x40 down) or from bytes +4..+7 of 8005c2e8+player*0xc; the d-pad has priority and blocks the analog
 * sticks (ac14/ac10).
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

extern s32 *D_80058C9C;
extern s16 D_8011A5C0;
extern s16 D_8011AC10;
extern s16 D_8011AC14;
extern s16 D_8011AC24;
extern s16 D_8011B3FE;
extern s16 D_8011B400;

void Player_ReadAnalogStick(void *arg0) {
    if (*D_80058C9C & 0x80) {
        D_8011AC14 = 1;
        D_8011B3FE = 1;
        D_8011A5C0 = 0;
    } else if (D_8011AC14 == 0) {
        if (M2C_FIELD(arg0, u8 *, 4) != 0) {
            D_8011B3FE = 1;
        } else {
            D_8011B3FE = 0;
        }
    }
    if (*D_80058C9C & 0x20) {
        D_8011AC14 = 1;
        D_8011B3FE = 0;
        D_8011A5C0 = 1;
    } else if (D_8011AC14 == 0) {
        if (M2C_FIELD(arg0, u8 *, 5) != 0) {
            D_8011A5C0 = 1;
        } else {
            D_8011A5C0 = 0;
        }
    }
    if (*D_80058C9C & 0x10) {
        D_8011AC10 = 1;
        D_8011AC24 = 1;
        D_8011B400 = 0;
    } else if (D_8011AC10 == 0) {
        if (M2C_FIELD(arg0, u8 *, 6) != 0) {
            D_8011AC24 = 1;
        } else {
            D_8011AC24 = 0;
        }
    }
    if (*D_80058C9C & 0x40) {
        D_8011AC10 = 1;
        D_8011AC24 = 0;
        D_8011B400 = 1;
        return;
    }
    if (D_8011AC10 == 0) {
        if (M2C_FIELD(arg0, u8 *, 7) != 0) {
            D_8011B400 = 1;
            return;
        }
        D_8011B400 = 0;
    }
}
