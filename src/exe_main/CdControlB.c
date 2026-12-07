/** CdControlB @ 0x800446AC (SLUS_009.24) [confirmed]
 * like CdControl, then CD_sync(0,result)==CdlComplete
 */
#include "common.h"

s32 CD_cw(u8 com, u8 *param, u8 *result, s32 sync);
extern s32 D_8004FB60[];
extern void (*D_8004FBE8)(void);
extern volatile u8 D_8004FBF4;
static __inline__ s32 cd_control(u8 com, u8 *param, u8 *result)
{
    void (*old)(void); s32 count; s32 lim; s32 one;
    old = D_8004FBE8; count = 3; one = 1; lim = 0;
    for (; count != (s32)(-1 + ((u32)lim >> 31 >> 1)); count--) {
        D_8004FBE8 = 0;
        if (com != one && (D_8004FBF4 & 0x10)) {
            CD_cw(1, 0, 0, 0);
        }
        if (param == 0 || D_8004FB60[com] == 0 || CD_cw(2, param, result, 0) == 0) {
            D_8004FBE8 = old;
            if (CD_cw(com, param, result, 0) == 0) {
                return 0;
            }
        }
    }
    D_8004FBE8 = old;
    return -1;
}
s32 CD_sync(s32, u8 *);
s32 CdControlB(u8 com, u8 *param, u8 *result)
{
    if (cd_control(com, param, result) != 0) {
        return 0;
    }
    return CD_sync(0, result) == 2;
}
