/** Carrier_SpawnBoltSparkJets @ 0x8011247C (GAME.OVL) [confirmed]
 * Scans the projectile list of class 8 (8011A4BC, next +0x60) with owner +0xC equal to the ship's record and,
 * with 1/4 probability per shot, generates Fx_SpawnSparkJet (16 sparks, color 0x80) from the previous shot to
 * the current one; draws nothing; called by Carrier_Update state 8 between frames 0x169 and 0x21C.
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

M2C_UNK Fx_SpawnSparkJet(void *, M2C_UNK *, M2C_UNK, M2C_UNK, s32, s32, s32); /* extern */
M2C_UNK Math_NormalizeVector(M2C_UNK *, M2C_UNK *); /* extern */
s32 Math_RandRange(M2C_UNK, M2C_UNK);               /* extern */
M2C_UNK Vec3_Sub(M2C_UNK *, void *, void *);        /* extern */
extern void *D_8011A4BC;
extern s32 g_RandomSeed;

void Carrier_SpawnBoltSparkJets(void **arg0) {
    s32 sp20[3];
    s32 temp_v0;
    void *temp_s0;
    void *var_s0;
    void *var_s1;

    var_s1 = D_8011A4BC;
    var_s0 = NULL;
    if (var_s1 != NULL) {
        do {
            if (M2C_FIELD(*arg0, s32 *, 0x50) == M2C_FIELD(var_s1, s32 *, 0xC)) {
                temp_v0 = ((s32) -g_RandomSeed >> 3) ^ (g_RandomSeed << 5);
                g_RandomSeed = temp_v0;
                if (!(temp_v0 & 3)) {
                    if (var_s0 == NULL) {
                        var_s0 = var_s1;
                    } else {
                        temp_s0 = var_s0 + 0x2C;
                        Vec3_Sub((void *)sp20, var_s1 + 0x2C, temp_s0);
                        Math_NormalizeVector((void *)sp20, (void *)sp20);
                        Fx_SpawnSparkJet(temp_s0, (void *)sp20, 0x10, 0x80, Math_RandRange(0x11, 0x44), 0x1E, 0x400);
                        var_s0 = NULL;
                    }
                }
            }
            var_s1 = M2C_FIELD(var_s1, void **, 0x60);
        } while (var_s1 != NULL);
    }
}
