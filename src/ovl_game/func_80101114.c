/** AiGroup_Destroy @ 0x80101114 (GAME.OVL) [confirmed]
 * Zeroes and Mem_Free each of the obj+0x7F slots from obj+0x7E in 8011FCE8, then AiGroup_FreeGuide on the guide
 * +0x54 and Obj_Destroy of the group; installed as +0x4C by AiGroup_Create with param_2==0 and called from
 * AiGroup_Update with +0x94 set.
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

M2C_UNK AiGroup_FreeGuide(s32);                     /* extern */
M2C_UNK Mem_Free(s32);                              /* extern */
M2C_UNK Obj_Destroy(void *);                        /* extern */
extern M2C_UNK D_8011FCE8;

void AiGroup_Destroy(void *arg0) {
    s32 *temp_v0;
    s32 temp_a0;
    s32 var_s0;
    void *temp_s1;

    var_s0 = 0;
    temp_s1 = arg0 + 0x54;
    if (M2C_FIELD(arg0, u8 *, 0x7F) != 0) {
        do {
            temp_v0 = (((var_s0 & 0xFFFF) + M2C_FIELD(temp_s1, u8 *, 0x2A)) * 4) + (u8 *)&D_8011FCE8;
            temp_a0 = *temp_v0;
            *temp_v0 = 0;
            Mem_Free(temp_a0);
            var_s0 += 1;
        } while ((u32) (var_s0 & 0xFFFF) < (u8) M2C_FIELD(temp_s1, u8 *, 0x2B));
    }
    AiGroup_FreeGuide(*(s32 *)temp_s1);
    Obj_Destroy(arg0);
}
