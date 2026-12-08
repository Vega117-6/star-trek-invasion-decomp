#include "common.h"
/** Tractor_DestroyLink @ 0x800E38EC (GAME.OVL) [confirmed]
 * Destructor +0x4C installed by Tractor_CreateLink (800e3238): if the captured ship +0x68 is alive it clears
 * 0xFC&0x1000 and +0x100 bit0, zeroes 8005BEE4/8005C0A4 if it is player 1/2 (80115ED4/D8), Mem_Free(+0x6C),
 * Obj_Destroy, 8011AB94=0, 8012118C>>=1.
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

M2C_UNK Mem_Free(s32, void *);                      /* extern */
M2C_UNK Obj_Destroy(void *);                        /* extern */
extern s32 D_8005BEE4;
extern M2C_UNK D_8005C042;
extern s32 D_80115ED8;
extern s32 D_8011AB94;
extern s32 D_8012118C;
extern s32 g_PlayerShips;

void Tractor_DestroyLink(void *arg0) {
    s32 temp_a0;
    s32 temp_v1_2;
    void *temp_a0_2;
    void *temp_a1;
    void *temp_v1;
    void *temp_v1_3;

    temp_v1 = M2C_FIELD(arg0, void **, 0x68);
    temp_a1 = arg0 + 0x54;
    if (M2C_FIELD(temp_v1, s8 *, 0xC) != 0) {
        temp_a0 = M2C_FIELD(temp_v1, s32 *, 0xFC);
        if (temp_a0 & 0x1000) {
            M2C_FIELD(temp_v1, s32 *, 0xFC) = (s32) (temp_a0 ^ 0x1000);
            temp_a0_2 = M2C_FIELD(arg0, void **, 0x68);
            temp_v1_2 = M2C_FIELD(temp_a0_2, s32 *, 0x100);
            if (temp_v1_2 & 1) {
                M2C_FIELD(temp_a0_2, s32 *, 0x100) = (s32) (temp_v1_2 ^ 1);
            }
            temp_v1_3 = M2C_FIELD(arg0, void **, 0x68);
            if (temp_v1_3 == g_PlayerShips) {
                D_8005BEE4 = 0;
            } else if (temp_v1_3 == D_80115ED8) {
                M2C_FIELD(&D_8005C042, s32 *, 0x62) = 0;
            }
        }
    }
    Mem_Free(M2C_FIELD(temp_a1, s32 *, 0x18), temp_a1);
    Obj_Destroy(arg0);
    D_8011AB94 = 0;
    D_8012118C = (s32) D_8012118C >> 1;
}
