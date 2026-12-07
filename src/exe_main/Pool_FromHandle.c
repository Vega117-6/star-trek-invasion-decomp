/** Pool_FromHandle @ 0x8003C478 (SLUS_009.24) [confirmed]
 * handle = (tag<<16)|index: returns 0x80056AA8+(index-1)*0x20 only if the tag at +2 matches, otherwise 0; handle
 * 0 -> 0.
 */
#include "common.h"

typedef struct { u16 pad; u16 gen; u8 rest[28]; } PoolEntry;
typedef struct { u16 index; u16 gen; } H;
PoolEntry *D_80056AA8;
PoolEntry *Pool_FromHandle(u32 raw) {
    H h;
    PoolEntry *e;
    u32 i;
    if (raw == 0) {
        return 0;
    }
    *(u32 *)&h = raw;
    i = h.index - 1;
    e = D_80056AA8 + i;
    return (e->gen == h.gen) ? e : 0;
}
