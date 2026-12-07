/** Gfx_ClipSegmentToView @ 0x800E8180 (GAME.OVL) [confirmed]
 * Scales the segment below 0x3FFF (saved shift in *param_3), brings it into camera space with the transpose of
 * DAT_80058C98+0x58 and clips it against the near plane z=10>>shift and the four side planes |x|<=z, |y|<=z
 * (90-degree frustum), also interpolating the pad field; returns 0 if outside, bit 4 visible and bits 0/1
 * clipped endpoints; callers Beam_ProjectQuad/ChargeQuad/Bolt.
 */
#include "common.h"

void ApplyTransposeMatrixLV(void *m, s32 *v, s32 *out);
void ApplyMatrixLV(void *m, s32 *v, s32 *out);
extern u8 *D_80058C98[];

s32 Gfx_ClipSegmentToView(s32 *a, s32 *b, s32 *shift) {
    s32 p[4];
    s32 q[4];
    s32 clipA;
    s32 clipB;
    s32 m;
    s32 v, x, y, z, u;
    s32 nearZ;
    s32 d, n, t0, t1, t2;

    *shift = 0;
    clipA = 0;
    m = __builtin_abs(a[0]) | __builtin_abs(a[1]) | __builtin_abs(a[2]) |
        __builtin_abs(b[0]) | __builtin_abs(b[1]) | __builtin_abs(b[2]);
    clipB = 0;
    while (m >= 0x4000) {
        m >>= 1;
        *shift += 1;
    }
    a[0] >>= *shift;
    a[1] >>= *shift;
    a[2] >>= *shift;
    b[0] >>= *shift;
    b[1] >>= *shift;
    b[2] >>= *shift;
    ApplyTransposeMatrixLV(D_80058C98[0] + 0x58, a, p);
    ApplyTransposeMatrixLV(D_80058C98[0] + 0x58, b, q);

    nearZ = 10 >> *shift;
    if (p[2] < nearZ) {
        s32 d, n, t0, t1;
        if (q[2] < nearZ) return 0;
        d = p[2] - q[2];
        t1 = (p[0] - q[0]) * (p[2] - nearZ) / d;
        t0 = (p[1] - q[1]) * (p[2] - nearZ) / d;
        d = (p[3] - q[3]) * (p[2] - nearZ) / d;
        clipA = 1;
        p[2] = nearZ;
        p[0] -= t1;
        p[1] -= t0;
        p[3] -= d;
    } else if (q[2] < nearZ) {
        s32 d, n, t0, t1;
        d = p[2] - q[2];
        t1 = (p[0] - q[0]) * (p[2] - nearZ) / d;
        t0 = (p[1] - q[1]) * (p[2] - nearZ) / d;
        d = (p[3] - q[3]) * (p[2] - nearZ) / d;
        clipB = 1;
        q[2] = nearZ;
        q[0] = p[0] - t1;
        q[1] = p[1] - t0;
        q[3] = p[3] - d;
    }

    { s32 n;
    if (p[0] > p[2]) {
        s32 t0, t2, last;
        if (q[0] > q[2]) return 0;
        n = q[0] - q[2];
        d = (p[2] - q[2]) - (p[0] - q[0]);
        t2 = (p[0] - q[0]) * n / d;
        t0 = (p[1] - q[1]) * n / d;
        last = (p[3] - q[3]) * n / d;
        clipA = 1;
        p[0] = p[2] = q[0] + t2;
        p[1] = q[1] + t0;
        p[3] = q[3] + last;
    } else if (q[0] > q[2]) {
        s32 t0, t2, last;
        n = q[0] - q[2];
        d = (p[2] - q[2]) - (p[0] - q[0]);
        t2 = (p[0] - q[0]) * n / d;
        t0 = (p[1] - q[1]) * n / d;
        last = (p[3] - q[3]) * n / d;
        clipB = 1;
        q[0] = q[2] = q[0] + t2;
        q[1] = q[1] + t0;
        q[3] = q[3] + last;
    }

    }
    { s32 n;
    if (-p[0] > p[2]) {
        s32 t0, t2, last;
        if ((n = -q[0]) > q[2]) return 0;
        n -= q[2];
        d = (p[2] - q[2]) + (p[0] - q[0]);
        t2 = (p[0] - q[0]) * n / d;
        t0 = (p[1] - q[1]) * n / d;
        last = (p[3] - q[3]) * n / d;
        clipA = 1;
        p[0] = q[0] + t2;
        p[2] = -p[0];
        p[1] = q[1] + t0;
        p[3] = q[3] + last;
    } else if ((n = -q[0]) > q[2]) {
        s32 t0, t2, last;
        n -= q[2];
        d = (p[2] - q[2]) + (p[0] - q[0]);
        t2 = (p[0] - q[0]) * n / d;
        t0 = (p[1] - q[1]) * n / d;
        last = (p[3] - q[3]) * n / d;
        clipB = 1;
        q[0] = q[0] + t2;
        q[2] = -q[0];
        q[1] = q[1] + t0;
        q[3] = q[3] + last;
    }

    }
    { s32 n;
    if (p[1] > p[2]) {
        s32 t0, t2, last;
        if (q[1] > q[2]) return 0;
        n = q[1] - q[2];
        d = (p[2] - q[2]) - (p[1] - q[1]);
        t2 = (p[1] - q[1]) * n / d;
        t0 = (p[0] - q[0]) * n / d;
        last = (p[3] - q[3]) * n / d;
        clipA = 1;
        p[1] = p[2] = q[1] + t2;
        p[0] = q[0] + t0;
        p[3] = q[3] + last;
    } else if (q[1] > q[2]) {
        s32 t0, t2, last;
        n = q[1] - q[2];
        d = (p[2] - q[2]) - (p[1] - q[1]);
        t2 = (p[1] - q[1]) * n / d;
        t0 = (p[0] - q[0]) * n / d;
        last = (p[3] - q[3]) * n / d;
        clipB = 1;
        q[1] = q[2] = q[1] + t2;
        q[0] = q[0] + t0;
        q[3] = q[3] + last;
    }

    }
    { s32 n;
    if (-p[1] > p[2]) {
        s32 t0, t2, last;
        if ((n = -q[1]) > q[2]) return 0;
        n -= q[2];
        d = (p[2] - q[2]) + (p[1] - q[1]);
        t2 = (p[1] - q[1]) * n / d;
        t0 = (p[0] - q[0]) * n / d;
        last = (p[3] - q[3]) * n / d;
        clipA = 1;
        p[1] = q[1] + t2;
        p[2] = -p[1];
        p[0] = q[0] + t0;
        p[3] = q[3] + last;
    } else if ((n = -q[1]) > q[2]) {
        s32 t0, t2, last;
        n -= q[2];
        d = (p[2] - q[2]) + (p[1] - q[1]);
        t2 = (p[1] - q[1]) * n / d;
        t0 = (p[0] - q[0]) * n / d;
        last = (p[3] - q[3]) * n / d;
        clipB = 1;
        q[1] = q[1] + t2;
        q[2] = -q[1];
        q[0] = q[0] + t0;
        q[3] = q[3] + last;
    }

    }
    if (clipA) ApplyMatrixLV(D_80058C98[0] + 0x58, p, a);
    if (clipB) ApplyMatrixLV(D_80058C98[0] + 0x58, q, b);
    return (clipA ^ 1) | ((clipB ^ 1) << 1) | 4;
}
