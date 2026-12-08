#include "common.h"
/** Lib_McrdPushEvent @ 0x80093038 (FRONTEND.OVL) [confirmed]
 * libmcrd internal: pushes a state function onto the stack (max 4); string 'libmcrd: event overflow'
 */

extern s32 D_800AA94C;
extern s32 D_800AFC20[4][4];
extern s32 D_800AFC60[4];
extern char D_80075EF4[];
int printf(const char *fmt, ...);
void Lib_McrdPushEvent(s32 ev) {
    s32 n;
    s32 i;
    n = D_800AA94C + 1;
    if (n >= 4) {
        printf(D_80075EF4);
        return;
    }
    D_800AA94C = n;
    D_800AFC60[n] = ev;
    for (i = 3; i >= 0; i--) {
        D_800AFC20[n][i] = 0;
    }
}
