/** ratan2 @ 0x8004A410 (SLUS_009.24) [confirmed]
 * classic libgte ratan2(y,x): absolute values, ratio <<10 (division with trap for zero divisor) and table
 * lookup; ~20 callers (Ai_, Proj_, Reticle_) for 12-bit angles.
 */
#include "common.h"

extern s16 D_80055B70[];
s32 ratan2(s32 y, s32 x) {
    s32 xneg = 0, yneg = 0, idx, t, lt, res;
    if (x < 0) { xneg = 1; x = -x; }
    if (y < 0) { yneg = 1; y = -y; }
    res = y < x;
    if (x + (s32)((u32)y >> 31 >> 1) == 0) {
        res = 0;
        if (y == 0) goto done;
        res = y < (x + (s32)((u32)x >> 31 >> 1));
    }
    {
        if (res) {
            if (y & 0x7FE00000) idx = y / (x >> 10);
            else idx = (y << 10) / x;
            t = D_80055B70[idx];
        } else {
            if (x & 0x7FE00000) idx = x / (y >> 10);
            else idx = (x << 10) / y;
            t = 0x400 - D_80055B70[idx];
        }
        if (xneg) t = 0x800 - t;
        if (yneg) t = -t;
        res = t;
    }
done:
    return res;
}
