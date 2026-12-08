#include "common.h"
/** Stars_InitDust @ 0x8003B148 (SLUS_009.24) [confirmed]
 * Verified: 0x82 (130) points of 6 bytes (3 shorts x,y,z masked &0x7FFF, xorshift generator 0x8005695C) into
 * 0x80066AB8 (up to 0x80066DC4); sets the dust parameters: 0x80066EEC=0x82 and 0x80066EF0=0x82 (count),
 * 0x80066F00=0xB4, 0x80066F02=0x8C, 0x80066F08=0x78, 0x80066F04=0x3FFF, 0x80066F06=0x1FFF, 0x80066F0A=0x2000,
 * 0x80066EF8=0, 0x80066F12=0. Only caller: Stars_Init.
 */

typedef struct { s16 x; s16 y; s16 z; } Dust;
extern s16 D_80066F0A;
extern s16 D_80066F04;
extern s16 D_80066F06;
extern Dust D_80066AB8[];
extern s32 D_80066EEC;
extern s32 D_80066EF0;
extern s32 D_80066EF8;
extern s16 D_80066F00;
extern s16 D_80066F02;
extern s16 D_80066F08;
extern s16 D_80066F12;
extern  s32 D_8005695C;
#define RAND() (D_8005695C = (-D_8005695C >> 3) ^ (D_8005695C << 5))
void Stars_InitDust(void) {
    s32 i;
    s32 a, b, c, seed;

    D_80066F0A = 0x2000;
    D_80066F04 = 0x3FFF;
    D_80066F06 = 0x1FFF;
    for (i = 0; i < 0x82; i++) {
        D_80066AB8[i].x = RAND() & 0x7FFF;
        D_80066AB8[i].y = RAND() & 0x7FFF;
        D_80066AB8[i].z = RAND() & 0x7FFF;
    }
    D_80066EEC = 0x82;
    D_80066EF0 = 0x82;
    D_80066F00 = 0xB4;
    D_80066F02 = 0x8C;
    D_80066F08 = 0x78;
    D_80066EF8 = 0;
    D_80066F12 = 0;
}
