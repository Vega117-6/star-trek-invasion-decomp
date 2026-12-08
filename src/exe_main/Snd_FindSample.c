#include "common.h"
/** Snd_FindSample @ 0x8003EE04 (SLUS_009.24) [confirmed]
 * Read: scans the (id, offset) pairs of the bank (0x80069998, count at bank+0xE) and returns the sample address.
 * Only caller: Snd_Play.
 */

extern void *D_8006998C;
extern void *D_80069998[];

void *Snd_FindSample(s32 arg0, u16 arg1) {
    u16 count;
    s32 i;
    u16 *entry;
    s32 pad[2];

    count = *(u16 *)((u8 *)D_8006998C + 0xE);
    entry = (u16 *)D_80069998[0];
    i = 0;
    if (count != 0) {
        do {
            if (arg1 == entry[0]) {
                return (u8 *)D_80069998[0] + entry[1];
            }
            do { i++; } while (0);
            entry += 2;
        } while (i < count);
    }
    return 0;
}
