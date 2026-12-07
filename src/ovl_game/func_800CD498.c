/** BorgTube_TestSegmentVsNode @ 0x800CD498 (GAME.OVL) [confirmed]
 * Segment of the projectile (current and previous position) against a node: if *param_5==0 only a sphere test
 * with Math_ApproxDistance3, otherwise brings the segment into local space (ApplyTransposeMatrixLV, matrix
 * 80117144+0x59c) and tries Coll_SegmentVsBoxes on the node's boxes (stride 0x28), not triangles; sole caller
 * 800cdb40.
 */
#include "common.h"

#define OUT(v, bx, k) ((hh = (bx)->h[k], cc = (bx)->c[k], pv = (v), d = pv - cc) >= 0 ? (hh < d) : (hh < cc - pv))
#define TST(v, bx, k, act) { hh = (bx)->h[k]; cc = (bx)->c[k]; pv = (v); d = pv - cc; if (d >= 0) { if (!(hh < d)) goto CAT(nx,__LINE__); act } else if (hh < cc - pv) act; CAT(nx,__LINE__):; }
#define CAT2(a,b) a##b
#define CAT(a,b) CAT2(a,b)
typedef struct Box {
    s16 c[3];
    s16 pad6;
    s16 h[3];
    s16 padE;
    s32 count;
    struct Box *children;
    u8 pad18[0x10];
} Box;

typedef struct Node {
    s16 flag;
    s16 pad2;
    s32 pad4;
    s32 pad8;
    Box *box;
} Node;

typedef struct Ship {
    u8 p0[0xD];
    s8 shift;
    u8 pE[6];
    s32 pos[3];
} Ship;

extern u8 *D_80117144;

s32 Math_ApproxDistance3(s32 a, s32 b, s32 c);
void ApplyTransposeMatrixLV(void *m, s32 *in, s32 *out);
s32 Coll_SegmentVsFaces(Box *box, s32 *a, s32 *b);

s32 BorgTube_TestSegmentVsNode(s32 *a, s32 *b, s32 *c, s32 r, Node *node, s32 *arg5, s32 *arg6, Ship **pship) {
    s32 pa[3];
    s32 pb[3];
    s32 dx, dy, dz;
    s32 ex, ey, ez;
    s32 sh;
    s32 ash;
    s32 d;
    s32 cc, hh, pv;
    s32 i;
    s32 n;
    s32 c2, p2;
    Ship *ship;
    Box *box;
    Box *child;
    s32 *p5;
    s32 *p6;
    void *mat;
    s32 *pos;

    p5 = arg5;
    p6 = arg6;
    ship = *pship;
    sh = ship->shift;
    pos = ship->pos;
    mat = (u8 *)ship + 0x10C;

    dx = a[0] - b[0];
    if (dx < 0) {
        dx = b[0] - a[0];
    }
    dy = a[1] - b[1];
    if (dy < 0) {
        dy = b[1] - a[1];
    }
    dz = a[2] - b[2];
    if (dz < 0) {
        dz = b[2] - a[2];
    }
    if (node->flag == 0) {
        if (r < dx) {
            return 0;
        }
        if (r < dy) {
            return 0;
        }
        if (r < dz) {
            return 0;
        }
        return Math_ApproxDistance3(dx, dy, dz) < r;
    }
    ex = c[0] - b[0];
    if (ex < 0) {
        ex = b[0] - c[0];
    }
    ey = c[1] - b[1];
    if (ey < 0) {
        ey = b[1] - c[1];
    }
    ez = c[2] - b[2];
    if (ez < 0) {
        ez = b[2] - c[2];
    }
    if (r < dx) goto chk;
    if (r < dy) goto chk;
    if (r < dz) {
    chk:
        if (r < ex) {
            return 0;
        }
        if (r < ey) {
            return 0;
        }
        if (r < ez) {
            return 0;
        }
    }
    if (r < Math_ApproxDistance3(dx, dy, dz)) {
        if (r < Math_ApproxDistance3(ex, ey, ez)) {
            return 0;
        }
    }

    pa[0] = a[0] - pos[0];
    pa[1] = a[1] - pos[1];
    pa[2] = a[2] - pos[2];
    pb[0] = c[0] - pos[0];
    pb[1] = c[1] - pos[1];
    c2 = c[2];
    p2 = pos[2];
    ash = __builtin_abs(sh);
    pa[0] >>= ash;
    pa[1] >>= ash;
    pa[2] >>= ash;
    pb[0] >>= ash;
    pb[2] = c2 - p2;
    pb[1] >>= ash;
    pb[2] >>= ash;
    pa[0] -= p6[0];
    pa[1] -= p6[1];
    pa[2] -= p6[2];
    pb[0] -= p6[0];
    pb[1] -= p6[1];
    pb[2] -= p6[2];
    ApplyTransposeMatrixLV(mat, pa, pa);
    ApplyTransposeMatrixLV(mat, pb, pb);
    pa[0] -= p5[0];
    pa[1] -= p5[1];
    pa[2] -= p5[2];
    pb[0] -= p5[0];
    pb[1] -= p5[1];
    pb[2] -= p5[2];
    ApplyTransposeMatrixLV(D_80117144 + 0x59C, pa, pa);
    ApplyTransposeMatrixLV(D_80117144 + 0x59C, pb, pb);

    box = node->box;
        TST(pa[0], box, 0, goto outA;)
        TST(pa[1], box, 1, goto outA;)
        if (!OUT(pa[2], box, 2)) goto inside;
outA:
        TST(pb[0], box, 0, return 0;)
        TST(pb[1], box, 1, return 0;)
        TST(pb[2], box, 2, return 0;)
inside:
    n = box->count;
    if (n == 0) {
        return Coll_SegmentVsFaces(box, pa, pb) == 1;
    }
    box = box->children;
    for (i = 0; i < n; box++, i++) {
                TST(pa[0], box, 0, goto outAc;)
                TST(pa[1], box, 1, goto outAc;)
                if (!OUT(pa[2], box, 2)) goto hit;
    outAc:
                TST(pb[0], box, 0, continue;)
                TST(pb[1], box, 1, continue;)
                TST(pb[2], box, 2, continue;)
    hit:
        if (Coll_SegmentVsFaces(box, pa, pb) == 1) {
            return 1;
        }
    }
    return 0;
}
