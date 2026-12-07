/** DecDCTPutEnv @ 0x80090D68 (FRONTEND.OVL) [guessed]
 * libpress: copies two 64-byte quantization tables (iq_y, iq_c) to 0x800997B0/0x800997F0 and sends them with
 * MDEC_in (0x800997AC and 0x80099830, 0x20 words each); returns the argument as DecDCTPutEnv.
 */
#include "common.h"

extern u32 D_800997AC[];
extern u32 D_800997B0[];
extern u32 D_800997F0[];
extern u32 D_80099830[];
extern int MDEC_in(u32 *addr, s32 size);

typedef struct {
    u8 iq_y[64];
    u8 iq_c[64];
    s16 dct[64];
} DECDCTENV;

static __inline__ void copy16(u32 *dst, u32 *src)
{
    s32 i;

    for (i = 15; i != -1; i--) {
        *dst++ = *src++;
    }
}

DECDCTENV *DecDCTPutEnv(DECDCTENV *env)
{
    copy16(D_800997B0, (u32 *)env->iq_y);
    copy16(D_800997F0, (u32 *)env->iq_c);
    MDEC_in(D_800997AC, 32);
    MDEC_in(D_80099830, 32);
    return env;
}
