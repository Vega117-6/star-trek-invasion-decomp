#include "common.h"

extern s32 D_80069B58;
extern s32 D_8006BF60;
extern s32 D_8006BF64;
extern s32 CdPosToInt(s32 *);
extern void CdIntToPos(s32, s32);

s32 func_800474EC(s32 arg0) {
    if (D_80069B58 != 0) {
        return -1;
    }
    CdIntToPos(CdPosToInt(&D_8006BF60) + 1, arg0);
    return D_8006BF64;
}
