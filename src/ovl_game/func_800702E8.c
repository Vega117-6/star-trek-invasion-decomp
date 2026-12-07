/** LoadScreen_NextShot @ 0x800702E8 (GAME.OVL) [confirmed]
 * Index 0x3656 modulo 5 over permutation 0x3664 of buffer 0x80056b88, random duration 120..150 in 0x3652, model
 * distance 700/200/0x1194 per 0x8005bd04, xorshift reseed 0x8005695c; sole caller LoadScreen_Start
 */
#include "common.h"

extern u8 *D_80056B88;
extern volatile s32 g_RandomSeed;
extern s32 D_8005BD04;
s32 Math_RandRange(s32 lo, s32 hi);

typedef struct LoadScreen {
    u8 pad00[0x8C];
    s16 delay;
    u8 pad8E[0x3650 - 0x8E];
    s16 shot;
    u8 pad3652[0x3658 - 0x3652];
    s16 rand[4];
} LoadScreen;

#define g D_80056B88
#define F16(o) (*(s16 *)(g + (o)))
#define U16(o) (*(u16 *)(g + (o)))
#define LF16(o) (*(s16 *)((u8 *)ls + (o)))
#define PP(o) (**(s32 ***)(g + (o)))

void LoadScreen_NextShot(void) {
    s32 n;
    s32 seed, r1, r2, r3, r4, r5;
    s32 type, mask, magic;
    LoadScreen *ls;

    n = F16(0x3656) + 1;
    n = n % 5;
    F16(0x3656) = n;
    U16(0x3650) = ((u16 *)(g + 0x3664))[(s16)n];
    F16(0x3652) = Math_RandRange(0x78, 0x96);
    type = D_8005BD04;
    if ((u32)(type - 0x1A) < 2) {
        *PP(0x84) = 0x1194;
    } else if ((u32)(type - 0x16) < 2) {
        *PP(0x84) = 200;
    } else {
        *PP(0x84) = 0x2BC;
    }
    mask = 0x7FFFFFFF;

    do { } while (0);
    seed = g_RandomSeed;
    magic = 0x80080081;
    do { ls = (LoadScreen *)g; } while (0);
    
    r1 = (-seed >> 3) ^ (seed << 5);
    r2 = (-r1 >> 3) ^ (r1 << 5);
    r3 = (-r2 >> 3) ^ (r2 << 5);
    r4 = (-r3 >> 3) ^ (r3 << 5);
    r5 = (-r4 >> 3) ^ (r4 << 5);
    g_RandomSeed = r1;
    g_RandomSeed = r2;
    g_RandomSeed = r3;
    LF16(0x3658) = r1;
    LF16(0x365A) = r2;
    LF16(0x365C) = r3;
    g_RandomSeed = r4;
    LF16(0x365E) = r4;
    g_RandomSeed = r5;
    if (magic != (s32)0x80080081) r5 = 0;
    LF16(0x8C) = (r5 & mask) % 4095;
    switch (ls->shot) {
    case 0:
        break;
    case 1:
        if ((u32)(D_8005BD04 - 0x16) < 2 && (F16(0x3658) & 3) < 2) {
            *PP(0x84) = 0;
        }
        break;
    case 2:
        if ((u32)(D_8005BD04 - 0x16) < 2 || (u32)(D_8005BD04 - 0x1A) < 2) {
            *PP(0x84) = 0;
        } else {
            *PP(0x84) = -0x64;
        }
        break;
    case 3:
        if ((u32)(D_8005BD04 - 0x16) < 2) {
            *PP(0x84) = -0xE6;
        }
        break;
    case 4:
        if ((u32)(D_8005BD04 - 0x16) < 2) {
            *PP(0x84) = 0;
        }
        break;
    }
}
