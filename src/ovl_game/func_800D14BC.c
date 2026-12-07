/** BorgTube_DrawDisabledSpinner @ 0x800D14BC (GAME.OVL) [confirmed]
 * Draw (+0x40) of the switched-off bgtutu spinner: if the entry 8005c9bc has 2 variants (8005c9f4==2) forces the
 * value 10 in the first field during Obj_DrawModel and then restores it.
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

M2C_UNK Obj_DrawModel();                            /* extern */
extern M2C_UNK D_8005C9B0;

void BorgTube_DrawDisabledSpinner(void *arg0) {
    s32 *temp_v1;
    s32 temp_s0;
    void *temp_s1;

    temp_s1 = (M2C_FIELD(arg0, s16 *, 0x160) * 0x64) + (u8 *)&D_8005C9B0;
    if (M2C_FIELD(temp_s1, s16 *, 0x44) == 2) {
        temp_v1 = M2C_FIELD(temp_s1, s32 **, 0xC);
        temp_s0 = *temp_v1;
        *temp_v1 = 0xA;
        Obj_DrawModel();
        *M2C_FIELD(temp_s1, s32 **, 0xC) = temp_s0;
    }
}
