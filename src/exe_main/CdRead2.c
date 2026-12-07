/** CdRead2 @ 0x800472D0 (SLUS_009.24) [guessed]
 * CdControl(CdlSetmode,mode); if mode&0x100 installs the streaming callbacks; then CdControl(0x1B = CdlReadS)
 */
#include "common.h"

extern s32 CdControl(u8 com, u8 *param, u8 *result);
extern void *CdDataCallback(void (*func)());
extern void *CdReadyCallback(void (*func)());
extern s32 D_80069B58;
extern void Lib_StDmaCallback();
extern void Lib_StReadyThunk();

void CdRead2(s32 mode) {
    u8 param[4];

    param[0] = mode;
    CdControl(0xE, param, 0);
    if (mode & 0x100) {
        if (mode & 0x20) {
            D_80069B58 = 0;
        } else {
            D_80069B58 = 1;
        }
        CdDataCallback(Lib_StDmaCallback);
        CdReadyCallback(Lib_StReadyThunk);
    }
    CdControl(0x1B, 0, 0);
}
