/** Math_NormalizeVector @ 0x800196D8 (SLUS_009.24) [confirmed]
 * scales the VECTOR to avoid overflow, divides each component <<12 by the square root (0x8003322C) of the sum of
 * squares: unit vector in 4.12.
 */
#include "common.h"

s32 Math_Sqrt(s32 value);

void Math_NormalizeVector(s32 *in, s32 *out) {
    
    s32 shift;
    s32 bits;
    s32 len;

    bits = (__builtin_abs(in[0]) | __builtin_abs(in[1]) | __builtin_abs(in[2])) >> 14;
    shift = 0;
    if (bits != 0) {
        do {
            bits = (u32)bits >> 1;
            shift++;
        } while (bits != 0);
    }
    out[0] = in[0] >> shift;
    out[1] = in[1] >> shift;
    out[2] = in[2] >> shift;
    len = Math_Sqrt(out[0] * out[0] + out[1] * out[1] + out[2] * out[2]);
    if (len == 0) {
        len = 1;
    }
    out[0] = (out[0] << 12) / len;
    out[1] = (out[1] << 12) / len;
    out[2] = (out[2] << 12) / len;
}
