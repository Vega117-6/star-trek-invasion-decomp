/** Math_ApproxDistance3 @ 0x80019458 (SLUS_009.24) [confirmed]
 * |x|,|y|,|z| combined twice with max*16+min*5 >>4 (approximation of sqrt(x^2+y^2+z^2)), minimum 1; 77 callers.
 */
#include "common.h"

s32 Math_ApproxDistance3(s32 arg0, s32 arg1, s32 arg2) {
    s32 lo;
    s32 hi;
    s32 d;

    if (arg0 < 0) {
        arg0 = -arg0;
    }
    if (arg1 < 0) {
        arg1 = -arg1;
    }
    if (arg2 < 0) {
        arg2 = -arg2;
    }
    if (arg2 < arg0) {
        lo = arg2;
        hi = arg0;
    } else {
        lo = arg0;
        hi = arg2;
    }
    d = (hi * 16 + lo * 5) >> 4;
    if (d < arg1) {
        lo = d;
        hi = arg1;
    } else {
        lo = arg1;
        hi = d;
    }
    d = (hi * 16 + lo * 5) >> 4;
    if (d == 0) {
        d = 1;
    }
    return d;
}
