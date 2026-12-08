#include "common.h"
/** Collision_AllocProbeDirections @ 0x800B6710 (GAME.OVL) [confirmed]
 * If 80058DD2==0: 8011D808 = 6 (14 if 8005BCF8==0xD9), allocates 3 tables of n*16 (8011D770 directions, 8011D8A4
 * and 8011D8A8 probe points of the two players), fills 6 axes +-0x1000 and the 8 average vectors of the
 * normalized octants; called by Game_Main.
 */

void Math_NormalizeVector(s32 *a, s32 *b);
s32 *Mem_Alloc(s32 size);
extern s16 D_80058DD2;
extern s32 D_8005BCF8;
extern s32 *D_8011D770;
extern s32 D_8011D808;
extern s32 *D_8011D8A4;
extern s32 *D_8011D8A8;

void Collision_AllocProbeDirections(void) {
    s32 *p, *a, *b0, *b1, *c0, *c1, *o2;
    s32 *pa, *pb, *pc;
    s32 i, j, k, n, m;
    s32 *base;

    D_8011D808 = 0;
    if (D_80058DD2 == 0) {
        D_8011D808 = 6;
        if (D_8005BCF8 == 0xD9) {
            D_8011D808 = 0xE;
        }
        D_8011D770 = Mem_Alloc(D_8011D808 * 0x10);
        D_8011D8A4 = Mem_Alloc(D_8011D808 * 0x10);
        D_8011D8A8 = Mem_Alloc(D_8011D808 * 0x10);
        p = D_8011D770;
        n = D_8011D808;
        for (i = 0; i < n; i++) {
            p[0] = 0;
            p[1] = 0;
            p[2] = 0;
            p += 4;
        }
        base = D_8011D770;
        m = D_8011D808;
        base[0] = 0x1000;
        base[4] = -0x1000;
        base[9] = 0x1000;
        base[13] = -0x1000;
        base[18] = 0x1000;
        base[22] = -0x1000;
        if (m != 6) {
            p = base + 24;
            a = base;
            for (i = 0; i < 2; i++) {
                pb = D_8011D770 + 8;
                for (j = 0; j < 2; j++) {
                    pc = D_8011D770 + 16;
                    for (k = 0; k < 2; k++) {
                        p[0] = (a[0] + pb[0] + pc[0]) / 3;
                        p[1] = (a[1] + pb[1] + pc[1]) / 3;
                        p[2] = (a[2] + pb[2] + pc[2]) / 3;
                        Math_NormalizeVector(p, p);
                        p += 4;
                        pc += 4;
                    }
                    pb += 4;
                }
                a += 4;
            }
        }
    }
}
