/** Vortex_ExpandParticles @ 0x800FD6A8 (GAME.OVL) [confirmed]
 * For particles with phase != 0: x,y,z += value>>4 and phase += 100 (zeroed above 0x800); called from 800FDB4C
 * in state 3 (after detonation).
 */
#include "common.h"

typedef struct { u16 x,y,z; s16 age; } ExpandParticle;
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

void Vortex_ExpandParticles(void *arg0) {
    s32 unused[2];
    s16 temp_v1_3;
    s32 var_a3;
    u16 *var_a2;
    u16 temp_a0;
    u16 temp_v1;
    u16 temp_v1_2;
    void *temp_t0;
    ExpandParticle *var_a1;

    temp_t0 = M2C_FIELD(arg0, void **, 0x9C);
    var_a3 = 0;
    var_a2 = temp_t0 + 0xC;
    if (M2C_FIELD(temp_t0, s16 *, 2) > 0) {
        var_a1 = temp_t0 + 0xC;
        do {
            if (var_a1->age != 0) {
                temp_v1 = *var_a2;
                *var_a2 = temp_v1 + ((s32) (temp_v1 << 0x10) >> 0x14);
                temp_v1_2 = var_a1->y;
                temp_a0 = var_a1->z;
                var_a1->y = (u16) (temp_v1_2 + ((s32) (temp_v1_2 << 0x10) >> 0x14));
                var_a1->z = (u16) (temp_a0 + ((s32) (temp_a0 << 0x10) >> 0x14));
                temp_v1_3 = (u16) var_a1->age + 0x64;
                var_a1->age = temp_v1_3;
                if (temp_v1_3 >= 0x801) {
                    var_a1->age = 0;
                }
            }
            var_a3 += 1;
            var_a1++;
            var_a2 = (u16 *)((u8 *)var_a2 + 8);
        } while (var_a3 < M2C_FIELD(temp_t0, s16 *, 2));
    }
}
