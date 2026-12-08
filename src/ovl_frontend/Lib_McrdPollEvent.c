#include "common.h"
/** Lib_McrdPollEvent @ 0x800930B4 (FRONTEND.OVL) [confirmed]
 * libmcrd internal: calls the function at the top of the stack and pops it when it returns !=0
 */

extern s32 D_800AA94C;
extern u8 D_800AFC20[];
extern s32 (*D_800AFC60[])(void *);

void Lib_McrdPollEvent(void) {
    if (D_800AA94C >= 0) {
        if (D_800AFC60[D_800AA94C](D_800AFC20 + D_800AA94C * 16) != 0) {
            D_800AA94C--;
        }
    }
}
