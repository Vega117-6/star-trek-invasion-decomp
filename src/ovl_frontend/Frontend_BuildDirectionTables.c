#include "common.h"
/** Frontend_BuildDirectionTables @ 0x8008DED8 (FRONTEND.OVL) [confirmed]
 * Partly read: for a 32x32 grid computes normalized vectors in 4.12 with Math_Sqrt ((x<<12)/distance), rotated
 * by 45 degrees (constant 0xB5/256), into tables 0x80067040 and 0x80068040; called from Frontend_InitMathTables.
 */

typedef struct Pair {
    s16 a;
    s16 b;
} Pair;

extern Pair D_80067040[];
extern Pair D_80068040[];
extern Pair *D_80056BF0;
extern Pair *D_80056BF4;
extern s32 Math_Sqrt(s32);

void Frontend_BuildDirectionTables(void) {
    s32 y;
    s32 x;
    s32 sy;
    s32 sx;
    s32 len;
    s32 nx;
    s32 ny;
    s32 idx;
    Pair *t;
    Pair *u;

    y = 0;
    sy = 0;
    D_80056BF0 = D_80067040;
    D_80056BF4 = D_80068040;
    do {
        x = 0;
        sx = 0;
        do {
            if ((y | x) != 0) {
                len = Math_Sqrt(sy * sy + sx * sx);
                nx = (sy << 12) / len;
                ny = (sx << 12) / len;
                idx = (y << 5) + x;
                D_80056BF0[idx].a = (u32)((nx + ny) * 0xB5) >> 8;
                D_80056BF0[idx].b = (u32)((ny - nx) * 0xB5) >> 8;
                D_80056BF4[idx].a = -ny;
                D_80056BF4[idx].b = nx;
            }
            x++;
            sx += 0x80;
        } while (x < 0x20);
        y++;
        sy += 0x80;
    } while (y < 0x20);
    t = D_80056BF0;
    u = D_80056BF4;
    t[0].a = 0xB50;
    t[0].b = -0xB50;
    u[0].a = 0;
    u[0].b = 0;
}
