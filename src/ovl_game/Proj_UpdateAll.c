#include "common.h"
/** Proj_UpdateAll @ 0x80075440 (GAME.OVL) [confirmed]
 * Read: for each non-empty list 8011a4a8(Homing) a4b0(Class5) a4b4(Class6) a4bc(Class8) a4b8(Glowing)
 * a4c0(Class9) a4c4(Missile) a4c8(Class11) calls the update; sets SetRotMatrix 8005b400; caller Game_Main.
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

M2C_UNK Proj_UpdateClass11(s32);                    /* extern */
M2C_UNK Proj_UpdateClass5(s32);                     /* extern */
M2C_UNK Proj_UpdateClass6(s32);                     /* extern */
M2C_UNK Proj_UpdateClass8(s32);                     /* extern */
M2C_UNK Proj_UpdateClass9(s32);                     /* extern */
M2C_UNK Proj_UpdateGlowingShots(s32);               /* extern */
M2C_UNK Proj_UpdateHoming(s32);                     /* extern */
M2C_UNK Proj_UpdateMissile(s32);                    /* extern */
M2C_UNK SetRotMatrix(s32 *);                        /* extern */
M2C_UNK SetTransMatrix(s32 *);                      /* extern */
extern s32 D_8005B414[];
extern s32 D_8005B418;
extern s32 D_8005B41C;
extern s32 D_8011A4A8;
extern s32 D_8011A4B0;
extern s32 D_8011A4B4;
extern s32 D_8011A4B8;
extern s32 D_8011A4BC;
extern s32 D_8011A4C0;
extern s32 D_8011A4C4;
extern s32 D_8011A4C8;

void Proj_UpdateAll(void) {
    s32 *t;

    t = D_8005B414;
    t[0] = 0;
    D_8005B418 = 0;
    D_8005B41C = 0;
    SetRotMatrix(t - 5);
    SetTransMatrix(t - 5);
    if (D_8011A4A8 != 0) {
        Proj_UpdateHoming(D_8011A4A8);
    }
    if (D_8011A4B0 != 0) {
        Proj_UpdateClass5(D_8011A4B0);
    }
    if (D_8011A4B4 != 0) {
        Proj_UpdateClass6(D_8011A4B4);
    }
    if (D_8011A4BC != 0) {
        Proj_UpdateClass8(D_8011A4BC);
    }
    if (D_8011A4B8 != 0) {
        Proj_UpdateGlowingShots(D_8011A4B8);
    }
    if (D_8011A4C0 != 0) {
        Proj_UpdateClass9(D_8011A4C0);
    }
    if (D_8011A4C4 != 0) {
        Proj_UpdateMissile(D_8011A4C4);
    }
    if (D_8011A4C8 != 0) {
        Proj_UpdateClass11(D_8011A4C8);
    }
}
