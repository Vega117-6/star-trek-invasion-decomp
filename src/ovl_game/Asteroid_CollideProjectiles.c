#include "common.h"
/** Asteroid_CollideProjectiles @ 0x800C63E8 (GAME.OVL) [confirmed]
 * From Collision_UpdateAll: projectiles of list 8011A1E4 whose owner +0xC has +0x1C == 80115ED4 against active
 * nodes: if inside radius +0x10 (cube + distance) calls Fx_SpawnExplosionAt if flag 0x40, Asteroid_OnHit and
 * Proj_Kill.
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

M2C_UNK Fx_SpawnExplosionAt(M2C_UNK, void *, M2C_UNK); /* extern */
s32 Math_ApproxDistance3(s32, s32, s32, s32);       /* extern */
M2C_UNK Proj_Kill(void *);                          /* extern */
M2C_UNK Asteroid_OnHit(void *, void *);              /* extern */
extern void *D_8011A1E4;
extern void *D_8011DA34;
extern s32 g_PlayerShips;

void Asteroid_CollideProjectiles(void) {
    s32 temp_a3;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_a0;
    s32 var_a1;
    s32 var_a2;
    void *temp_s2;
    void *temp_v0;
    void *var_s0;
    void *var_s1;

    var_s1 = D_8011A1E4;
    if (var_s1 != NULL) {
        do {
            if (M2C_FIELD(var_s1, u8 *, 0) != 0) {
                temp_v0 = M2C_FIELD(var_s1, void **, 0xC);
                if ((temp_v0 != NULL) && (M2C_FIELD(temp_v0, s32 *, 0x1C) == g_PlayerShips)) {
                    var_s0 = D_8011DA34;
                    if (var_s0 != NULL) {
                        do {
                            temp_s2 = M2C_FIELD(var_s0, void **, 0x60);
                            if ((M2C_FIELD(var_s1, u8 *, 0) != 0) && (M2C_FIELD(var_s0, s16 *, 0x58) != 0)) {
                                temp_v1 = M2C_FIELD(var_s1, s32 *, 0x2C);
                                temp_v0_2 = M2C_FIELD(var_s0, s32 *, 0);
                                var_a0 = temp_v1 - temp_v0_2;
                                if (var_a0 < 0) {
                                    var_a0 = temp_v0_2 - temp_v1;
                                }
                                temp_a3 = M2C_FIELD(var_s0, s32 *, 0x10);
                                if (var_a0 < temp_a3) {
                                    temp_v1_2 = M2C_FIELD(var_s1, s32 *, 0x30);
                                    temp_v0_3 = M2C_FIELD(var_s0, s32 *, 4);
                                    var_a1 = temp_v1_2 - temp_v0_3;
                                    if (var_a1 < 0) {
                                        var_a1 = temp_v0_3 - temp_v1_2;
                                    }
                                    if (var_a1 < temp_a3) {
                                        temp_v1_3 = M2C_FIELD(var_s1, s32 *, 0x34);
                                        temp_v0_4 = M2C_FIELD(var_s0, s32 *, 8);
                                        var_a2 = temp_v1_3 - temp_v0_4;
                                        if (var_a2 < 0) {
                                            var_a2 = temp_v0_4 - temp_v1_3;
                                        }
                                        if ((var_a2 < temp_a3) && (M2C_FIELD(var_s0, s32 *, 0x10) >= Math_ApproxDistance3(var_a0, var_a1, var_a2, temp_a3))) {
                                            if (M2C_FIELD(var_s1, u16 *, 8) & 0x40) {
                                                Fx_SpawnExplosionAt(0, var_s1 + 0x2C, -2);
                                            }
                                            Asteroid_OnHit(var_s0, var_s1 + 0x2C);
                                            Proj_Kill(var_s1);
                                        }
                                    }
                                }
                            }
                            var_s0 = temp_s2;
                        } while (var_s0 != NULL);
                    }
                }
            }
            var_s1 = M2C_FIELD(var_s1, void **, 0x68);
        } while (var_s1 != NULL);
    }
}
