/** Snd_BuildStreamList @ 0x8003F590 (SLUS_009.24) [confirmed]
 * Read: walks the bank's entries and groups those to load by streaming into requests Pool_Alloc(3). Called from
 * Snd_LoadBank.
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

void *Pool_Alloc(M2C_UNK);                          /* extern */

void *Snd_BuildStreamList(void *arg0) {
    s32 temp_s2;
    u16 temp_v0_2;
    u16 temp_v0_3;
    void *temp_v0;
    void *temp_v0_4;
    void *var_a0;
    void *var_s0;
    void *var_s1;
    void *var_v0;

    var_s0 = M2C_FIELD(arg0, void **, 0x10);
    temp_s2 = M2C_FIELD(arg0, s32 *, 0x14);
    var_v0 = NULL;
    if (var_s0 != temp_s2) {
loop_1:
        if (M2C_FIELD(var_s0, u16 *, 2) & 5) {
            var_s0 = (void *)((u8 *)var_s0 + 8);
            if (var_s0 != temp_s2) {
                goto loop_1;
            }
        }
        var_v0 = NULL;
        if (var_s0 != temp_s2) {
            temp_v0 = Pool_Alloc(3);
            var_s1 = temp_v0;
loop_5:
            M2C_FIELD(var_s1, void **, 8) = var_s0;
            M2C_FIELD(var_s1, u16 *, 0x10) = (u16) M2C_FIELD(var_s0, u16 *, 4);
            temp_v0_2 = M2C_FIELD(var_s0, u16 *, 6);
            var_s0 = (void *)((u8 *)var_s0 + 8);
            M2C_FIELD(var_s1, u16 *, 0x12) = (u16) ((s32) (temp_v0_2 + 3) >> 2);
            if ((var_s0 != temp_s2) && !(M2C_FIELD(var_s0, u16 *, 2) & 5)) {
                var_a0 = var_s0 + 2;
loop_8:
                temp_v0_3 = M2C_FIELD(var_a0, u16 *, 4);
                var_a0 = (void *)((u8 *)var_a0 + 8);
                var_s0 = (void *)((u8 *)var_s0 + 8);
                M2C_FIELD(var_s1, u16 *, 0x12) = (u16) (M2C_FIELD(var_s1, u16 *, 0x12) + ((s32) (temp_v0_3 + 3) >> 2));
                if (var_s0 != temp_s2) {
                    if (!(M2C_FIELD(var_s0, u16 *, 2) & 5)) {
                        goto loop_8;
                    }
                }
            }
            M2C_FIELD(var_s1, void **, 0xC) = var_s0;
            if (var_s0 != temp_s2) {
loop_11:
                if (M2C_FIELD(var_s0, u16 *, 2) & 5) {
                    var_s0 = (void *)((u8 *)var_s0 + 8);
                    if (var_s0 != temp_s2) {
                        goto loop_11;
                    }
                }
                if (var_s0 != temp_s2) {
                    temp_v0_4 = Pool_Alloc(3);
                    M2C_FIELD(var_s1, void **, 4) = temp_v0_4;
                    var_s1 = temp_v0_4;
                    goto loop_5;
                }
            }
            M2C_FIELD(var_s1, void **, 4) = NULL;
            var_v0 = temp_v0;
        }
    }
    return var_v0;
}
