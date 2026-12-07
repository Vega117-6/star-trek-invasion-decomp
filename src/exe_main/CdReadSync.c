/** CdReadSync @ 0x800471E0 (SLUS_009.24) [confirmed]
 * wait loop with VSync timeout and CdReady(1,result), returns the remaining sectors
 */
#include "common.h"

typedef struct {
    s32 sectors;
    s32 pad4[4];
    s32 status;
    s32 lastTime;
    s32 startTime;
} CdReadState;
extern CdReadState D_8004FF10;
extern s32 VSync(s32);
extern void Lib_CdReadRetry(s32);
extern s32 CdReady(s32, u8 *);

s32 CdReadSync(s32 mode, u8 *result) {
    s32 ret;

    while (1) {
        ret = -1;
        if (VSync(-1) <= D_8004FF10.startTime + 1200) {
            if (D_8004FF10.status < 0 || VSync(-1) > D_8004FF10.lastTime + 60) {
                Lib_CdReadRetry(1);
                ret = D_8004FF10.sectors;
            } else {
                ret = D_8004FF10.status;
            }
        }
        if (mode != 0) {
            break;
        }
        if (ret <= 0) {
            break;
        }
    }
    CdReady(1, result);
    return ret;
}
