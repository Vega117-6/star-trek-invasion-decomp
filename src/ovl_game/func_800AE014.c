#include "common.h"

extern s32 g_RandomSeed;
typedef struct { u8 r, g, b, cd; } CVec;
#define RND() (g_RandomSeed = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5))

s32 func_800AE014(s32 c) {
    CVec col;
    s32 r;

    if (c >= 0) {
        return c;
    }
    switch (c) {
    case -1:
        *(s32 *)&col = 0x8080;
        col.r += RND() & 0x7F;
        break;
    case -2:
        *(s32 *)&col = 0x808000;
        col.b += RND() & 0x7F;
        break;
    case -3:
        *(s32 *)&col = 0x8080;
        col.g += RND() & 0x7F;
        break;
    case -4:
        *(s32 *)&col = 0x808080;
        r = RND() & 0x7F;
        col.r += r;
        col.g += r;
        col.b += r;
        break;
    }
    return *(s32 *)&col;
}
