/** Snd_StartType1 @ 0x8003F8C8 (SLUS_009.24) [confirmed]
 * Entry 1 of the start table 0x8004FA50 used by Snd_Play: Pool_Alloc(5) for the data (copies 8 bytes of the
 * sample voice) in +0x1C and callback +0x18 = 0x8003F95C.
 */
#include "common.h"

void *Pool_Alloc(s32 size);
extern s32 Snd_UpdateType1;
typedef struct { s32 a, b; } Pair;
typedef struct { u8 pad[0x14]; Pair *tab; } Src;
typedef struct { s16 pad[4]; s16 idx; } Desc;
typedef struct { u8 pad[0x14]; s32 state; void *update; s32 *node; } Voice;
s32 Snd_StartType1(u8 *source, s16 *desc, u8 *voice) {
    s32 *node;
    node = Pool_Alloc(5);
    if (node == NULL) {
        return 0;
    }
    *(s32 *)(voice + 0x14) = -1;
    { s32 *e = (s32 *)(*(s32 *)(source + 0x14) + desc[4] * 8);
    node[1] = *e++;
    node[2] = *e; }
    *(s32 **)(voice + 0x1C) = node;
    *(s32 *)(voice + 0x18) = (s32)&Snd_UpdateType1;
    return 1;
}
